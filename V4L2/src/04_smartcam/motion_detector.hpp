/**
 * @file    motion_detector.hpp
 * @brief   Module 2 (Header): Thuật toán phát hiện chuyển động trừ nền Luma `320x240` (`< 0.3% CPU`).
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 *
 * @details
 * Phân tích trực tiếp trên mặt phẳng độ sáng trắng-đen `Y` (`Luma`) của luồng phụ `320x240`
 * mà không cần đụng vào 2 kênh màu `U, V`:
 *   - Lấy mẫu lưới bước nhảy `2x2` (`160 x 120 = 19.200` điểm ảnh mỗi khung).
 *   - So sánh độ lệch `|Y_hiện_tại - Y_khung_trước| >= pixel_delta` để lọc bỏ nhiễu hạt cảm biến.
 *   - Tích hợp cửa sổ khóa báo giả **`Warm-up 30 frames` (1 giây đầu)** để chờ thuật toán `IPA 3A`
 *     hội tụ xong độ sáng lúc mới cắm nguồn điện.
 */

#ifndef SMARTCAM_MOTION_DETECTOR_HPP
#define SMARTCAM_MOTION_DETECTOR_HPP

#include <cstdint>              /* uint8_t, uint32_t */
#include <vector>               /* std::vector<uint8_t> lưu lưới độ sáng của khung liền trước */

namespace smartcam {

/**
 * @class  MotionDetector
 * @brief  Bộ phát hiện chuyển động siêu nhẹ dựa trên phương pháp trừ nền Luma liên tiếp.
 */
class MotionDetector {
public:
    /**
     * @brief Khởi tạo bộ dò chuyển động với ngưỡng lọc nhiễu điểm ảnh và số khung làm nóng 3A.
     *
     * @param[in] pixel_delta    Độ lệch sáng tối thiểu (`0..255`) để tính 1 điểm có chuyển động (mặc định: 18).
     * @param[in] warmup_frames  Số khung đầu tiên bỏ qua báo động để chờ `3A` ổn định sáng (mặc định: 30 frames = 1s).
     */
    explicit MotionDetector(uint8_t pixel_delta = 18U, uint32_t warmup_frames = 30U);

    /**
     * @brief  Cập nhật khung Luma `320x240` mới và tính phần trăm diện tích khung hình có chuyển động.
     *
     * @param[in]  y_plane    Con trỏ đầu mặt phẳng Luma `Y` của luồng phụ `320x240`.
     * @param[in]  width      Chiều ngang khung hình phụ (`320`).
     * @param[in]  height     Chiều cao khung hình phụ (`240`).
     * @param[in]  stride     Số byte thực tế trên mỗi hàng ngang do DMA căn lề (`>= width`).
     * @param[out] out_avg_y  Nhận giá trị độ sáng trung bình toàn khung (`0.0f .. 255.0f`).
     * @return     Tỷ lệ `%` diện tích khung có biến động (`0.0f .. 100.0f`). Luôn trả `0.0f` trong pha Warm-up!
     */
    float update(const uint8_t *y_plane, uint32_t width, uint32_t height,
                 uint32_t stride, float &out_avg_y);

    /** @brief Lấy tổng số khung hình đã đi qua bộ phân tích chuyển động. */
    uint32_t framesSeen() const { return frames_seen_; }

private:
    uint8_t              pixel_delta_;       /**< Ngưỡng độ lệch sáng chống nhiễu hạt cảm biến */
    uint32_t             warmup_frames_;     /**< Số khung đầu khóa báo động chờ AE/AWB hội tụ */
    uint32_t             frames_seen_ = 0;   /**< Bộ đếm số khung đã xử lý từ lúc khởi chạy */
    std::vector<uint8_t> prev_grid_;         /**< Bộ nhớ lưu lưới độ sáng `160x120` của khung liền trước */
};

} /* namespace smartcam */

#endif /* SMARTCAM_MOTION_DETECTOR_HPP */
