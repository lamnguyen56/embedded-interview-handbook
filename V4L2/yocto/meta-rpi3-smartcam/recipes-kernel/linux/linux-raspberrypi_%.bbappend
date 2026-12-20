# ==============================================================================
# @file  linux-raspberrypi_%.bbappend
# @brief Bản vá mở rộng (append) cho mọi phiên bản recipe linux-raspberrypi (%).
# ==============================================================================

# Ưu tiên tìm file đính kèm trong thư mục con `files/` nằm cạnh file .bbappend này
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

# Ghép mảnh cấu hình Kconfig `camera-v4l2.cfg` đè vào file `.config` của Kernel
SRC_URI:append = " file://camera-v4l2.cfg"

# Yêu cầu Yocto tự sinh file `/etc/modules-load.d/i2c-dev.conf` để systemd tự nạp
# module `i2c-dev` lúc boot (bắt buộc khi CONFIG_I2C_CHARDEV=m vì không có MODALIAS)
KERNEL_MODULE_AUTOLOAD:append = " i2c-dev"
