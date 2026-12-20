# ==============================================================================
# @file  v4l2-labs_1.0.bb
# @brief Yocto Recipe tổng hợp biên dịch chéo trọn bộ 4 công cụ C11/C++17 & systemd:
#          1. v4l2_inspector    (Stage 2: Quét V4L2 QUERYCAP & Media Topology)
#          2. v4l2_raw_unicam   (Stage 4: Direct V4L2 C11 Raw Bayer + Subdev I2C)
#          3. libcamera_dual_3a (Stage 5: C++17 libcamera Dual-Stream ISP & 3A)
#          4. smartcam_app      (Stage 7: Sản phẩm hoàn chỉnh tách module 04_smartcam/)
# ==============================================================================

SUMMARY = "RPi3-SmartCam Complete C11/C++17 V4L2, libcamera & GStreamer Suite"
DESCRIPTION = "End-to-end Embedded Linux Camera tools and modular systemd daemon for Raspberry Pi 3B+ & OV5647"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

# Yêu cầu BitBake nạp sẵn headers & thư viện của cả libcamera và GStreamer (core + app)
DEPENDS = "libcamera gstreamer1.0 gstreamer1.0-plugins-base"

# Kế thừa pkgconfig (tìm đường dẫn thư viện) và systemd (tự đăng ký dịch vụ khởi động cùng OS)
inherit pkgconfig systemd

SRC_URI = " \
    file://01_v4l2_inspector.c \
    file://02_v4l2_raw_unicam.c \
    file://03_libcamera_dual_3a.cpp \
    file://04_smartcam/smartcam_types.hpp \
    file://04_smartcam/dual_camera_capture.hpp \
    file://04_smartcam/dual_camera_capture.cpp \
    file://04_smartcam/motion_detector.hpp \
    file://04_smartcam/motion_detector.cpp \
    file://04_smartcam/h264_stream_engine.hpp \
    file://04_smartcam/h264_stream_engine.cpp \
    file://04_smartcam/event_mp4_recorder.hpp \
    file://04_smartcam/event_mp4_recorder.cpp \
    file://04_smartcam/main.cpp \
    file://rpi3-smartcam.service \
"

S = "${WORKDIR}"

# Tự động kích hoạt dịch vụ rpi3-smartcam.service khởi chạy ngay khi cắm nguồn điện
SYSTEMD_SERVICE:${PN} = "rpi3-smartcam.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_compile() {
    # 1. [Công đoạn 2] Biên dịch C11 thuần: v4l2_inspector
    ${CC} ${CFLAGS} ${LDFLAGS} -Wall -Wextra -Werror -O2 \
        ${WORKDIR}/01_v4l2_inspector.c -o ${B}/v4l2_inspector

    # 2. [Công đoạn 4] Biên dịch C11 thuần: v4l2_raw_unicam
    ${CC} ${CFLAGS} ${LDFLAGS} -Wall -Wextra -Werror -O2 \
        ${WORKDIR}/02_v4l2_raw_unicam.c -o ${B}/v4l2_raw_unicam

    # 3. [Công đoạn 5] Biên dịch C++17 với libcamera: libcamera_dual_3a
    ${CXX} ${CXXFLAGS} ${LDFLAGS} -std=c++17 -Wall -Wextra -Werror -O2 \
        $(pkg-config --cflags libcamera) \
        ${WORKDIR}/03_libcamera_dual_3a.cpp -o ${B}/libcamera_dual_3a \
        $(pkg-config --libs libcamera)

    # 4. [Công đoạn 7] Biên dịch sản phẩm hoàn chỉnh C++17 (tách 5 module trong 04_smartcam/):
    #    Lưu ý: Đặt $(pkg-config --libs ...) ở CUỐI câu lệnh để vượt qua cờ -Wl,--as-needed của Yocto!
    ${CXX} ${CXXFLAGS} ${LDFLAGS} -std=c++17 -Wall -Wextra -Werror -O2 \
        -I${WORKDIR}/04_smartcam \
        $(pkg-config --cflags libcamera gstreamer-1.0 gstreamer-app-1.0) \
        ${WORKDIR}/04_smartcam/main.cpp \
        ${WORKDIR}/04_smartcam/dual_camera_capture.cpp \
        ${WORKDIR}/04_smartcam/motion_detector.cpp \
        ${WORKDIR}/04_smartcam/h264_stream_engine.cpp \
        ${WORKDIR}/04_smartcam/event_mp4_recorder.cpp \
        -o ${B}/smartcam_app \
        $(pkg-config --libs libcamera gstreamer-1.0 gstreamer-app-1.0)
}

do_install() {
    # Cài đặt 4 chương trình nhị phân ARM64 vào /usr/bin/
    install -d ${D}${bindir}
    install -m 0755 ${B}/v4l2_inspector    ${D}${bindir}/v4l2_inspector
    install -m 0755 ${B}/v4l2_raw_unicam   ${D}${bindir}/v4l2_raw_unicam
    install -m 0755 ${B}/libcamera_dual_3a ${D}${bindir}/libcamera_dual_3a
    install -m 0755 ${B}/smartcam_app      ${D}${bindir}/smartcam_app

    # Cài đặt systemd unit file vào /lib/systemd/system/
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/rpi3-smartcam.service ${D}${systemd_system_unitdir}/rpi3-smartcam.service
}

FILES:${PN} += "${systemd_system_unitdir}/rpi3-smartcam.service"
