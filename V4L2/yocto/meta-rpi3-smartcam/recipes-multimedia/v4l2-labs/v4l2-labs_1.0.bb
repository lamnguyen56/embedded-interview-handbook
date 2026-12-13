SUMMARY = "RPi3-SmartCam Custom C/C++ V4L2 & Media Controller Lab Tools"
DESCRIPTION = "Pure C11 diagnostic and capture tools built directly against Linux Kernel V4L2/MC UAPI"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://01_v4l2_inspector.c"

S = "${WORKDIR}"

do_compile() {
    ${CC} ${CFLAGS} ${LDFLAGS} -Wall -Wextra -Werror -O2 \
        ${WORKDIR}/01_v4l2_inspector.c -o ${B}/v4l2_inspector
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${B}/v4l2_inspector ${D}${bindir}/v4l2_inspector
}
