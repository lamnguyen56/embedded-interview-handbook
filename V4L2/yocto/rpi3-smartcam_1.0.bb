# ==============================================================================
# @file  rpi3-smartcam_1.0.bb
# @brief Recipe độc lập mẫu chuyên đóng gói riêng sản phẩm thương mại `smartcam_app`
#        (phiên bản tách module `04_smartcam/*.hpp` + `*.cpp`) kèm dịch vụ `systemd`.
# ==============================================================================

SUMMARY = "RPi3-SmartCam Modular C++17 Commercial Daemon (ISP Dual-Stream + HW H.264 + Motion)"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

DEPENDS = "libcamera gstreamer1.0 gstreamer1.0-plugins-base"
inherit pkgconfig systemd

SRC_URI = " \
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

SYSTEMD_SERVICE:${PN} = "rpi3-smartcam.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_compile() {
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
    install -d ${D}${bindir}
    install -m 0755 ${B}/smartcam_app ${D}${bindir}/smartcam_app

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/rpi3-smartcam.service ${D}${systemd_system_unitdir}/rpi3-smartcam.service
}

FILES:${PN} += "${systemd_system_unitdir}/rpi3-smartcam.service"
