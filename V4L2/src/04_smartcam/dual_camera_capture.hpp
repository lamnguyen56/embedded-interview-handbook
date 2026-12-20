/**
 * @file    dual_camera_capture.hpp
 * @brief   Module 1 (Header): Thu hình phần cứng kép `libcamera` (`1280x720` + `320x240`) & Vòng lặp `3A`.
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 *
 * @details
 * Đóng gói toàn bộ phần giao tiếp phức tạp với `libcamera` + `bcm2835-isp` thành một lớp C++ gọn nhẹ:
 *   - Cấu hình phần cứng ISP xuất đồng thời **2 luồng ảnh từ cùng 1 khung cảm biến OV5647**:
 *       + Luồng 0 (`Hi-Res 1280x720 YUV420/I420`): Dùng để nén cứng H.264.
 *       + Luồng 1 (`Lo-Res 320x240 YUV420`)      : Dùng để quét phát hiện chuyển động siêu nhẹ.
 *   - Tích hợp sẵn hàng đợi đa luồng `RequestRingQueue` tách biệt luồng ngắt thời gian thực của
 *     `libcamera` khỏi vòng lặp xử lý chính trong `main()`.
 *   - Quản lý bảng ánh xạ `mmap(offset = 0)` an toàn tuyệt đối với quy tắc căn trang 4096-byte.
 */

#ifndef SMARTCAM_DUAL_CAMERA_CAPTURE_HPP
#define SMARTCAM_DUAL_CAMERA_CAPTURE_HPP

#include "smartcam_types.hpp"

#include <condition_variable>   /* Đồng bộ đánh thức luồng main() khi có khung hình mới */
#include <cstdint>              /* uint8_t, uint32_t, int32_t */
#include <memory>               /* std::unique_ptr, std::shared_ptr */
#include <mutex>                /* std::mutex khóa bảo vệ hàng đợi FIFO */
#include <queue>                /* std::queue<libcamera::Request *> */
#include <unordered_map>        /* Tra cứu nhanh vùng nhớ mmap từ con trỏ FrameBuffer* */
#include <vector>               /* Quản lý danh sách Request quay vòng */

#include <libcamera/camera.h>
#include <libcamera/camera_manager.h>
#include <libcamera/framebuffer.h>
#include <libcamera/framebuffer_allocator.h>
#include <libcamera/request.h>
#include <libcamera/stream.h>

namespace smartcam {

/**
 * @struct CapturedFramePair
 * @brief  Gói kết quả chứa trọn bộ con trỏ dữ liệu của 1 nhịp chụp kép (Hi-Res + Lo-Res + Thông số 3A).
 */
struct CapturedFramePair {
    libcamera::Request           *raw_request = nullptr; /**< Con trỏ Request gốc để trả lại cho ISP sau khi dùng */
    const libcamera::FrameBuffer *hi_fb       = nullptr; /**< FrameBuffer của luồng chính 1280x720 */
    DmaMappedBuffer               hi_map{};              /**< Vùng nhớ mmap(offset=0) của luồng chính 1280x720 */
    uint32_t                      hi_width    = 0;       /**< Chiều ngang luồng chính (1280) */
    uint32_t                      hi_height   = 0;       /**< Chiều cao luồng chính (720) */
    uint32_t                      hi_stride   = 0;       /**< Bước nhảy dòng (bytes/line) của luồng chính */

    const uint8_t                *lo_y_ptr    = nullptr; /**< Con trỏ trỏ thẳng vào mặt phẳng đen trắng Y (320x240) */
    uint32_t                      lo_width    = 0;       /**< Chiều ngang luồng phụ (320) */
    uint32_t                      lo_height   = 0;       /**< Chiều cao luồng phụ (240) */
    uint32_t                      lo_stride   = 0;       /**< Bước nhảy dòng (bytes/line) của luồng phụ */

    int32_t                       exposure_us = 0;       /**< Thời gian phơi sáng thực tế do 3A tính (µs) */
    float                         analogue_gain = 0.0f;  /**< Độ khuếch đại Analog Gain thực tế do 3A tính */
};

/**
 * @class  DualCameraCapture
 * @brief  Quản lý trọn vòng đời khởi tạo, thu nhận khung hình kép và thu hồi CMA của `libcamera`.
 */
class DualCameraCapture {
public:
    DualCameraCapture() = default;
    ~DualCameraCapture();

