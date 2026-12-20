# Bật tăng tốc phần cứng OpenGL ES2, EGLFS trực tiếp qua DRM/KMS/GBM cho VideoCore IV
PACKAGECONFIG:append = " gles2 eglfs kms gbm fontconfig libinput sql-sqlite"
PACKAGECONFIG:remove = "gl xcb tests examples"
