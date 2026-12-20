#!/bin/sh
# ==============================================================================
# @file    02_export_media_graph.sh
# @brief   Script tự động nghiệm thu Công đoạn 2 & Xuất đồ thị Media Controller.
# @details Kiểm tra 5 hạng mục trên Raspberry Pi 3B+ (BCM2837B0 + OV5647):
#            1. Cơ chế tự nạp i2c-dev lúc boot (/dev/i2c-10 sẵn sàng)
#            2. Trạng thái nạp đủ 4 driver V4L2 trong lsmod
#            3. Sự tồn tại của các node /dev/video0, /dev/video11, /dev/video13..16
#            4. Liên kết Media Controller [ENABLED,IMMUTABLE] & xuất file .dot
#            5. Công cụ C tự viết `v4l2_inspector`
# ==============================================================================

PASS_COUNT=0  # Biến đếm số tiêu chí đạt (PASS)
FAIL_COUNT=0  # Biến đếm số tiêu chí chưa đạt (FAIL)

##
# @fn    pass
# @brief Ghi nhận 1 hạng mục kiểm tra thành công và tăng bộ đếm PASS_COUNT.
# @param $1 Chuỗi thông báo kết quả đạt.
##
pass() {
    echo "  [PASS] $1"
    PASS_COUNT=$((PASS_COUNT + 1))
}

##
# @fn    fail
# @brief Ghi nhận 1 hạng mục kiểm tra thất bại và tăng bộ đếm FAIL_COUNT.
# @param $1 Chuỗi mô tả nguyên nhân lỗi và gợi ý xử lý.
##
fail() {
    echo "  [FAIL] $1"
    FAIL_COUNT=$((FAIL_COUNT + 1))
}

echo "======================================================================"
echo " RPi3-SmartCam | TEST GATE 2: KERNEL MODULES, MEDIA GRAPH & V4L2 NODES"
echo "======================================================================"

# ------------------------------------------------------------------------------
# BƯỚC 1: Kiểm tra cơ chế tự động nạp `i2c-dev` sau khi reboot
# ------------------------------------------------------------------------------
echo ""
echo "[1/5] Checking persistent i2c-dev autoload & /dev/i2c-10..."
# Kiểm tra xem i2c-dev đã được nhúng built-in (=y) HOẶC đã khai báo trong modules-load.d chưa
if grep -q "i2c-dev" /lib/modules/"$(uname -r)"/modules.builtin 2>/dev/null || \
   grep -rq "i2c-dev" /etc/modules-load.d/ /usr/lib/modules-load.d/ 2>/dev/null; then
    pass "i2c-dev is configured for automatic boot loading (builtin or modules-load.d)"
else
    fail "i2c-dev is NOT in /etc/modules-load.d/ yet! Run: echo i2c-dev > /etc/modules-load.d/i2c.conf"
fi

# Cờ `-c` trong shell kiểm tra đường dẫn có tồn tại và đúng là Character Device hay không
if [ -c /dev/i2c-10 ]; then
    pass "/dev/i2c-10 is ready without manual modprobe"
else
    fail "/dev/i2c-10 is missing"
fi

# ------------------------------------------------------------------------------
# BƯỚC 2: Kiểm tra đủ 4 nhóm Kernel Module V4L2 đã nạp vào nhân Linux
# ------------------------------------------------------------------------------
echo ""
echo "[2/5] Checking loaded V4L2 Kernel Drivers (lsmod)..."
LSMOD_OUT=$(lsmod)  # Chụp bảng danh sách module đang sống trong RAM một lần
for mod in ov5647 bcm2835_unicam bcm2835_isp bcm2835_codec; do
    # Regex `^${mod} ` khớp chính xác tên module ở đầu dòng của lsmod
    if echo "${LSMOD_OUT}" | grep -q "^${mod} "; then
        pass "Kernel module '${mod}' is loaded"
    else
        fail "Kernel module '${mod}' is NOT loaded in lsmod"
    fi
done

