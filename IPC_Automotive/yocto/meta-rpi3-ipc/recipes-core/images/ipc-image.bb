SUMMARY = "Automotive EV Digital Cockpit (IPC) & VCU Linux Image for Raspberry Pi 3B+"
LICENSE = "MIT"

require recipes-core/images/core-image-base.bb

IMAGE_FEATURES += "ssh-server-openssh tools-debug hwcodecs"

IMAGE_INSTALL:append = " \
    kernel-modules \
    i2c-tools \
    v4l-utils \
    media-ctl \
    drm-utils \
    qtbase \
    qtbase-plugins \
    qtdeclarative \
    qtdeclarative-qmlplugins \
    qtquickcontrols2 \
    qtquickcontrols2-qmlplugins \
    qtgraphicaleffects-qmlplugins \
    qtserialport \
    qtmultimedia \
    qtmultimedia-plugins \
    qtmultimedia-qmlplugins \
    ttf-dejavu-sans \
    ttf-dejavu-sans-mono \
    libcamera \
    libcamera-gst \
    gstreamer1.0 \
    gstreamer1.0-plugins-base \
    gstreamer1.0-plugins-good \
    gstreamer1.0-plugins-bad \
"

# Dự phòng thêm 512MB trống trên RootFS cho NVRAM (/var/lib/ipc), log DTC & binary test
IMAGE_ROOTFS_EXTRA_SPACE = "524288"
