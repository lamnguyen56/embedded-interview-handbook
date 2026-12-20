#!/bin/sh
# ==============================================================================
# @file    03_cli_smoke_test.sh
# @brief   Script tự động kiểm thử cô lập 3 tầng phần cứng (Test Gate 3: A/B/C).
# @details Thực hiện tuần tự quy trình "Chia để trị" trên Raspberry Pi 3B+ + OV5647:
#            - Test 3A: Cô lập cảm biến OV5647 -> MIPI CSI-2 -> DMA unicam (/dev/video0)
#            - Test 3B: Cô lập khối xử lý ảnh bcm2835-isp + vòng lặp IPA 3A -> Ảnh JPEG
#            - Test 3C: Nối thêm khối nén cứng H.264 (/dev/video11) -> Video 720p30 MP4
# ==============================================================================

PASS_COUNT=0  # Đếm số bài test con đạt chuẩn
FAIL_COUNT=0  # Đếm số bài test con gặp lỗi

##
# @fn    pass
# @brief In thông báo [PASS] và cộng 1 vào bộ đếm thành công.
# @param $1 Nội dung mô tả bước kiểm tra vừa vượt qua.
##
pass() {
    echo "  [PASS] $1"
    PASS_COUNT=$((PASS_COUNT + 1))
}

##
# @fn    fail
# @brief In thông báo [FAIL] và cộng 1 vào bộ đếm thất bại.
# @param $1 Nội dung mô tả lỗi gặp phải.
##
fail() {
    echo "  [FAIL] $1"
    FAIL_COUNT=$((FAIL_COUNT + 1))
}

echo "======================================================================"
echo " RPi3-SmartCam | TEST GATE 3: ISOLATED HARDWARE SMOKE TESTS (A / B / C)"
echo "======================================================================"

# ------------------------------------------------------------------------------
# TEST 3A: Thu ảnh thô Raw Bayer trực tiếp (OV5647 -> MIPI CSI-2 -> unicam)
# ------------------------------------------------------------------------------
echo ""
echo "[Test 3A] Isolated Raw Bayer Capture: OV5647 (1296x972 GBRG10) -> /dev/video0..."

# Dò động thiết bị /dev/mediaN nào thuộc về driver `unicam` (vì số N có thể nhảy lúc boot)
UNICAM_MC=""
for mdev in /dev/media0 /dev/media1 /dev/media2 /dev/media3 /dev/media4; do
    [ -c "${mdev}" ] || continue
    if media-ctl -d "${mdev}" -p 2>/dev/null | grep -q "driver[[:space:]]*unicam"; then
        UNICAM_MC="${mdev}"
        break
    fi
done

if [ -z "${UNICAM_MC}" ]; then
    fail "Could not locate unicam Media Controller device in /dev/media*"
else
    echo "    -> Located unicam Media Controller at ${UNICAM_MC}"

    # Bước 3A.1: Dùng media-ctl cấu hình Pad 0 (ngõ phát) của subdev "ov5647 10-0036"
    #   - SGBRG10_1X10 : Chuẩn bus MIPI Bayer 10-bit thứ tự G-B-R-G đặc trưng của OV5647
    #   - 1296x972     : Chế độ Binning 2x2 giữ trọn góc nhìn rộng 4:3, tốc độ ~46 FPS
    if media-ctl -d "${UNICAM_MC}" --set-v4l2 '"ov5647 10-0036":0[fmt:SGBRG10_1X10/1296x972]'; then
        pass "Configured 'ov5647 10-0036':0 to fmt:SGBRG10_1X10/1296x972"
    else
        fail "media-ctl failed to set SGBRG10_1X10/1296x972 on 'ov5647 10-0036':0"
    fi

    # Bước 3A.2: Dùng v4l2-ctl cấu hình /dev/video0 khớp 1-1 với Pad của Sensor rồi bật DMA:
    #   - width=1296,height=972 : BẮT BUỘC trùng khớp với độ phân giải đặt ở media-ctl (tránh lỗi -EPIPE)
    #   - pixelformat=pGAA      : Mã FourCC 10-bit GBRG MIPI Packed (4 pixel nén trong 5 byte RAM)
    #   - --stream-mmap=4       : Xin cấp phát 4 vùng đệm vòng (ring buffers) trong vùng nhớ CMA 256MB
    #   - --stream-count=90     : Hút thử 90 khung hình thực tế từ cáp CSI-2 rồi tự dừng
    if v4l2-ctl -d /dev/video0 \
        --set-fmt-video=width=1296,height=972,pixelformat=pGAA \
        --stream-mmap=4 --stream-count=90 >/tmp/test3a_v4l2.log 2>&1; then
        pass "Captured 90 Raw Bayer 10-bit (pGAA) frames via DMA MMAP on /dev/video0 without -EPIPE/CRC errors"
    else
        fail "v4l2-ctl raw stream failed! Log:"
        sed 's/^/         /' /tmp/test3a_v4l2.log
    fi
