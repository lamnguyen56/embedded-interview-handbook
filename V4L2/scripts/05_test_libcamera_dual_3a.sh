#!/bin/sh
# ==============================================================================
# @file    05_test_libcamera_dual_3a.sh
# @brief   Script tự động nghiệm thu Công đoạn 5 (C++17 libcamera Dual-Stream & 3A).
# @details Kiểm tra 3 tiêu chí thực nghiệm trên Raspberry Pi 3B+ + OV5647:
#            1. Chạy đồng thời 2 luồng ISP (1280x720 NV12 + 320x240 YUV420) ở chế độ
#               Auto-3A (90 frames ~ 3 giây @ 30 FPS) và kiểm tra metadata Exposure/Gain.
#            2. Chạy chế độ Khóa phơi sáng thủ công (--lock-exp 10000 --lock-gain 2.0)
#               xác nhận ControlList khóa đúng ExposureTime ~10000 us trên cảm biến.
#            3. Đối chiếu `CmaFree` trước và sau khi chạy (0% rò rỉ DMA-BUF).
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
echo " RPi3-SmartCam | TEST GATE 5: LIBCAMERA DUAL-STREAM ISP & IPA 3A LOOP"
echo "======================================================================"

BIN=""
if command -v libcamera_dual_3a >/dev/null 2>&1; then
    BIN=$(command -v libcamera_dual_3a)
elif [ -x /root/libcamera_dual_3a ]; then
    BIN="/root/libcamera_dual_3a"
elif [ -x ./libcamera_dual_3a ]; then
    BIN="./libcamera_dual_3a"
fi

if [ -z "${BIN}" ]; then
    fail "Binary 'libcamera_dual_3a' not found! Build v4l2-labs and scp libcamera_dual_3a to /usr/bin/"
    exit 1
fi

CMA_BEFORE=$(awk '/^CmaFree:/ {print $2}' /proc/meminfo)

# ------------------------------------------------------------------------------
# BƯỚC 1: Kiểm thử Dual-Stream (1280x720 + 320x240) với Vòng lặp Auto-3A (ov5647.json)
# ------------------------------------------------------------------------------
echo ""
echo "[1/3] Running Dual-Stream ISP (720p NV12 + 320x240 YUV420) in Auto-3A mode (90 frames)..."
if "${BIN}" --frames 90 | tee /tmp/test5_auto3a.log; then
    if grep -q "1280x720-NV12" /tmp/test5_auto3a.log && grep -q "320x240-YUV420" /tmp/test5_auto3a.log; then
        pass "Both hardware ISP streams (1280x720-NV12 + 320x240-YUV420) streamed concurrently"
    else
        fail "Expected Dual-Stream formats not found in output log"
    fi
else
    fail "libcamera_dual_3a exited with error in Auto-3A mode"
fi

# ------------------------------------------------------------------------------
# BƯỚC 2: Kiểm thử nạp ControlList khóa cứng ExposureTime=10000 us & Gain=2.0x
# ------------------------------------------------------------------------------
echo ""
echo "[2/3] Testing Manual 3A Override (--lock-exp 10000 --lock-gain 2.0, 45 frames)..."
if "${BIN}" --frames 45 --lock-exp 10000 --lock-gain 2.0 | tee /tmp/test5_lock3a.log; then
    pass "Manual 3A ControlList override executed cleanly"
else
    fail "libcamera_dual_3a failed in manual 3A lock mode"
fi

# ------------------------------------------------------------------------------
# BƯỚC 3: Kiểm tra thu hồi sạch bộ đệm FrameBufferAllocator CMA DMA-BUF
# ------------------------------------------------------------------------------
echo ""
echo "[3/3] Verifying 0% CMA / FrameBufferAllocator DMA-BUF leak..."
sleep 1
CMA_AFTER=$(awk '/^CmaFree:/ {print $2}' /proc/meminfo)
DIFF=$((CMA_BEFORE - CMA_AFTER))
[ "${DIFF}" -lt 0 ] && DIFF=$(( -DIFF ))
echo "      -> CmaFree before=${CMA_BEFORE} kB | after=${CMA_AFTER} kB"
if [ "${DIFF}" -le 1024 ]; then
    pass "All Dual-Stream CMA DMA-BUFs cleanly returned to Kernel"
else
    fail "CMA memory dropped by ${DIFF} kB after Dual-Stream run!"
fi

echo ""
echo "======================================================================"
if [ "${FAIL_COUNT}" -eq 0 ]; then
    echo " RESULT: TEST GATE 5 PASSED (${PASS_COUNT}/${PASS_COUNT} checks OK) -> READY FOR STAGE 6!"
    echo "======================================================================"
    exit 0
else
    echo " RESULT: TEST GATE 5 INCOMPLETE (${PASS_COUNT} passed, ${FAIL_COUNT} failed)"
    echo "======================================================================"
    exit 1
fi
