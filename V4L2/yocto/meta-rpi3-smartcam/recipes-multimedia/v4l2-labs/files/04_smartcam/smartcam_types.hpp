/**
 * @file    smartcam_types.hpp
 * @brief   Định nghĩa cấu trúc cấu hình, kiểu dữ liệu dùng chung và tiện ích đọc nhiệt độ SoC.
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 *
 * @details
 * File header trung tâm siêu nhẹ được dùng chung bởi các module trong `src/04_smartcam/`:
 *   - `SmartCamConfig`    : Chứa toàn bộ tham số dòng lệnh (`--host`, `--port`, `--thresh`...).
 *   - `DmaMappedBuffer`   : Lưu con trỏ `mmap(offset = 0)` của vùng nhớ DMA-BUF.
 *   - `EncodedH264Packet` : Lưu 1 khung H.264 đã nén (~8 KB) kèm cờ nhận diện `IDR Keyframe`.
 *   - `readSocTempCelsius()`: Đọc nhiệt độ thực tế của chip Broadcom BCM2837B0 từ `sysfs`.
 */

#ifndef SMARTCAM_TYPES_HPP
#define SMARTCAM_TYPES_HPP

#include <cstddef>              /* Kiểu kích thước bộ nhớ chuẩn size_t */
#include <cstdint>              /* Các kiểu số nguyên cố định bit: uint8_t, uint16_t, uint32_t */
#include <fstream>              /* std::ifstream đọc file nhiệt độ trong /sys/class/thermal */
#include <string>               /* std::string lưu địa chỉ IP và đường dẫn thư mục */
#include <vector>               /* std::vector<uint8_t> chứa dữ liệu gói nén H.264 NAL Unit */

#include <gst/gst.h>            /* Kiểu thời gian GstClockTime (đơn vị: nano-giây) */

namespace smartcam {

/**
 * @struct SmartCamConfig
 * @brief  Tập hợp toàn bộ thông số cấu hình vận hành của hệ thống `RPi3-SmartCam`.
 */
struct SmartCamConfig {
    std::string host_ip           = "127.0.0.1";   /**< Địa chỉ IP của Laptop nhận luồng Live RTP/UDP */
    uint16_t    udp_port          = 5000U;         /**< Cổng UDP đích phát luồng video H.264 */
    std::string event_dir         = "/tmp/events"; /**< Thư mục lưu các clip sự kiện .mp4 */
    uint32_t    bitrate_bps       = 2500000U;      /**< Bitrate nén cứng H.264 (mặc định: 2.5 Mbps) */
    float       motion_thresh_pct = 2.5f;          /**< Ngưỡng % diện tích khung biến đổi để báo động */
    uint8_t     pixel_delta       = 18U;           /**< Độ lệch sáng tối thiểu (0..255) trên mỗi pixel */
    uint32_t    post_motion_sec   = 8U;            /**< Số giây ghi tiếp sau khi hết chuyển động */
    uint32_t    preroll_frames    = 60U;           /**< Số khung lưu sẵn trong RAM (60 frames = 2.0 giây) */
    uint32_t    max_clip_sec      = 30U;           /**< Độ dài tối đa 1 file sự kiện trước khi cắt file mới */
    uint32_t    max_frames        = 0U;            /**< 0 = Chạy vĩnh viễn 24/7; >0 = Chạy thử nghiệm N khung */
};

/**
 * @struct DmaMappedBuffer
 * @brief  Quản lý vùng ánh xạ `mmap` nguyên khối từ `offset = 0` cho 1 `libcamera::FrameBuffer`.
 *
 * @note   Trong Linux Kernel, đối số `offset` của `mmap()` bắt buộc chia hết cho `PAGE_SIZE (4096)`.
 *         Với ảnh `1280x720 YUV420`, mặt phẳng `V` có `offset = 1.152.000` (lẻ trang 4KB -> lỗi `EINVAL`
 *         nếu `mmap` riêng). Vì vậy ta luôn `mmap` nguyên khối từ `offset = 0` vào `base_ptr`!
 */
struct DmaMappedBuffer {
    uint8_t *base_ptr  = nullptr; /**< Con trỏ cơ sở trỏ vào byte 0 của vùng nhớ DMA-BUF */
    size_t   total_len = 0;       /**< Tổng số byte đã ánh xạ (bao trùm cả 3 mặt phẳng Y, U, V) */
};

/**
 * @struct EncodedH264Packet
 * @brief  Đại diện cho 1 khung hình H.264 đã nén (~8 KB) dùng cho vòng đệm `Pre-Roll` và bộ ghi `.mp4`.
 */
struct EncodedH264Packet {
    std::vector<uint8_t> data;               /**< Mảng byte NAL Unit H.264 xuất ra từ /dev/video11 */
    GstClockTime         duration_ns = 0;    /**< Thời lượng hiển thị 1 khung (~33.333.333 ns @ 30fps) */
    bool                 is_keyframe = false;/**< `true` nếu là khung gốc độc lập IDR (I-Frame) */
};

/**
 * @brief  Đọc nhiệt độ thực tế của chip SoC BCM2837B0 trên Raspberry Pi 3B+ (đơn vị: độ C).
 * @return Giá trị nhiệt độ theo °C (ví dụ: `52.4f`), hoặc `0.0f` nếu không mở được sysfs.
 */
inline float readSocTempCelsius()
{
    /* Kernel Linux phơi bày nhiệt độ chip dạng mili-độ C (ví dụ: 52384 = 52.384°C) */
    std::ifstream tf("/sys/class/thermal/thermal_zone0/temp");
    int milli_c = 0;
    if (tf >> milli_c)
        return static_cast<float>(milli_c) / 1000.0f;
    return 0.0f;
}

} /* namespace smartcam */

#endif /* SMARTCAM_TYPES_HPP */