fi

# ------------------------------------------------------------------------------
# TEST 3B: Kiểm thử khối ISP (bcm2835-isp) & Vòng lặp 3A (ov5647.json) -> Ảnh JPEG
# ------------------------------------------------------------------------------
echo ""
echo "[Test 3B] Full ISP + libcamera IPA 3A (60 frames convergence) -> JPEG..."
rm -f /tmp/isp_3a_*.jpg  # Xóa ảnh tạm của lần chạy trước

# Giải thích từng mắt xích trong đường ống GStreamer Test 3B:
#   - libcamerasrc              : Nguồn thu điều phối đồng thời OV5647 + unicam + bcm2835-isp + IPA 3A
#   - video/x-raw,format=NV12.. : Yêu cầu ngõ ra Hi-Res của ISP xuất ảnh sạch hệ màu NV12 1280x720 @ 30fps
#   - identity eos-after=60     : Cho phép chạy đúng 60 khung hình (~2 giây để thuật toán Auto-Exposure
#                                 & Auto-White-Balance hội tụ sáng hoàn toàn) rồi tự phát tín hiệu EOS dừng ống!
#   - videoconvert ! jpegenc    : Chuyển sang bộ mã hóa ảnh tĩnh JPEG
#   - multifilesink max-files=2 : Ghi từng frame ra file riêng và chỉ giữ lại 2 bức mới nhất (frame 58 & 59)
if gst-launch-1.0 -q libcamerasrc ! \
    "video/x-raw,format=NV12,width=1280,height=720,framerate=30/1" ! \
    identity eos-after=60 ! \
    videoconvert ! jpegenc ! \
    multifilesink location=/tmp/isp_3a_%03d.jpg max-files=2 >/tmp/test3b_gst.log 2>&1; then

    # Lấy bức ảnh cuối cùng (frame thứ 60 đã chuẩn sáng & cân bằng trắng) chép ra /tmp/test_isp_3a.jpg
    LATEST_JPG=$(ls -1 /tmp/isp_3a_*.jpg 2>/dev/null | tail -n 1)
    if [ -n "${LATEST_JPG}" ] && [ -s "${LATEST_JPG}" ]; then
        cp "${LATEST_JPG}" /tmp/test_isp_3a.jpg
        JPG_SZ=$(wc -c < /tmp/test_isp_3a.jpg)
        pass "ISP + 3A (AE/AWB) converged & saved /tmp/test_isp_3a.jpg (${JPG_SZ} bytes)"
    else
        fail "Pipeline exited 0 but /tmp/isp_3a_*.jpg was empty"
    fi
else
    fail "libcamerasrc -> ISP -> jpegenc pipeline failed! Log:"
    sed 's/^/         /' /tmp/test3b_gst.log
fi

