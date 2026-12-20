/**
 * @file    h264_stream_engine.hpp
 * @brief   Module 3 (Header): Nén cứng H.264 1 lần (`/dev/video11`) → Phát Wi-Fi RTP/UDP & Trả gói NAL về C++.
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 *
 * @details
 * Trái tim truyền thông đa phương tiện của `RPi3-SmartCam`:
 *   - Nhận khung thô `1280x720 I420` từ `DualCameraCapture`, đóng gói vào `GstBuffer` (xử lý chuẩn xác
 *     cả trường hợp DMA có đệm lề `stride > width`) rồi đẩy vào `appsrc`.
 *   - Chạy qua khối phần cứng VideoCore IV `/dev/video11` (`v4l2h264enc`) **đúng 1 lần duy nhất**!
 *   - Dùng ngã ba `tee` chia luồng H.264 đã nén thành 2 nhánh độc lập:
 *       1. **Nhánh Live Wi-Fi 24/7 (`queue leaky=downstream -> rtph264pay -> udpsink`)**:
 *          Phát trực tiếp về Laptop độ trễ `< 80 ms`, tự xả gói cũ nếu Wi-Fi nghẽn để không bao giờ treo!
 *       2. **Nhánh AppSink (`queue -> appsink`)**:
 *          Trả các gói H.264 siêu nhẹ (`~8 KB/khung`, kèm cờ đánh dấu `IDR Keyframe`) về lại cho C++
 *          để nuôi vòng đệm "Cỗ máy thời gian `Pre-Roll 2 giây`" và bộ ghi sự kiện `.mp4`!
 */

#ifndef SMARTCAM_H264_STREAM_ENGINE_HPP
#define SMARTCAM_H264_STREAM_ENGINE_HPP

#include "dual_camera_capture.hpp"
#include "smartcam_types.hpp"

#include <cstdint>              /* uint32_t */
#include <vector>               /* std::vector<EncodedH264Packet> */

#include <gst/gst.h>

namespace smartcam {

/**
 * @class  H264StreamEngine
 * @brief  Đường ống nén cứng H.264 một lần kết hợp phát RTP/UDP trực tiếp và trích xuất gói NAL cho C++.
 */
class H264StreamEngine {
public:
    H264StreamEngine() = default;
    ~H264StreamEngine();

    H264StreamEngine(const H264StreamEngine &)            = delete;
    H264StreamEngine &operator=(const H264StreamEngine &) = delete;

    /**
     * @brief  Khởi tạo và bật đường ống GStreamer `appsrc -> v4l2h264enc -> tee -> (udpsink + appsink)`.
     * @param[in] cfg  Cấu hình chứa địa chỉ IP Laptop, cổng UDP và mức `bitrate_bps`.
     * @return    `true` nếu đường ống nén cứng chuyển sang `PLAYING` thành công, `false` nếu lỗi.
     */
    bool start(const SmartCamConfig &cfg);

    /**
     * @brief  Đóng gói khung `1280x720 I420` từ bộ đệm CMA sang `GstBuffer` và đẩy vào chip nén `/dev/video11`.
     *
     * @param[in] frame      Cặp khung hình vừa thu được từ `DualCameraCapture`.
     * @param[in] frame_idx  Số thứ tự khung tăng dần (dùng để tính nhãn thời gian `PTS` chuẩn 30 FPS).
     * @return    `true` nếu đẩy thành công vào `appsrc`, `false` nếu lỗi.
     */
    bool pushRawFrame(const CapturedFramePair &frame, uint32_t frame_idx);

    /**
     * @brief  Rút toàn bộ các gói H.264 vừa được `/dev/video11` nén xong đang chờ sẵn ở đầu ra `appsink`.
     *
     * @param[out] out_packets  Danh sách nhận các gói `EncodedH264Packet` mới nhất (không chặn luồng!).
     */
    void pullEncodedPackets(std::vector<EncodedH264Packet> &out_packets);

    /**
     * @brief  Bắn `EOS` kết thúc luồng đầu vào và giải phóng sạch tài nguyên GStreamer.
     */
    void stop();

private:
    /**
     * @brief  Chép an toàn 3 mặt phẳng `Y, U, V` (`I420`) từ vùng nhớ `mmap` vào một `GstBuffer` mới.
     */
    static GstBuffer *packI420ToGstBuffer(const CapturedFramePair &frame, GstClockTime pts_ns);

    GstElement *pipeline_ = nullptr; /**< Đường ống tổng GStreamer */
    GstElement *raw_in_   = nullptr; /**< Đầu nhận ảnh thô I420 (`appsrc`) */
    GstElement *h264_out_ = nullptr; /**< Đầu trả gói H.264 đã nén về C++ (`appsink`) */
};

} /* namespace smartcam */

#endif /* SMARTCAM_H264_STREAM_ENGINE_HPP */
