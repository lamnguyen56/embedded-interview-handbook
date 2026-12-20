#!/bin/sh
# ==============================================================================
# @file    04_laptop_viewer.sh
# @brief   Script mở cửa sổ xem trực tiếp luồng Video H.264 độ trễ thấp (<80ms)
#          truyền qua Wi-Fi RTP/UDP (cổng 5000) từ Raspberry Pi 3B+.
# @details Hỗ trợ tự động tìm GStreamer (`gst-launch-1.0`) hoặc FFmpeg (`ffplay`)
#          trên máy tính Linux / macOS / Windows Git-Bash.
#
# @par Cách chạy trên Laptop:
#   sh 04_laptop_viewer.sh [UDP_PORT]
# ==============================================================================

PORT="${1:-5000}"  # Mặc định lắng nghe trên cổng UDP 5000 nếu không truyền tham số

echo "======================================================================"
echo " RPi3-SmartCam | LAPTOP LOW-LATENCY RTP/H.264 VIEWER (UDP PORT ${PORT})"
echo "======================================================================"
echo " -> Waiting for H.264 RTP packets from Raspberry Pi 3B+ on UDP:${PORT}..."
echo " -> Tip: Remember to allow UDP port ${PORT} through your Laptop Firewall!"
echo ""

# Ưu tiên 1: Dùng GStreamer với `sync=false` (hiển thị ngay khi giải mã xong, độ trễ < 80ms)
if command -v gst-launch-1.0 >/dev/null 2>&1; then
    # Giải thích từng mắt xích phía máy thu (Laptop):
    #   - udpsrc port=5000          : Mở socket UDP hứng các gói tin RTP từ Wi-Fi
    #   - application/x-rtp,...     : Khai báo định dạng RTP Payload 96 (chuẩn H.264, xung nhịp 90kHz)
    #   - rtpjitterbuffer latency=30: Đệm chống rung mạng chỉ 30ms (giữ hình mượt mà vẫn siêu nhạy)
    #   - rtph264depay ! h264parse  : Bóc vỏ RTP, ghép các mảnh nhỏ thành khung NAL H.264 hoàn chỉnh
    #   - avdec_h264 ! videoconvert : Giải mã H.264 trên CPU/GPU Laptop sang hệ màu màn hình
    #   - autovideosink sync=false  : Vẽ thẳng lên màn hình ngay lập tức, bỏ qua chờ đồng hồ hệ thống!
    exec gst-launch-1.0 -v \
        udpsrc port="${PORT}" \
            caps="application/x-rtp,media=(string)video,clock-rate=(int)90000,encoding-name=(string)H264,payload=(int)96" ! \
        rtpjitterbuffer latency=30 drop-on-latency=true ! \
        rtph264depay ! h264parse ! avdec_h264 ! videoconvert ! \
        autovideosink sync=false

# Ưu tiên 2: Dùng FFplay (có sẵn khi cài FFmpeg trên Windows / Linux) ở chế độ nobuffer
elif command -v ffplay >/dev/null 2>&1; then
    SCRIPT_DIR=$(dirname "$0")
    exec ffplay -protocol_whitelist file,udp,rtp \
        -fflags nobuffer -flags low_delay -framedrop \
        "${SCRIPT_DIR}/stream_5000.sdp"
else
    echo "[ERROR] Neither 'gst-launch-1.0' nor 'ffplay' found in PATH."
    echo "        On Windows, open 'scripts/stream_5000.sdp' directly with VLC Media Player!"
    exit 1
fi