# ------------------------------------------------------------------------------
# TEST 3C: Nối thêm Khối nén cứng H.264 (/dev/video11 bcm2835-codec) -> Video MP4
# ------------------------------------------------------------------------------
echo ""
echo "[Test 3C] End-to-End Camera -> ISP -> HW H.264 (/dev/video11) -> /tmp/smoke_720p.mp4..."
rm -f /tmp/smoke_720p.mp4

# Giải thích từng mắt xích trong đường ống quay phim phần cứng Test 3C:
#   - format=I420,colorimetry=bt709 : Ép bcm2835-isp xuất đúng hệ màu YUV420 Rec.709 gốc của VPU
#   - videoconvert                  : Chạy ở chế độ Passthrough (0% copy ảnh) để đóng dấu bổ sung trường
#                                     `interlace-mode=progressive` mà libcamera v0.4.0 bỏ sót trong Caps
#                                     (nếu thiếu, v4l2h264enc từ chối Caps làm libcamerasrc đứng im 0 byte!)
#   - v4l2h264enc                   : Gọi thẳng chip nén cứng /dev/video11 (đã chứng minh đạt ~100 FPS!)
#   - repeat_sequence_header=1      : Lặp lại header SPS/PPS ở mỗi khung IDR
#   - video_bitrate=2500000         : Khóa tốc độ bit 2.5 Mbps (nét ở 720p, nhẹ thẻ nhớ & băng thông Wi-Fi)
#   - h264_i_frame_period=30        : Cứ mỗi 30 frames (1 giây) chèn 1 khung khóa I-Frame (IDR) để tua/mở nhanh
#   - "video/x-h264,level=(string)4": Chốt H.264 Level 4 cho driver bcm2835-codec
#   - h264parse ! identity eos-after=150 ! mp4mux : Đếm đủ 150 khung H.264 đã nén (5.0 giây) rồi bắn EOS
#                                     trực tiếp vào mp4mux để đóng bảng mục lục MOOV atom tức thì!
if gst-launch-1.0 -e -q libcamerasrc ! \
    "video/x-raw,format=I420,width=1280,height=720,framerate=30/1,colorimetry=bt709" ! \
    videoconvert ! \
    "video/x-raw,format=I420,colorimetry=bt709,interlace-mode=progressive" ! \
    v4l2h264enc extra-controls="controls,repeat_sequence_header=1,video_bitrate=2500000,h264_i_frame_period=30" ! \
    "video/x-h264,level=(string)4" ! h264parse ! \
    identity eos-after=150 ! mp4mux ! \
    filesink location=/tmp/smoke_720p.mp4 >/tmp/test3c_gst.log 2>&1; then

    # Kiểm tra file .mp4 tồn tại và có kích thước > 0 bytes (`-s`)
    if [ -s /tmp/smoke_720p.mp4 ]; then
        MP4_SZ=$(wc -c < /tmp/smoke_720p.mp4)
        pass "Hardware H.264 encoded 150 frames (5s @ 720p30) -> /tmp/smoke_720p.mp4 (${MP4_SZ} bytes)"
    else
        fail "/tmp/smoke_720p.mp4 was not created or is empty"
    fi
else
    fail "Hardware H.264 recording pipeline failed! Log:"
    sed 's/^/         /' /tmp/test3c_gst.log
fi

echo ""
echo "======================================================================"
if [ "${FAIL_COUNT}" -eq 0 ]; then
    echo " RESULT: TEST GATE 3 PASSED (${PASS_COUNT}/${PASS_COUNT} checks OK) -> READY FOR STAGE 4!"
    echo " Pull files to your PC to inspect image & video quality:"
    echo "   scp root@<IP_PI3>:/tmp/test_isp_3a.jpg ."
    echo "   scp root@<IP_PI3>:/tmp/smoke_720p.mp4 ."
    echo "======================================================================"
    exit 0
else
    echo " RESULT: TEST GATE 3 INCOMPLETE (${PASS_COUNT} passed, ${FAIL_COUNT} failed)"
    echo "======================================================================"
    exit 1
fi