    /* Cấm sao chép vì lớp nắm giữ khóa độc quyền phần cứng Camera và vùng nhớ CMA */
    DualCameraCapture(const DualCameraCapture &)            = delete;
    DualCameraCapture &operator=(const DualCameraCapture &) = delete;

    /**
     * @brief  Mở Camera OV5647, cấu hình ISP Dual-Stream (`1280x720` + `320x240`), cấp phát CMA và bật `3A`.
     * @return `true` nếu phần cứng sẵn sàng phát hình ở 30 FPS, `false` nếu gặp lỗi.
     */
    bool start();

    /**
     * @brief  Chờ và lấy 1 cặp khung hình mới từ hàng đợi hoàn thành (có timeout để kiểm tra `Ctrl+C`).
     *
     * @param[out] out_pair    Cấu trúc nhận con trỏ ảnh `720p`, ảnh `320x240` và thông số `3A`.
     * @param[in]  timeout_ms  Thời gian ngủ tối đa mỗi lần đợi (mặc định: 250 ms).
     * @return     `true` nếu nhận được khung mới, `false` nếu hết thời gian chờ (timeout) hoặc đã dừng.
     */
    bool waitNextFrame(CapturedFramePair &out_pair, int timeout_ms = 250);

    /**
     * @brief  Trả chiếc khay `Request` (cùng cặp bộ đệm CMA) về lại cho phần cứng ISP chụp khung kế tiếp.
     * @param[in] pair  Cặp khung hình vừa xử lý xong trong vòng lặp `main()`.
     */
    void releaseFrame(CapturedFramePair &pair);

    /**
     * @brief  Dừng Camera êm ái, hủy `munmap` và giải phóng 100% bộ nhớ CMA đã cấp phát.
     */
    void stop();

private:
    /**
     * @brief  Callback nội bộ được luồng sự kiện của `libcamera` gọi tự động mỗi khi ISP làm xong 1 khung.
     * @param[in] req  Con trỏ `Request *` vừa hoàn tất.
     */
    void onRequestCompleted(libcamera::Request *req);

    /**
     * @brief  Ánh xạ `mmap` nguyên khối từ `offset = 0` cho một `FrameBuffer` đa mặt phẳng.
     * @param[in]  fb   Con trỏ `FrameBuffer` cần ánh xạ đọc (`PROT_READ`).
     * @param[out] out  Cấu trúc nhận địa chỉ `base_ptr` và tổng dung lượng `total_len`.
     * @return     `true` nếu `mmap` thành công, `false` nếu lỗi.
     */
    static bool mmapFrameBufferReadonly(const libcamera::FrameBuffer *fb, DmaMappedBuffer &out);

    std::unique_ptr<libcamera::CameraManager>              cm_;          /**< Trình quản lý thiết bị libcamera */
    std::shared_ptr<libcamera::Camera>                     camera_;      /**< Đối tượng đại diện cảm biến OV5647 */
    std::unique_ptr<libcamera::CameraConfiguration>        cam_cfg_;     /**< Cấu hình 2 luồng ISP đã thỏa thuận */
    std::unique_ptr<libcamera::FrameBufferAllocator>       allocator_;   /**< Bộ xin cấp phát vùng nhớ CMA */

    libcamera::Stream                                     *hi_stream_ = nullptr; /**< Con trỏ Luồng 0 (1280x720) */
    libcamera::Stream                                     *lo_stream_ = nullptr; /**< Con trỏ Luồng 1 (320x240) */

    std::unordered_map<const libcamera::FrameBuffer *, DmaMappedBuffer> mmap_table_; /**< Bảng tra con trỏ mmap */
    std::vector<std::unique_ptr<libcamera::Request>>       requests_;    /**< Hồ chứa 4 khay Request xoay vòng */

    std::mutex                                             mtx_;         /**< Khóa bảo vệ hàng đợi đa luồng */
    std::condition_variable                                cv_;          /**< Biến điều kiện báo có khung mới */
    std::queue<libcamera::Request *>                       done_queue_;  /**< Hàng đợi FIFO chứa Request hoàn tất */
    bool                                                   running_ = false; /**< Cờ trạng thái đang thu hình */
};

} /* namespace smartcam */

#endif /* SMARTCAM_DUAL_CAMERA_CAPTURE_HPP */
