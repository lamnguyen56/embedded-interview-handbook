# ==============================================================================
# @file  libcamera_%.bbappend
# @brief Bật biên dịch GStreamer plugin `libcamerasrc` (libgstlibcamera.so).
# @note  Mặc định recipe libcamera trong meta-multimedia (scarthgap) đặt
#        PACKAGECONFIG ??= "" (-Dgstreamer=disabled) và ALLOW_EMPTY:${PN}-gst="1"
#        khiến gói libcamera-gst bị rỗng nếu không bật cờ `gst` tại đây!
# ==============================================================================

PACKAGECONFIG:append = " gst"
