FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append = " file://camera-v4l2.cfg"

# Auto-generate /etc/modules-load.d/i2c-dev.conf for systemd-modules-load.service
# (Required when CONFIG_I2C_CHARDEV=m because i2c-dev has no DT compatible/MODALIAS)
KERNEL_MODULE_AUTOLOAD:append = " i2c-dev"
