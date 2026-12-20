cmake_minimum_required(VERSION 3.16)
project(rpi3_smartcam LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Werror -O2)

# [Stage 2] V4L2 & Media Controller Kernel UAPI Inspector
add_executable(v4l2_inspector src/01_v4l2_inspector.c)

# [Stage 4] Direct V4L2 & Subdev Raw Bayer Capture + PPM Demosaic Engine
add_executable(v4l2_raw_unicam src/02_v4l2_raw_unicam.c)

find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(LIBCAMERA QUIET libcamera)
    pkg_check_modules(GST QUIET gstreamer-1.0 gstreamer-app-1.0)
endif()

# [Stage 5] libcamera C++17 Dual-Stream ISP & Real-Time IPA 3A Controller
if(LIBCAMERA_FOUND)
    add_executable(libcamera_dual_3a src/03_libcamera_dual_3a.cpp)
    target_include_directories(libcamera_dual_3a PRIVATE ${LIBCAMERA_INCLUDE_DIRS})
    target_link_libraries(libcamera_dual_3a PRIVATE ${LIBCAMERA_LIBRARIES})
    install(TARGETS libcamera_dual_3a RUNTIME DESTINATION bin)
endif()

# [Stage 7] Complete SmartCam Commercial Application (Modular Header/Source Layout)
if(LIBCAMERA_FOUND AND GST_FOUND)
    add_executable(smartcam_app
        src/04_smartcam/main.cpp
        src/04_smartcam/dual_camera_capture.cpp
        src/04_smartcam/motion_detector.cpp
        src/04_smartcam/h264_stream_engine.cpp
        src/04_smartcam/event_mp4_recorder.cpp
    )
    target_include_directories(smartcam_app PRIVATE
        src/04_smartcam
        ${LIBCAMERA_INCLUDE_DIRS}
        ${GST_INCLUDE_DIRS}
    )
    target_link_libraries(smartcam_app PRIVATE ${LIBCAMERA_LIBRARIES} ${GST_LIBRARIES})
    install(TARGETS smartcam_app RUNTIME DESTINATION bin)
endif()

install(TARGETS v4l2_inspector v4l2_raw_unicam RUNTIME DESTINATION bin)
