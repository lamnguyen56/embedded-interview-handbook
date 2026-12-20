/**
 * @file    event_mp4_recorder.cpp
 * @brief   Module 4 (Source): Cài đặt cỗ máy thời gian `Pre-Roll 2s` và đóng gói an toàn `MOOV` cho `.mp4`.
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 */

#include "event_mp4_recorder.hpp"

#include <cstdio>               /* std::snprintf đặt tên file event_001_HHMMSS.mp4 */
#include <ctime>                /* std::time, std::localtime lấy giờ hệ thống */
#include <iostream>             /* std::cerr in log lỗi khi tạo pipeline mux */
#include <sys/stat.h>           /* mkdir() tự động tạo thư mục /tmp/events */
#include <utility>              /* std::move chuyển quyền sở hữu vector dữ liệu không cần copy */

#include <gst/app/gstappsrc.h>

namespace smartcam {

EventMp4Recorder::EventMp4Recorder(uint32_t max_preroll_frames)
    : max_preroll_(max_preroll_frames)
{
}

EventMp4Recorder::~EventMp4Recorder()
{
    closeClip();
}

void EventMp4Recorder::ingestPacket(EncodedH264Packet pkt)
{
    /* 1. Nếu đang trong trạng thái quay sự kiện -> Ghi ngay gói mới vào file .mp4 đang mở */
    if (isRecording())
        writePacketToMux(pkt);

    /* 2. Luôn cập nhật băng chuyền lịch sử Pre-Roll (gói mới vào đuôi, quá 60 gói thì gói cũ nhất rơi khỏi đầu) */
    preroll_ring_.push_back(std::move(pkt));
    while (preroll_ring_.size() > max_preroll_)
        preroll_ring_.pop_front();
}

bool EventMp4Recorder::startClip(const std::string &dir, uint32_t event_id)
{
    if (pipeline_)
        return true;

    /* Đảm bảo thư mục đích (ví dụ /tmp/events) đã tồn tại */
    (void)mkdir(dir.c_str(), 0755);

    /* Tạo tên file dễ tra cứu theo số thứ tự + GiờPhútGiây: event_001_201530.mp4 */
    const std::time_t now_t = std::time(nullptr);
    std::tm tm_val{};
    if (const std::tm *lt = std::localtime(&now_t))
        tm_val = *lt;

    char name_buf[160];
    std::snprintf(name_buf, sizeof(name_buf), "%s/event_%03u_%02d%02d%02d.mp4",
                  dir.c_str(), event_id, tm_val.tm_hour, tm_val.tm_min, tm_val.tm_sec);
    filepath_ = name_buf;

    /* Dựng đường ống đóng gói trực tiếp byte-stream H.264 vào vỏ MP4 (0% CPU nén lại!) */
    const std::string desc =
        "appsrc name=mux_src is-live=false format=time "
        "caps=\"video/x-h264,stream-format=(string)byte-stream,alignment=(string)au\" ! "
        "h264parse ! mp4mux ! filesink location=\"" + filepath_ + "\"";

    GError *err = nullptr;
    pipeline_ = gst_parse_launch(desc.c_str(), &err);
    if (!pipeline_ || err) {
        std::cerr << "[ERROR] EventMp4Recorder: Mux pipeline failed: "
                  << (err ? err->message : "unknown") << "\n";
        if (err)
            g_error_free(err);
        if (pipeline_) {
            gst_object_unref(pipeline_);
            pipeline_ = nullptr;
        }
        return false;
    }

    appsrc_ = gst_bin_get_by_name(GST_BIN(pipeline_), "mux_src");
    gst_element_set_state(pipeline_, GST_STATE_PLAYING);
    frames_written_ = 0;
    next_pts_ns_    = 0; /* Mọi file .mp4 mới đều bắt đầu đồng hồ thời gian sạch sẽ từ 00:00.000! */

    /*
     * QUY TẮC SỐNG CÒN CỦA VIDEO H.264:
     * Không được phép đổ bừa từ một khung P-Frame lơ lửng (vì thiếu ảnh gốc tham chiếu sẽ gây vỡ hình xanh/xám)!
     * Ta quét từ đầu băng chuyền Pre-Roll để tìm đúng khung khóa độc lập `IDR Keyframe` sớm nhất.
     */
    size_t start_idx = preroll_ring_.size();
    for (size_t i = 0; i < preroll_ring_.size(); i++) {
        if (preroll_ring_[i].is_keyframe) {
            start_idx = i;
            break;
        }
    }

    /* Xả toàn bộ lịch sử ~2 giây trước chuyển động (từ IDR Keyframe đó đến hiện tại) vào file .mp4! */
    for (size_t i = start_idx; i < preroll_ring_.size(); i++)
        writePacketToMux(preroll_ring_[i]);

    return true;
}

void EventMp4Recorder::writePacketToMux(const EncodedH264Packet &pkt)
{
    if (!pipeline_ || !appsrc_ || pkt.data.empty())
        return;

    GstBuffer *buf = gst_buffer_new_allocate(nullptr, pkt.data.size(), nullptr);
    if (!buf)
        return;

    gst_buffer_fill(buf, 0, pkt.data.data(), pkt.data.size());

    /* Gán nhãn thời gian PTS/DTS liên tục bắt đầu từ 0 ns để thanh tua VLC hiển thị đúng số giây */
    const GstClockTime dur   = pkt.duration_ns ? pkt.duration_ns : (GST_SECOND / 30U);
    GST_BUFFER_PTS(buf)      = next_pts_ns_;
    GST_BUFFER_DTS(buf)      = next_pts_ns_;
    GST_BUFFER_DURATION(buf) = dur;

    /* Đánh dấu rõ đâu là khung P-Frame phụ thuộc (DELTA_UNIT), đâu là khung gốc IDR cho bảng stss của MP4 */
    if (!pkt.is_keyframe)
        GST_BUFFER_FLAG_SET(buf, GST_BUFFER_FLAG_DELTA_UNIT);

    next_pts_ns_ += dur;
    frames_written_++;

    (void)gst_app_src_push_buffer(GST_APP_SRC(appsrc_), buf);
}

void EventMp4Recorder::closeClip()
{
    if (!pipeline_)
        return;

    if (appsrc_) {
        /* Bước quan trọng nhất: Bắn tín hiệu EOS để nhắc mp4mux ghi bảng mục lục MOOV xuống cuối file! */
        (void)gst_app_src_end_of_stream(GST_APP_SRC(appsrc_));
        GstBus *bus = gst_element_get_bus(pipeline_);
        if (bus) {
            /* Chờ tối đa 3 giây tới khi filesink xác nhận đã flush xong toàn bộ byte xuống thẻ nhớ SD */
            GstMessage *msg = gst_bus_timed_pop_filtered(
                bus, 3 * GST_SECOND,
                static_cast<GstMessageType>(GST_MESSAGE_EOS | GST_MESSAGE_ERROR));
            if (msg)
                gst_message_unref(msg);
            gst_object_unref(bus);
        }
        gst_object_unref(appsrc_);
        appsrc_ = nullptr;
    }

    gst_element_set_state(pipeline_, GST_STATE_NULL);
    gst_object_unref(pipeline_);
    pipeline_ = nullptr;
}

} /* namespace smartcam */
