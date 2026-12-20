/**
 * @file    event_mp4_recorder.hpp
 * @brief   Module 4 (Header): Vòng đệm quay ngược thời gian `Pre-Roll 2 giây` & Bộ đóng gói `.mp4`.
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 *
 * @details
 * Giải quyết bài toán "Camera an ninh thương mại ghi lại được cả khoảnh khắc TRƯỚC khi người bước vào":
 *   - Luôn duy trì băng chuyền `preroll_ring_` (`std::deque<EncodedH264Packet>`) giữ đúng **60 gói H.264
 *     mới nhất (~2.0 giây lịch sử)** ngay trong RAM với chi phí chỉ `~500 KB` (0 lần ghi thẻ nhớ SD khi tĩnh!).
 *   - Ngay khi `MotionDetector` phát báo động:
 *       1. Dựng đường ống mux siêu nhẹ `appsrc -> h264parse -> mp4mux -> filesink` (**0% tái mã hóa!**).
 *       2. Quét tìm khung gốc **`IDR Keyframe`** sớm nhất trong băng chuyền `Pre-Roll` để video mở lên
 *          nét căng ngay từ giây `00:00.000` (không bao giờ bị rác hình xanh/xám đầu clip!).
 *       3. Đánh lại nhãn thời gian `PTS` liên tục từ `0` và ghi tiếp cho đến khi hết chuyển động.
 *       4. Khi đóng clip (hoặc khi nhận `SIGTERM` từ `systemd`), bắn sự kiện `EOS` chờ `mp4mux` chốt xong
 *          bảng mục lục `MOOV atom` xuống thẻ nhớ SD để file `.mp4` không bao giờ bị hỏng (`corrupted`).
 */

#ifndef SMARTCAM_EVENT_MP4_RECORDER_HPP
#define SMARTCAM_EVENT_MP4_RECORDER_HPP

#include "smartcam_types.hpp"

#include <cstdint>              /* uint32_t */
#include <deque>                /* std::deque<EncodedH264Packet> làm băng chuyền Pre-Roll FIFO */
#include <string>               /* std::string lưu đường dẫn file sự kiện đang mở */

#include <gst/gst.h>

namespace smartcam {

/**
 * @class  EventMp4Recorder
 * @brief  Quản lý đồng thời bộ nhớ đệm lịch sử `Pre-Roll` và tiến trình đóng gói sự kiện `.mp4`.
 */
class EventMp4Recorder {
public:
    /**
     * @brief Khởi tạo bộ ghi sự kiện với sức chứa vòng đệm `Pre-Roll` (mặc định 60 frames = 2.0 giây).
     * @param[in] max_preroll_frames  Số lượng gói H.264 tối đa giữ trong băng chuyền lịch sử.
     */
    explicit EventMp4Recorder(uint32_t max_preroll_frames = 60U);
    ~EventMp4Recorder();

    EventMp4Recorder(const EventMp4Recorder &)            = delete;
    EventMp4Recorder &operator=(const EventMp4Recorder &) = delete;

    /** @brief Kiểm tra hiện tại có đang mở file `.mp4` ghi sự kiện hay không. */
    bool isRecording() const { return pipeline_ != nullptr; }

    /** @brief Lấy đường dẫn đầy đủ của file `.mp4` đang ghi (hoặc vừa ghi gần nhất). */
    const std::string &currentPath() const { return filepath_; }

    /** @brief Lấy tổng số khung H.264 đã ghi vào clip sự kiện hiện tại (tính cả phần Pre-Roll). */
    uint32_t writtenFrames() const { return frames_written_; }

    /**
     * @brief  Nạp 1 gói H.264 mới từ `H264StreamEngine`: nếu đang quay thì ghi vào file, đồng thời cập nhật `Pre-Roll`.
     * @param[in] pkt  Gói H.264 đã nén vừa rút ra từ `/dev/video11`.
     */
    void ingestPacket(EncodedH264Packet pkt);

    /**
     * @brief  Mở file sự kiện `event_XXX_HHMMSS.mp4` mới và trút ngay toàn bộ lịch sử `Pre-Roll` từ `IDR` đầu tiên!
     *
     * @param[in] dir       Thư mục chứa clip sự kiện (ví dụ: `"/tmp/events"`).
     * @param[in] event_id  Số thứ tự sự kiện tăng dần trong phiên chạy.
     * @return    `true` nếu mở file và xả Pre-Roll thành công, `false` nếu lỗi.
     */
    bool startClip(const std::string &dir, uint32_t event_id);

    /**
     * @brief  Bắn `EOS` chờ `mp4mux` chốt xong bảng mục lục `MOOV atom` và đóng hoàn tất file `.mp4`.
     */
    void closeClip();

private:
    /**
     * @brief  Đẩy 1 gói H.264 vào `appsrc` của `mp4mux` kèm đánh lại nhãn thời gian `PTS` tịnh tiến từ `0`.
     */
    void writePacketToMux(const EncodedH264Packet &pkt);

    uint32_t                      max_preroll_;        /**< Sức chứa tối đa của vòng đệm lịch sử (60 frames) */
    std::deque<EncodedH264Packet> preroll_ring_;       /**< Băng chuyền FIFO giữ ~2 giây H.264 gần nhất */

    GstElement                   *pipeline_ = nullptr; /**< Pipeline đóng gói `appsrc -> h264parse -> mp4mux -> filesink` */
    GstElement                   *appsrc_   = nullptr; /**< Đầu bơm gói H.264 vào mp4mux */
    std::string                   filepath_;           /**< Đường dẫn file .mp4 đang mở */
    uint32_t                      frames_written_ = 0; /**< Tổng số khung đã ghi trong clip hiện tại */
    GstClockTime                  next_pts_ns_    = 0; /**< Nhãn thời gian PTS tịnh tiến từ 0 ns cho mỗi clip */
};

} /* namespace smartcam */

#endif /* SMARTCAM_EVENT_MP4_RECORDER_HPP */
