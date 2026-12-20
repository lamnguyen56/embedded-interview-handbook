/**
 * @file    dual_camera_capture.cpp
 * @brief   Module 1 (Source): Triển khai thu hình kép `libcamera` + `bcm2835-isp` và quản lý vùng nhớ CMA.
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 */

#include "dual_camera_capture.hpp"

#include <algorithm>            /* std::min tính kích thước hồ bộ đệm chung */
#include <array>                /* std::array cấu hình khóa tốc độ 30 FPS (33333 us) */
#include <chrono>               /* std::chrono::milliseconds cho wait_for() */
#include <iostream>             /* std::cerr in thông báo lỗi phần cứng */
#include <sys/mman.h>           /* mmap(), munmap(), PROT_READ, MAP_SHARED, MAP_FAILED */

#include <libcamera/control_ids.h>
#include <libcamera/controls.h>
#include <libcamera/formats.h>

namespace smartcam {

DualCameraCapture::~DualCameraCapture()
{
    /* Đảm bảo dù thoát khỏi hàm bằng bất kỳ đường nào cũng thu hồi sạch 100% CMA */
    stop();
}

bool DualCameraCapture::mmapFrameBufferReadonly(const libcamera::FrameBuffer *fb, DmaMappedBuffer &out)
{
    if (!fb || fb->planes().empty())
        return false;

    /* Tính điểm kết thúc xa nhất bao trùm toàn bộ các mặt phẳng Y, U, V chung 1 dmabuf_fd */
    size_t max_end = 0;
    for (const auto &pl : fb->planes()) {
        size_t end = static_cast<size_t>(pl.offset) + pl.length;
        if (end > max_end)
            max_end = end;
    }

    /* Ánh xạ 1 lần duy nhất từ offset = 0 để KHÔNG BAO GIỜ dính lỗi EINVAL lệch trang 4096-byte! */
    void *ptr = mmap(nullptr, max_end, PROT_READ, MAP_SHARED, fb->planes()[0].fd.get(), 0);
    if (ptr == MAP_FAILED)
        return false;

    out.base_ptr  = static_cast<uint8_t *>(ptr);
    out.total_len = max_end;
    return true;
}

void DualCameraCapture::onRequestCompleted(libcamera::Request *req)
{
    /* Bỏ qua các Request bị hủy chủ động trong lúc gọi camera_->stop() */
    if (req->status() == libcamera::Request::RequestCancelled)
        return;

    {
        /* Tuyệt đối không xử lý nặng trong luồng nội bộ của libcamera: chỉ bỏ vào hàng đợi! */
        std::lock_guard<std::mutex> lock(mtx_);
        if (!running_)
            return;
        done_queue_.push(req);
    }
    /* Đánh thức luồng main() đang nằm chờ ở hàm waitNextFrame() */
    cv_.notify_one();
}

bool DualCameraCapture::start()
{
    if (running_)
        return true;

    /* Bước 1: Khởi động CameraManager để quét đồ thị Media Controller (/dev/media0 & /dev/media1) */
    cm_ = std::make_unique<libcamera::CameraManager>();
    if (cm_->start() != 0 || cm_->cameras().empty()) {
        std::cerr << "[ERROR] DualCameraCapture: libcamera failed to find OV5647 sensor!\n";
        cm_.reset();
        return false;
    }

    /* Bước 2: Khóa quyền truy cập độc quyền vào cảm biến đầu tiên (OV5647 tại I2C 0x36) */
    camera_ = cm_->cameras()[0];
    if (camera_->acquire() != 0) {
        std::cerr << "[ERROR] DualCameraCapture: Cannot acquire exclusive camera lock!\n";
        camera_.reset();
        cm_->stop();
        cm_.reset();
        return false;
    }

    /* Bước 3: Xin cấu hình 2 luồng phần cứng đồng thời trên khối bcm2835-isp */
    cam_cfg_ = camera_->generateConfiguration({
        libcamera::StreamRole::VideoRecording, /* Cửa 0 (Hi-Res): Dành cho nén cứng H.264 */
        libcamera::StreamRole::Viewfinder      /* Cửa 1 (Lo-Res): Dành cho quét Motion 320x240 */
    });

    /* Cấu hình Luồng 0: 1280x720 định dạng YUV420 (I420) khớp 1-1 với bộ nén cứng /dev/video11 */
    libcamera::StreamConfiguration &hiCfg = cam_cfg_->at(0);
    hiCfg.size.width  = 1280U;
    hiCfg.size.height = 720U;
    hiCfg.pixelFormat = libcamera::formats::YUV420;
    hiCfg.bufferCount = 4U; /* 4 vùng đệm CMA xoay vòng chống rớt khung */

    /* Cấu hình Luồng 1: 320x240 định dạng YUV420 do chính phần cứng ISP tự co giãn (0% CPU!) */
    libcamera::StreamConfiguration &loCfg = cam_cfg_->at(1);
    loCfg.size.width  = 320U;
    loCfg.size.height = 240U;
    loCfg.pixelFormat = libcamera::formats::YUV420;
    loCfg.bufferCount = 4U;

    /* Áp cấu hình xuống toàn chuỗi driver ov5647 -> unicam -> bcm2835-isp */
    if (cam_cfg_->validate() == libcamera::CameraConfiguration::Invalid ||
        camera_->configure(cam_cfg_.get()) != 0) {
        std::cerr << "[ERROR] DualCameraCapture: Failed to configure Dual-Stream ISP!\n";
        stop();
        return false;
    }

    hi_stream_ = hiCfg.stream();
    lo_stream_ = loCfg.stream();

    /* Bước 4: Cấp phát các bộ đệm DMA liên tục từ quỹ CMA 256MB cho cả 2 luồng */
    allocator_ = std::make_unique<libcamera::FrameBufferAllocator>(camera_);
    if (allocator_->allocate(hi_stream_) < 0 || allocator_->allocate(lo_stream_) < 0) {
        std::cerr << "[ERROR] DualCameraCapture: CMA FrameBufferAllocator failed!\n";
        stop();
        return false;
    }

    const auto &hiBufs = allocator_->buffers(hi_stream_);
    const auto &loBufs = allocator_->buffers(lo_stream_);
    const size_t poolSize = std::min(hiBufs.size(), loBufs.size());

    /* Bước 5: Ánh xạ sẵn mmap(offset = 0) một lần duy nhất lúc khởi động */
    for (size_t i = 0; i < poolSize; i++) {
        DmaMappedBuffer mHi{}, mLo{};
        if (mmapFrameBufferReadonly(hiBufs[i].get(), mHi))
            mmap_table_[hiBufs[i].get()] = mHi;
        if (mmapFrameBufferReadonly(loBufs[i].get(), mLo))
            mmap_table_[loBufs[i].get()] = mLo;
    }

    /* Bước 6: Đóng sẵn 4 chiếc khay Request, mỗi khay gắn 1 đĩa ảnh 720p + 1 đĩa ảnh 320x240 */
    for (size_t i = 0; i < poolSize; i++) {
        auto req = camera_->createRequest(static_cast<uint64_t>(i));
        if (!req) {
            stop();
            return false;
        }
        req->addBuffer(hi_stream_, hiBufs[i].get());
        req->addBuffer(lo_stream_, loBufs[i].get());
        /* Bật thuật toán IPA 3A (Tự động phơi sáng AE + Tự động cân bằng trắng AWB) */
        req->controls().set(libcamera::controls::AeEnable, true);
        req->controls().set(libcamera::controls::AwbEnable, true);
        requests_.push_back(std::move(req));
    }

    /* Bước 7: Nối tín hiệu hoàn tất khung hình và khóa nhịp 30.0 FPS (33.333 micro-giây/khung) */
    running_ = true;
    camera_->requestCompleted.connect(this, &DualCameraCapture::onRequestCompleted);

    libcamera::ControlList startCtrls;
    std::array<std::int64_t, 2> fps30 = { 33333, 33333 };
    startCtrls.set(libcamera::controls::FrameDurationLimits,
                   libcamera::Span<const std::int64_t, 2>(fps30));

    if (camera_->start(&startCtrls) != 0) {
        std::cerr << "[ERROR] DualCameraCapture: camera->start() failed!\n";
        stop();
        return false;
    }

    /* Nạp toàn bộ 4 khay Request xuống hàng đợi phần cứng để bắt đầu bơm ảnh liên hoàn */
    for (auto &r : requests_)
        camera_->queueRequest(r.get());

    return true;
}

bool DualCameraCapture::waitNextFrame(CapturedFramePair &out_pair, int timeout_ms)
{
    libcamera::Request *req = nullptr;
    {
        std::unique_lock<std::mutex> lock(mtx_);
        if (!cv_.wait_for(lock, std::chrono::milliseconds(timeout_ms),
                          [this]() { return !done_queue_.empty() || !running_; }))
            return false;

        if (done_queue_.empty())
            return false;

        req = done_queue_.front();
        done_queue_.pop();
    }

    /* Đóng gói toàn bộ thông tin khung 720p, khung 320x240 và thông số 3A ra struct gọn đẹp */
    const auto &hiCfg = cam_cfg_->at(0);
    const auto &loCfg = cam_cfg_->at(1);

    out_pair.raw_request = req;
    out_pair.hi_fb       = req->findBuffer(hi_stream_);
    out_pair.hi_width    = hiCfg.size.width;
    out_pair.hi_height   = hiCfg.size.height;
    out_pair.hi_stride   = hiCfg.stride;

    auto itHi = mmap_table_.find(out_pair.hi_fb);
    out_pair.hi_map = (itHi != mmap_table_.end()) ? itHi->second : DmaMappedBuffer{};

    const libcamera::FrameBuffer *loFb = req->findBuffer(lo_stream_);
    out_pair.lo_width  = loCfg.size.width;
    out_pair.lo_height = loCfg.size.height;
    out_pair.lo_stride = loCfg.stride;
    out_pair.lo_y_ptr  = nullptr;

    auto itLo = mmap_table_.find(loFb);
    if (itLo != mmap_table_.end() && loFb && !loFb->planes().empty())
        out_pair.lo_y_ptr = itLo->second.base_ptr + loFb->planes()[0].offset;

    /* Trích xuất thông số phơi sáng và độ lợi Analog thực tế mà IPA 3A vừa áp lên OV5647 */
    const auto &meta       = req->metadata();
    out_pair.exposure_us   = meta.get(libcamera::controls::ExposureTime).value_or(0);
    out_pair.analogue_gain = meta.get(libcamera::controls::AnalogueGain).value_or(0.0f);

    return true;
}

void DualCameraCapture::releaseFrame(CapturedFramePair &pair)
{
    if (!running_ || !camera_ || !pair.raw_request)
        return;

    /* Tái sử dụng cặp DMA-BUF cũ (0 lần cấp phát mới!) và đẩy trả ngay về cho ISP */
    pair.raw_request->reuse(libcamera::Request::ReuseBuffers);
    pair.raw_request->controls().set(libcamera::controls::AeEnable, true);
    pair.raw_request->controls().set(libcamera::controls::AwbEnable, true);
    camera_->queueRequest(pair.raw_request);
    pair.raw_request = nullptr;
}

void DualCameraCapture::stop()
{
    {
        std::lock_guard<std::mutex> lock(mtx_);
        running_ = false;
        while (!done_queue_.empty())
            done_queue_.pop();
    }
    cv_.notify_all();

    if (camera_) {
        camera_->stop();
        camera_->requestCompleted.disconnect(this);
    }

    /* Gỡ toàn bộ ánh xạ địa chỉ ảo mmap trước khi trả vùng nhớ vật lý CMA cho Kernel */
    for (auto &kv : mmap_table_) {
        if (kv.second.base_ptr)
            munmap(kv.second.base_ptr, kv.second.total_len);
    }
    mmap_table_.clear();

    if (allocator_) {
        if (hi_stream_)
            allocator_->free(hi_stream_);
        if (lo_stream_)
            allocator_->free(lo_stream_);
        allocator_.reset();
    }

    requests_.clear();
    cam_cfg_.reset();
    hi_stream_ = nullptr;
    lo_stream_ = nullptr;

    if (camera_) {
        camera_->release();
        camera_.reset();
    }
    if (cm_) {
        cm_->stop();
        cm_.reset();
    }
}

} /* namespace smartcam */
