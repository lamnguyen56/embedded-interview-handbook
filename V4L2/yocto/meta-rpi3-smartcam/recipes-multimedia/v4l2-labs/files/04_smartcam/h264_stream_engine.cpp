/**
 * @file    h264_stream_engine.cpp
 * @brief   Module 3 (Source): Triển khai đường ống GStreamer nén cứng `/dev/video11` & phát RTP/UDP.
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 */

#include "h264_stream_engine.hpp"

#include <cstring>              /* std::memcpy chép tốc độ cao các mặt phẳng Y, U, V */
#include <iostream>             /* std::cerr in log lỗi GStreamer */
#include <string>               /* std::string ghép chuỗi mô tả pipeline */

#include <gst/app/gstappsink.h>
#include <gst/app/gstappsrc.h>

namespace smartcam {

H264StreamEngine::~H264StreamEngine()
{
    stop();
}

bool H264StreamEngine::start(const SmartCamConfig &cfg)
{
    if (pipeline_)
        return true;

    /*
     * Xây dựng đường ống nén cứng 1 lần duy nhất trên /dev/video11:
     *  - Khai báo tường minh `colorimetry=bt709,interlace-mode=progressive` ở appsrc để tương thích
     *    tuyệt đối với driver bcm2835-codec (v4l2h264enc) trên Kernel 6.6!
     *  - `repeat_sequence_header=1` + `h264_i_frame_period=30`: Cứ mỗi 1 giây (30 frames) đính kèm
     *    1 khung gốc IDR Keyframe + SPS/PPS để VLC/FFplay mở lên bất kỳ lúc nào cũng bắt hình ngay!
     *  - Nhánh 1 (`leaky=downstream` -> `rtph264pay mtu=1400` -> `udpsink`): Phát Wi-Fi 24/7 không nghẽn.
     *  - Nhánh 2 (`appsink`): Trả gói H.264 đã nén về C++ cho vòng đệm Pre-Roll 2 giây.
     */
    const std::string gst_desc =
        "appsrc name=raw_in is-live=true format=time do-timestamp=false max-bytes=8388608 "
        "caps=\"video/x-raw,format=(string)I420,width=(int)1280,height=(int)720,"
        "framerate=(fraction)30/1,colorimetry=(string)bt709,interlace-mode=(string)progressive\" ! "
        "v4l2h264enc extra-controls=\"controls,repeat_sequence_header=1,video_bitrate=" +
        std::to_string(cfg.bitrate_bps) + ",h264_i_frame_period=30\" ! "
        "\"video/x-h264,level=(string)4\" ! h264parse config-interval=-1 ! tee name=t "
        "t. ! queue max-size-buffers=2 leaky=downstream ! "
        "rtph264pay config-interval=1 pt=96 mtu=1400 ! "
        "udpsink host=" + cfg.host_ip + " port=" + std::to_string(cfg.udp_port) + " sync=false "
        "t. ! queue max-size-buffers=60 ! "
        "appsink name=h264_out emit-signals=false sync=false max-buffers=60 drop=true";

    GError *gerr = nullptr;
    pipeline_ = gst_parse_launch(gst_desc.c_str(), &gerr);
    if (!pipeline_ || gerr) {
        std::cerr << "[ERROR] H264StreamEngine: Pipeline creation failed: "
                  << (gerr ? gerr->message : "unknown") << "\n";
        if (gerr)
            g_error_free(gerr);
        if (pipeline_) {
            gst_object_unref(pipeline_);
            pipeline_ = nullptr;
        }
        return false;
    }

    raw_in_   = gst_bin_get_by_name(GST_BIN(pipeline_), "raw_in");
    h264_out_ = gst_bin_get_by_name(GST_BIN(pipeline_), "h264_out");
    gst_element_set_state(pipeline_, GST_STATE_PLAYING);
    return true;
}

GstBuffer *H264StreamEngine::packI420ToGstBuffer(const CapturedFramePair &frame, GstClockTime pts_ns)
{
    if (!frame.hi_fb || !frame.hi_map.base_ptr)
        return nullptr;

    const uint32_t width    = frame.hi_width;
    const uint32_t height   = frame.hi_height;
    const uint32_t y_stride = frame.hi_stride;

    const size_t y_size  = static_cast<size_t>(width) * height;
    const size_t uv_w    = width / 2U;
    const size_t uv_h    = height / 2U;
    const size_t uv_size = uv_w * uv_h;
    const size_t total   = y_size + 2U * uv_size; /* Chuẩn I420: 1.5 byte/pixel (1.382.400 B cho 720p) */

    GstBuffer *gbuf = gst_buffer_new_allocate(nullptr, total, nullptr);
    if (!gbuf)
        return nullptr;

    GstMapInfo map{};
    if (!gst_buffer_map(gbuf, &map, GST_MAP_WRITE)) {
        gst_buffer_unref(gbuf);
        return nullptr;
    }

    /* Tính địa chỉ 3 mặt phẳng Y, U, V bằng phép cộng độ dời vào con trỏ gốc base_ptr (offset = 0) */
    const auto &planes      = frame.hi_fb->planes();
    const uint32_t uv_stride = y_stride / 2U;
    const uint8_t *src_y    = frame.hi_map.base_ptr + planes[0].offset;
    const uint8_t *src_u    = frame.hi_map.base_ptr +
                              ((planes.size() > 1U) ? planes[1].offset : (y_stride * height));
    const uint8_t *src_v    = frame.hi_map.base_ptr +
                              ((planes.size() > 2U) ? planes[2].offset
                                                    : (y_stride * height + uv_stride * uv_h));

    uint8_t *dst = map.data;

    /* Đường cao tốc: Nếu stride trùng khít chiều rộng (1280 chia hết cho 64!), chép liền 3 khối (~0.3 ms) */
    if (y_stride == width) {
        std::memcpy(dst, src_y, y_size);
        std::memcpy(dst + y_size, src_u, uv_size);
        std::memcpy(dst + y_size + uv_size, src_v, uv_size);
    } else {
        /* Đường an toàn: Nếu phần cứng DMA có chèn byte đệm cuối dòng, chép từng dòng bỏ phần đệm */
        for (uint32_t r = 0; r < height; r++)
            std::memcpy(dst + r * width, src_y + r * y_stride, width);

        uint8_t *dst_u = dst + y_size;
        uint8_t *dst_v = dst + y_size + uv_size;
        for (uint32_t r = 0; r < uv_h; r++) {
            std::memcpy(dst_u + r * uv_w, src_u + r * uv_stride, uv_w);
            std::memcpy(dst_v + r * uv_w, src_v + r * uv_stride, uv_w);
        }
    }

    gst_buffer_unmap(gbuf, &map);
    GST_BUFFER_PTS(gbuf)      = pts_ns;
    GST_BUFFER_DTS(gbuf)      = pts_ns;
    GST_BUFFER_DURATION(gbuf) = GST_SECOND / 30U;
    return gbuf;
}

bool H264StreamEngine::pushRawFrame(const CapturedFramePair &frame, uint32_t frame_idx)
{
    if (!pipeline_ || !raw_in_)
        return false;

    const GstClockTime pts = static_cast<GstClockTime>(frame_idx) * (GST_SECOND / 30U);
    GstBuffer *gbuf = packI420ToGstBuffer(frame, pts);
    if (!gbuf)
        return false;

    /* gst_app_src_push_buffer nhận luôn quyền sở hữu (ownership) của gbuf */
    return (gst_app_src_push_buffer(GST_APP_SRC(raw_in_), gbuf) == GST_FLOW_OK);
}

void H264StreamEngine::pullEncodedPackets(std::vector<EncodedH264Packet> &out_packets)
{
    out_packets.clear();
    if (!pipeline_ || !h264_out_)
        return;

    /* Hút không chặn (timeout = 0) toàn bộ các gói H.264 vừa được /dev/video11 nén xong */
    while (GstSample *samp = gst_app_sink_try_pull_sample(GST_APP_SINK(h264_out_), 0)) {
        GstBuffer *hb = gst_sample_get_buffer(samp);
        GstMapInfo hmap{};
        if (hb && gst_buffer_map(hb, &hmap, GST_MAP_READ)) {
            EncodedH264Packet pkt;
            pkt.data.assign(hmap.data, hmap.data + hmap.size);
            pkt.duration_ns = GST_BUFFER_DURATION_IS_VALID(hb)
                              ? GST_BUFFER_DURATION(hb)
                              : (GST_SECOND / 30U);
            /* Trong GStreamer: Nếu KHÔNG gắn cờ DELTA_UNIT (P/B-frame) thì đó chính là IDR Keyframe! */
            pkt.is_keyframe = !GST_BUFFER_FLAG_IS_SET(hb, GST_BUFFER_FLAG_DELTA_UNIT);
            gst_buffer_unmap(hb, &hmap);

            out_packets.push_back(std::move(pkt));
        }
        gst_sample_unref(samp);
    }
}

void H264StreamEngine::stop()
{
    if (!pipeline_)
        return;

    if (raw_in_) {
        (void)gst_app_src_end_of_stream(GST_APP_SRC(raw_in_));
        gst_object_unref(raw_in_);
        raw_in_ = nullptr;
    }
    if (h264_out_) {
        gst_object_unref(h264_out_);
        h264_out_ = nullptr;
    }

    gst_element_set_state(pipeline_, GST_STATE_NULL);
    gst_object_unref(pipeline_);
    pipeline_ = nullptr;
}

} /* namespace smartcam */
