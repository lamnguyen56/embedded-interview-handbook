cmake_minimum_required(VERSION 3.16)
project(rpi3_smartcam LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Werror -O2)

# [Stage 2] V4L2 & Media Controller Kernel UAPI Inspector
add_executable(v4l2_inspector src/01_v4l2_inspector.c)

install(TARGETS v4l2_inspector RUNTIME DESTINATION bin)
