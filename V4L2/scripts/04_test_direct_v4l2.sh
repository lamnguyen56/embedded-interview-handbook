#!/bin/sh
# ==============================================================================
# @file    04_test_direct_v4l2.sh
# @brief   Script tự động nghiệm thu Công đoạn 4 (Direct V4L2 C11 Raw Capture).
# @details Kiểm tra 4 tiêu chí thực nghiệm trên Raspberry Pi 3B+ + OV5647:
#            1. Chạy `v4l2_raw_unicam` ở mức phơi sáng THẤP (--exposure 80 --gain 16)
#            2. Chạy `v4l2_raw_unicam` ở mức phơi sáng CAO  (--exposure 900 --gain 96)
#            3. So sánh độ sáng trung bình 2 ảnh màu .ppm để chứng minh code C đã ghi
#               trực tiếp thanh ghi I2C 0x36 của cảm biến OV5647 thành công!
#            4. Đối chiếu `CmaFree` trước và sau khi chạy (0% rò rỉ mmap / dmabuf_fd).
# ==============================================================================

PASS_COUNT=0
FAIL_COUNT=0

##
# @fn    pass
# @brief In kết quả [PASS] và cộng 1 vào bộ đếm thành công.
##
pass() {
    echo "  [PASS] $1"
    PASS_COUNT=$((PASS_COUNT + 1))
}

##
# @fn    fail
# @brief In kết quả [FAIL] và cộng 1 vào bộ đếm thất bại.
##
fail() {
    echo "  [FAIL] $1"
    FAIL_COUNT=$((FAIL_COUNT + 1))
}

echo "======================================================================"
echo " RPi3-SmartCam | TEST GATE 4: DIRECT V4L2 C11 ENGINE & I2C SUBDEV CTRL"
echo "======================================================================"

BIN=""
if command -v v4l2_raw_unicam >/dev/null 2>&1; then
    BIN=$(command -v v4l2_raw_unicam)
elif [ -x /root/v4l2_raw_unicam ]; then
    BIN="/root/v4l2_raw_unicam"
elif [ -x ./v4l2_raw_unicam ]; then
    BIN="./v4l2_raw_unicam"
fi

if [ -z "${BIN}" ]; then
    fail "Binary 'v4l2_raw_unicam' not found! Build v4l2-labs and scp v4l2_raw_unicam to /usr/bin/"
    exit 1
fi

# Ghi nhận dung lượng vùng nhớ CMA trống trước khi chạy để kiểm tra Memory Leak
CMA_BEFORE=$(awk '/^CmaFree:/ {print $2}' /proc/meminfo)
rm -f /tmp/raw_dark.ppm /tmp/raw_bright.ppm

# ------------------------------------------------------------------------------
# BƯỚC 1: Thu 60 frames với Phơi sáng thấp (80 dòng, Gain 1.0x) -> Ảnh tối
# ------------------------------------------------------------------------------
echo ""
echo "[1/4] Capturing 60 Raw Bayer frames with LOW exposure (--exposure 80 --gain 16)..."
if "${BIN}" --frames 60 --exposure 80 --gain 16 --save-ppm /tmp/raw_dark.ppm; then
    if [ -s /tmp/raw_dark.ppm ]; then
        pass "Captured 60 frames & saved /tmp/raw_dark.ppm"
    else
        fail "/tmp/raw_dark.ppm was not generated"
    fi
else
    fail "v4l2_raw_unicam failed on low-exposure run"
fi

# ------------------------------------------------------------------------------
# BƯỚC 2: Thu 60 frames với Phơi sáng cao (900 dòng, Gain 6.0x) -> Ảnh sáng
# ------------------------------------------------------------------------------
echo ""
echo "[2/4] Capturing 60 Raw Bayer frames with HIGH exposure (--exposure 900 --gain 96)..."
if "${BIN}" --frames 60 --exposure 900 --gain 96 --save-ppm /tmp/raw_bright.ppm; then
    if [ -s /tmp/raw_bright.ppm ]; then
        pass "Captured 60 frames & saved /tmp/raw_bright.ppm"
    else
        fail "/tmp/raw_bright.ppm was not generated"
    fi
else
    fail "v4l2_raw_unicam failed on high-exposure run"
fi

# ------------------------------------------------------------------------------
# BƯỚC 3: Định lượng giá trị byte RGB trung bình của 2 ảnh .ppm (bỏ 15 byte header P6)
# ------------------------------------------------------------------------------
echo ""
echo "[3/4] Comparing decoded RGB brightness between LOW vs HIGH I2C register settings..."
if [ -s /tmp/raw_dark.ppm ] && [ -s /tmp/raw_bright.ppm ]; then
    AVG_DARK=$(dd if=/tmp/raw_dark.ppm bs=15 skip=1 2>/dev/null | od -An -tu1 | awk '{for(i=1;i<=NF;i++){s+=$i;n++}} END{if(n>0) printf "%d", s/n; else print 0}')
    AVG_BRIGHT=$(dd if=/tmp/raw_bright.ppm bs=15 skip=1 2>/dev/null | od -An -tu1 | awk '{for(i=1;i<=NF;i++){s+=$i;n++}} END{if(n>0) printf "%d", s/n; else print 0}')
    echo "      -> Mean RGB level: raw_dark.ppm = ${AVG_DARK}/255 | raw_bright.ppm = ${AVG_BRIGHT}/255"
    if [ "${AVG_BRIGHT}" -gt "${AVG_DARK}" ]; then
        pass "Direct I2C Subdev exposure/gain control verified (${AVG_BRIGHT} > ${AVG_DARK})!"
    else
        fail "Brightness did not increase (${AVG_BRIGHT} <= ${AVG_DARK}) — ensure lens is not covered in pitch black"
    fi
fi

# ------------------------------------------------------------------------------
# BƯỚC 4: Kiểm tra giải phóng sạch vùng nhớ CMA (munmap + close dmabuf_fd)
# ------------------------------------------------------------------------------
echo ""
echo "[4/4] Verifying 0% CMA / DMA-BUF memory leak..."
sleep 1
CMA_AFTER=$(awk '/^CmaFree:/ {print $2}' /proc/meminfo)
DIFF=$((CMA_BEFORE - CMA_AFTER))
[ "${DIFF}" -lt 0 ] && DIFF=$(( -DIFF ))
echo "      -> CmaFree before=${CMA_BEFORE} kB | after=${CMA_AFTER} kB"
if [ "${DIFF}" -le 1024 ]; then
    pass "CMA memory cleanly released back to Kernel (delta <= 1 MB)"
else
    fail "CMA memory dropped by ${DIFF} kB (possible unclosed dmabuf_fd or munmap leak!)"
fi

echo ""
echo "======================================================================"
if [ "${FAIL_COUNT}" -eq 0 ]; then
    echo " RESULT: TEST GATE 4 PASSED (${PASS_COUNT}/${PASS_COUNT} checks OK) -> READY FOR STAGE 5!"
    echo " Pull decoded Raw Bayer PPM photos to PC:"
    echo "   scp root@<IP_PI3>:/tmp/raw_dark.ppm root@<IP_PI3>:/tmp/raw_bright.ppm ."
    echo "======================================================================"
    exit 0
else
    echo " RESULT: TEST GATE 4 INCOMPLETE (${PASS_COUNT} passed, ${FAIL_COUNT} failed)"
    echo "======================================================================"
    exit 1
fi
