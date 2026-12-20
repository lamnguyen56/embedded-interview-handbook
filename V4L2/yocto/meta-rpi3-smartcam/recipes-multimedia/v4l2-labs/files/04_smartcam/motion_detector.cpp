/**
 * @file    motion_detector.cpp
 * @brief   Module 2 (Source): Cài đặt thuật toán trừ nền Luma `320x240` siêu nhẹ cho Cortex-A53.
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 */

#include "motion_detector.hpp"

#include <cmath>                /* std::abs tính trị tuyệt đối hiệu độ sáng */
#include <cstddef>              /* size_t */

namespace smartcam {

MotionDetector::MotionDetector(uint8_t pixel_delta, uint32_t warmup_frames)
    : pixel_delta_(pixel_delta),
      warmup_frames_(warmup_frames)
{
}

float MotionDetector::update(const uint8_t *y_plane, uint32_t width, uint32_t height,
                             uint32_t stride, float &out_avg_y)
{
    if (!y_plane || width < 2U || height < 2U) {
        out_avg_y = 0.0f;
        return 0.0f;
    }

    /* Lấy mẫu cách quãng 2x2: từ 320x240 rút gọn còn 160x120 = 19.200 điểm kiểm tra */
    const uint32_t sample_w = width / 2U;
    const uint32_t sample_h = height / 2U;
    const size_t total_pts  = static_cast<size_t>(sample_w) * static_cast<size_t>(sample_h);

    /* Khởi tạo bộ nhớ lưới nền ở khung hình đầu tiên */
    if (prev_grid_.size() != total_pts)
        prev_grid_.assign(total_pts, 0U);

    uint64_t luma_sum  = 0;
    size_t changed_cnt = 0;
    size_t idx         = 0;

    /* Quét qua từng hàng và cột lấy mẫu trên mặt phẳng độ sáng Y */
    for (uint32_t sy = 0; sy < sample_h; sy++) {
        /* Nhân với `stride` (chứ không phải `width`) để luôn nhảy đúng đầu dòng DMA */
        const uint8_t *row = y_plane + static_cast<size_t>(sy * 2U) * stride;

        for (uint32_t sx = 0; sx < sample_w; sx++) {
            const uint8_t cur = row[sx * 2U];
            luma_sum += cur;

            /* Tính độ chênh sáng tuyệt đối giữa khung hiện tại và khung trước đó 33.3 ms */
            const int diff = std::abs(static_cast<int>(cur) - static_cast<int>(prev_grid_[idx]));
            if (diff >= static_cast<int>(pixel_delta_))
                changed_cnt++;

            /* Cập nhật ngay giá trị mới làm nền tham chiếu cho khung kế tiếp */
            prev_grid_[idx++] = cur;
        }
    }

    /* Tính độ sáng trung bình toàn cảnh (0 = tối đen, 255 = trắng lóa) để in log chẩn đoán */
    out_avg_y = total_pts ? (static_cast<float>(luma_sum) / static_cast<float>(total_pts)) : 0.0f;
    frames_seen_++;

    /* Cửa sổ an toàn Warm-up: Trong 30 khung đầu (~1 giây), AE/AWB đang kéo sáng toàn khung -> Khóa báo động! */
    if (frames_seen_ <= warmup_frames_)
        return 0.0f;

    /* Trả về % diện tích khung hình có chuyển động thực sự */
    return total_pts ? (100.0f * static_cast<float>(changed_cnt) / static_cast<float>(total_pts)) : 0.0f;
}

} /* namespace smartcam */
