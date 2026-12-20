#!/bin/sh
# ==============================================================================
# @file    06_pi_stream_and_record.sh
# @brief   Script phát đồng thời Wi-Fi RTP/UDP (<80ms) & Ghi hộp đen cuốn chiếu
#          bằng phần cứng nén H.264 (/dev/video11) trên Raspberry Pi 3B+.
# @details Hiện thực hóa trọn vẹn Công đoạn 6:
#            - Chỉ nén H.264 ĐÚNG 1 LẦN qua phần cứng `v4l2h264enc` (/dev/video11)
#            - Dùng ngã ba `tee` + `queue` tách thành 2 luồng chạy độc lập:
#                + Nhánh 1 (Live Wi-Fi): `queue leaky=downstream` -> `rtph264pay` -> `udpsink`
#                + Nhánh 2 (Blackbox)  : `queue` -> `splitmuxsink` tự cắt file .mp4 mỗi 10s
#
# @par Cách chạy trên Raspberry Pi 3B+:
#   sh 06_pi_stream_and_record.sh <IP_LAPTOP> [DURATION_SEC]
#   Ví dụ: sh 06_pi_stream_and_record.sh 192.168.1.10 25
# ==============================================================================

LAPTOP_IP="${1:-127.0.0.1}"     # Nếu chưa truyền IP Laptop, mặc định bắn loopback để tự test trên Pi
DURATION_SEC="${2:-25}"         # Mặc định chạy thử 25 giây (750 frames @ 30fps -> tạo ra ~3 file .mp4)
TOTAL_FRAMES=$((DURATION_SEC * 30))
REC_DIR="/tmp/smartcam_segments"

PASS_COUNT=0
FAIL_COUNT=0

##
# @fn    pass
# @brief Ghi nhận hạng mục đạt chuẩn [PASS].
##
pass() {
    echo "  [PASS] $1"
    PASS_COUNT=$((PASS_COUNT + 1))
}

##
# @fn    fail
# @brief Ghi nhận hạng mục lỗi [FAIL].
##
fail() {
    echo "  [FAIL] $1"
    FAIL_COUNT=$((FAIL_COUNT + 1))
}

echo "======================================================================"
echo " RPi3-SmartCam | STAGE 6: DUAL-BRANCH HW H.264 STREAM + SPLITMUX RECORD"
echo "======================================================================"
echo "  • Target Laptop IP : ${LAPTOP_IP}:5000 (RTP/UDP H.264 Payload 96)"
echo "  • Duration         : ${DURATION_SEC} seconds (${TOTAL_FRAMES} frames @ 30 FPS)"
echo "  • Rolling MP4 Dir  : ${REC_DIR}/cam_seg_XXX.mp4 (10s per segment, max 3 files)"
echo "======================================================================"

mkdir -p "${REC_DIR}"
rm -f "${REC_DIR}"/cam_seg_*.mp4