# ------------------------------------------------------------------------------
# BƯỚC 3: Kiểm tra sự xuất hiện của các cổng /dev/video* trọng yếu
#   - /dev/video0      : Cổng thu Raw Bayer từ bcm2835-unicam
#   - /dev/video11     : Khối nén cứng H.264 M2M (bcm2835-codec-encode)
#   - /dev/video13..16 : Khối xử lý màu ISP M2M (ngõ vào Raw, Hi-Res, Lo-Res, 3A Stats)
# ------------------------------------------------------------------------------
echo ""
echo "[3/5] Checking core V4L2 Device Nodes (/dev/video0, /dev/video11, /dev/video13..16)..."
for vnode in /dev/video0 /dev/video11 /dev/video13 /dev/video14 /dev/video15 /dev/video16; do
    if [ -c "${vnode}" ]; then
        pass "Device node ${vnode} exists"
    else
        fail "Device node ${vnode} is MISSING"
    fi
done

# ------------------------------------------------------------------------------
# BƯỚC 4: Quét /dev/media0..3 để tìm đúng khối `unicam`, kiểm tra link nối với
#         cảm biến `ov5647 10-0036` và xuất đồ thị Graphviz ra /tmp/media*.dot
# ------------------------------------------------------------------------------
echo ""
echo "[4/5] Checking Media Controller link (ov5647 10-0036 -> unicam-image) & exporting .dot..."
FOUND_UNICAM_MC=0
for mdev in /dev/media0 /dev/media1 /dev/media2 /dev/media3; do
    [ -c "${mdev}" ] || continue  # Bỏ qua nếu /dev/mediaN không tồn tại
    MNAME=$(basename "${mdev}")

    # `--print-dot` xuất cấu trúc Entities/Pads/Links sang ngôn ngữ đồ thị Graphviz (.dot)
    media-ctl -d "${mdev}" --print-dot > "/tmp/${MNAME}.dot" 2>/dev/null

    # `-p` in chi tiết toàn bộ topology dạng văn bản để kiểm tra tên driver & trạng thái link
    MP_OUT=$(media-ctl -d "${mdev}" -p 2>/dev/null)
    if echo "${MP_OUT}" | grep -q "unicam"; then
        FOUND_UNICAM_MC=1
        echo "    -> Found unicam Media Controller at ${mdev} (exported /tmp/${MNAME}.dot)"
        if echo "${MP_OUT}" | grep -q "ov5647 10-0036" && echo "${MP_OUT}" | grep -q "ENABLED,IMMUTABLE"; then
            pass "MC link 'ov5647 10-0036' -> 'unicam-image' is [ENABLED,IMMUTABLE] on ${mdev}"
        else
            fail "unicam on ${mdev} does NOT show active 'ov5647 10-0036' [ENABLED,IMMUTABLE] link!"
        fi
    fi
done
if [ "${FOUND_UNICAM_MC}" -eq 0 ]; then
    fail "No Media Controller device for unicam found!"
fi

# ------------------------------------------------------------------------------
# BƯỚC 5: Kiểm tra file thực thi C tự viết `v4l2_inspector` đã được cài lên board chưa
# ------------------------------------------------------------------------------
echo ""
echo "[5/5] Checking custom C tool 'v4l2_inspector'..."
if command -v v4l2_inspector >/dev/null 2>&1; then
    pass "Found custom C tool $(command -v v4l2_inspector)"
elif [ -x ./v4l2_inspector ]; then
    pass "Found custom C tool ./v4l2_inspector"
else
    fail "Custom C binary 'v4l2_inspector' not found in PATH or current dir (compile & copy 01_v4l2_inspector.c)"
fi

echo ""
echo "======================================================================"
if [ "${FAIL_COUNT}" -eq 0 ]; then
    echo " RESULT: TEST GATE 2 PASSED (${PASS_COUNT}/${PASS_COUNT} checks OK) -> READY FOR STAGE 3!"
    echo "======================================================================"
    exit 0
else
    echo " RESULT: TEST GATE 2 INCOMPLETE (${PASS_COUNT} passed, ${FAIL_COUNT} failed)"
    echo "======================================================================"
    exit 1
fi
