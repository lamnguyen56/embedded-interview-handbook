SUMMARY = "Custom Embedded Linux V4L2 Image for Raspberry Pi 3B+ & OV5647"
LICENSE = "MIT"

require recipes-core/images/core-image-base.bb

IMAGE_FEATURES += "ssh-server-openssh tools-debug hwcodecs"

IMAGE_INSTALL:append = " \
    kernel-modules \
    i2c-tools \
    dtc \
    v4l-utils \
    media-ctl \
    libcamera \
    libcamera-gst \
    gstreamer1.0 \
    gstreamer1.0-plugins-base \
    gstreamer1.0-plugins-good \
    gstreamer1.0-plugins-bad \
    v4l2-labs \
"

IMAGE_ROOTFS_EXTRA_SPACE = "524288"