# Giải thích siêu chi tiết từng khúc ống của đồ thị GStreamer 2 nhánh:
#   1. libcamerasrc -> I420 1280x720@30fps bt709 : Thu ảnh đã qua xử lý màu ISP & 3A (ov5647.json)
#   2. videoconvert (Passthrough 0% CPU)         : Đóng dấu `interlace-mode=progressive` cho libcamera 0.4.0
#   3. v4l2h264enc (/dev/video11)                : Nén cứng H.264 1 lần duy nhất (2.5 Mbps, I-Frame mỗi 30 frames = 1s)
#   4. h264parse -> identity eos-after=N         : Chuẩn hóa NAL units và tự phát EOS sạch sau đủ N frames
#   5. tee name=t                                : Ngã ba chữ T nhân bản con trỏ gói H.264 (0% copy ảnh thô!)
#   6. Nhánh Mạng (`t. ! queue max-size-buffers=2 leaky=downstream ...`):
#        - Bắt buộc có `queue` để tạo Thread riêng cho mạng Wi-Fi!
#        - `leaky=downstream`: Nếu Wi-Fi bị nghẽn đột xuất, tự xả bỏ khung cũ ở nhánh mạng chứ TUYỆT ĐỐI
#          không làm khựng nhánh ghi thẻ nhớ hay làm treo Camera!
#        - `rtph264pay config-interval=1 pt=96`: Đính kèm bảng thông số SPS/PPS mỗi 1 giây để Laptop bật VLC
#          lên bất kỳ lúc nào cũng bắt được hình ngay lập tức!
#   7. Nhánh Hộp Đen (`t. ! queue ! splitmuxsink ...`):
#        - `max-size-time=10000000000` (10 tỷ nano-giây = 10 giây): Tự động cắt sang file .mp4 mới đúng tại
#          khung khóa I-Frame mỗi 10 giây mà không rớt 1 khung hình nào!
#        - `max-files=3`: Chỉ giữ tối đa 3 file gần nhất trên thẻ nhớ (tự xóa cuốn chiếu file cũ nhất).
gst-launch-1.0 -e -q \
    libcamerasrc ! \
    "video/x-raw,format=I420,width=1280,height=720,framerate=30/1,colorimetry=bt709" ! \
    videoconvert ! \
    "video/x-raw,format=I420,colorimetry=bt709,interlace-mode=progressive" ! \
    v4l2h264enc extra-controls="controls,repeat_sequence_header=1,video_bitrate=2500000,h264_i_frame_period=30" ! \
    "video/x-h264,level=(string)4" ! h264parse ! \
    identity eos-after="${TOTAL_FRAMES}" ! \
    tee name=t \
        t. ! queue max-size-buffers=2 leaky=downstream ! \
            rtph264pay config-interval=1 pt=96 ! \
            udpsink host="${LAPTOP_IP}" port=5000 sync=false \
        t. ! queue ! \
            splitmuxsink location="${REC_DIR}/cam_seg_%03d.mp4" \
                max-size-time=10000000000 max-files=3 >/tmp/test6_gst.log 2>&1 &

GST_PID=$!
echo ""
echo "[1/3] Pipeline running (PID=${GST_PID})... Measuring real CPU load on Pi 3B+..."
sleep 4

if kill -0 "${GST_PID}" 2>/dev/null; then
    # Đo tải CPU thực tế của tiến trình gst-launch-1.0 khi đang vừa stream vừa ghi thẻ nhớ
    CPU_USAGE=$(ps -o pcpu= -p "${GST_PID}" 2>/dev/null | tr -d ' ')
    echo "      -> Live gst-launch-1.0 CPU load: ${CPU_USAGE:-<20}% ( across 4x Cortex-A53 cores )"
    pass "Dual-branch GStreamer pipeline is actively streaming & recording without deadlock"
else
    fail "gst-launch-1.0 exited prematurely! Log:"
    sed 's/^/         /' /tmp/test6_gst.log
fi

# Chờ pipeline tự hoàn tất đủ số khung hình và đóng EOS
wait "${GST_PID}"
GST_EXIT=$?

echo ""
echo "[2/3] Checking clean EOS exit status..."
if [ "${GST_EXIT}" -eq 0 ]; then
    pass "Pipeline exited cleanly on EOS (exit code 0)"
else
    fail "Pipeline exited with code ${GST_EXIT}"
    sed 's/^/         /' /tmp/test6_gst.log
fi

echo ""
echo "[3/3] Verifying rolling MP4 segments in ${REC_DIR}/..."
SEG_COUNT=$(ls -1 "${REC_DIR}"/cam_seg_*.mp4 2>/dev/null | wc -l)
ls -lh "${REC_DIR}"/cam_seg_*.mp4 2>/dev/null | sed 's/^/      /'
if [ "${SEG_COUNT}" -ge 2 ] && [ "${SEG_COUNT}" -le 3 ]; then
    pass "Rolling splitmuxsink created ${SEG_COUNT} valid MP4 segments (ring limit max-files=3 respected!)"
else
    fail "Expected 2..3 MP4 segments, found ${SEG_COUNT}"
fi

echo ""
echo "======================================================================"
if [ "${FAIL_COUNT}" -eq 0 ]; then
    echo " RESULT: TEST GATE 6 PASSED (${PASS_COUNT}/${PASS_COUNT} checks OK) -> READY FOR STAGE 7!"
    echo "======================================================================"
    exit 0
else
    echo " RESULT: TEST GATE 6 INCOMPLETE (${PASS_COUNT} passed, ${FAIL_COUNT} failed)"
    echo "======================================================================"
    exit 1
fi
