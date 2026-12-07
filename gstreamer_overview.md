# TỔNG QUAN GSTREAMER TRONG EMBEDDED LINUX (BẢN TÓM GỌN THỰC CHIẾN)

---

## 1. Tóm Gọn Bản Chất GStreamer Trong 1 Phút

Nếu tự viết C từ đầu để thu hình Camera (`/dev/video0`) → đổi hệ màu → nén H.264 bằng phần cứng → phát lên màn hình hoặc bắn qua mạng, bạn phải viết hàng nghìn dòng `ioctl`, quản lý DMA, chia Thread và canh đồng hồ. **GStreamer đóng gói sẵn mọi thứ thành các khúc ống rời để bạn ghép lại:**

```text
[Source: Đầu lấy] ──(Pad ! Pad)──► [Filter/Codec: Khúc xử lý] ──(Pad ! Pad)──► [Sink: Đầu xuất]
     v4l2src                              v4l2h264enc                            waylandsink
(Camera /dev/video0)                 (Chip nén H.264 cứng)                  (Màn hình của Board)
```

Chỉ cần nhớ **6 từ khóa duy nhất**:

- **`Pipeline` (Đường ống tổng):** Chiếc khung chứa toàn bộ các khúc ống, cấp đồng hồ chung (`Clock`) để hình khớp với tiếng.
- **`Element` (Khúc ống):** Mỗi cục làm đúng 1 việc, chia làm 3 loại:
  - **Source (Đầu vào):** Đọc từ Camera (`v4l2src`), Mic (`alsasrc`), File (`filesrc`), Mạng (`udpsrc`).
  - **Filter / Codec (Ở giữa):** Đổi màu (`videoconvert`), nén/giải nén (`v4l2h264enc`, `avdec_h264`), ngã ba chia nhánh (`tee`), bộ đệm tách luồng (`queue`).
  - **Sink (Đầu ra):** Lên màn hình (`waylandsink`, `autovideosink`), ra loa (`alsasink`), lưu file (`filesink`), phát mạng (`udpsink`).
- **`Pad` (Khớp nối):** Cổng ra (`src`) của cục trước cắm vào cổng vào (`sink`) của cục sau.
- **`Caps` (Cỡ ống / Định dạng):** Trước khi chạy, hai đầu nối tự hỏi nhau xem có chung cỡ không (ví dụ: `NV12`, `1280x720`, `30fps`). Nếu Camera chỉ xuất `YUY2` mà Bộ nén chỉ nhận `NV12` (không có cục chuyển đổi ở giữa) → ống không khớp, báo lỗi **`not-negotiated`**.
- **`Buffer` & `Bus`:** `Buffer` là từng khung hình chảy xuôi trong ống; còn `Bus` là đường dây báo động riêng để báo về hàm `main()` khi hết phim (`EOS`) hoặc đứt cáp Camera (`ERROR`).
- **4 nấc công tắc (`State`):** `NULL` (Tắt) → `READY` (Mở `/dev/video0`) → `PAUSED` (*Preroll*: bơm sẵn khung hình đầu tiên nằm chờ sát màn hình) → `PLAYING` (Hình chạy thực sự).

---

## 2. Ví Dụ Cụ Thể Trong Hệ Thống Camera Embedded Linux

**Bài toán thực tế:** Board nhúng thu hình từ Camera `/dev/video0` (`NV12, 1280x720 @ 30fps`), dùng ngã ba `tee` chia làm 2 nhánh chạy song song: **Nhánh 1** hiện trực tiếp lên màn hình của Board, **Nhánh 2** đưa qua chip nén H.264 cứng lưu thành file `record.mp4`.

### Luồng Hoạt Động (Zero-Copy Qua `dmabuf`)

```text
[Camera Sensor] ──(DMA)──► [V4L2 Kernel Driver: /dev/video0]
                                      │
                     (Chỉ truyền dmabuf_fd: 0% CPU copy ảnh)
                                      ▼
[Thread 1: Thu hình]   v4l2src ──► capsfilter (NV12, 720p@30) ──► tee (Chia ngã ba)
                                                                   ├──► Nhánh 1
                                                                   └──► Nhánh 2
  • Nhánh 1 [Thread 2 - tách bởi queue]: queue (leaky) ──► waylandsink (Lên màn hình)
  • Nhánh 2 [Thread 3 - tách bởi queue]: queue ──► v4l2h264enc ──► h264parse
                                               ──► mp4mux ──► filesink (record.mp4)
```

- **Tại sao bắt buộc có `queue` sau mỗi nhánh `tee`?** Mỗi `queue` tự đẻ ra **1 Thread riêng**. Nếu thiếu `queue`, cả 2 nhánh chạy chung 1 Thread và tự chờ nhau ở bước `PAUSED` gây **treo đen màn hình (Deadlock)**.
- **Tại sao nhánh hiển thị thêm `leaky=downstream`?** Nếu màn hình vẽ chậm, `queue` tự vứt khung hình cũ để luôn giữ khung hình mới nhất (Camera lùi ô tô không bao giờ bị trễ hình).

### Làm Thế Nào & Chạy Ra Làm Sao?

1. **Bước 1 — Thử nhanh ngay trên Terminal bằng 1 lệnh (`-e` để chốt file MP4 khi nhấn `Ctrl+C`):**
   ```bash
   gst-launch-1.0 -e v4l2src device=/dev/video0 io-mode=dmabuf ! \
     video/x-raw,format=NV12,width=1280,height=720,framerate=30/1 ! tee name=t \
     t. ! queue max-size-buffers=2 leaky=downstream ! waylandsink sync=false \
     t. ! queue ! v4l2h264enc ! h264parse ! mp4mux ! filesink location=record.mp4
   ```

2. **Bước 2 — Đưa vào Code C/C++ trong dự án (Ý chính cốt lõi):**
   ```c
   gst_init(&argc, &argv);

   // 1. Dựng nguyên đường ống Camera 2 nhánh đã test ở trên
   GstElement *pipeline = gst_parse_launch(
       "v4l2src device=/dev/video0 io-mode=dmabuf ! "
       "video/x-raw,format=NV12,width=1280,height=720,framerate=30/1 ! tee name=t "
       "t. ! queue max-size-buffers=2 leaky=downstream ! waylandsink sync=false "
       "t. ! queue ! v4l2h264enc ! h264parse ! mp4mux ! filesink location=record.mp4", &err);

   // 2. Bật công tắc cho dữ liệu chảy (NULL -> READY -> PAUSED -> PLAYING)
   gst_element_set_state(pipeline, GST_STATE_PLAYING);

   // 3. Chờ thông báo từ các luồng ngầm gửi về GstBus (tuột cáp ERROR hoặc kết thúc EOS)
   // (Khi dừng quay: gửi gst_event_new_eos() trước để mp4mux đóng xong header file .mp4)
   GstBus *bus = gst_element_get_bus(pipeline);
   GstMessage *msg = gst_bus_timed_pop_filtered(bus, GST_CLOCK_TIME_NONE,
                                                GST_MESSAGE_ERROR | GST_MESSAGE_EOS);

   // 4. Tắt công tắc về NULL để đóng /dev/video0 và giải phóng sạch RAM/DMA
   gst_element_set_state(pipeline, GST_STATE_NULL);
   gst_object_unref(pipeline);
   ```

3. **Kết quả khi chạy trên Board:**
   - Hình Camera `720p@30fps` hiện tức thì lên màn hình (`< 40ms`), đồng thời file `record.mp4` được lưu ngầm hoàn chỉnh.
   - Kiểm tra `top` thấy **CPU chỉ tốn ~5%** vì dữ liệu ảnh đi thẳng qua phần cứng (`dmabuf` + `v4l2h264enc`). Nếu có lỗi lệch chuẩn màu hoặc mất thiết bị, chỉ cần chạy kèm `GST_DEBUG=3 ./app` để xem chính xác khúc ống nào báo lỗi.

---

## 3. Nếu KHÔNG Dùng GStreamer Thì Như Thế Nào?

Nếu bỏ GStreamer, ứng dụng C/C++ của bạn phải **tự gọi thẳng xuống Kernel và tự khâu nối từng thư viện rời rạc bằng tay** (~1.500 – 3.000 dòng code cho cùng bài toán trên):

```text
[Thread 1: Tự gọi ioctl V4L2 /dev/video0] (REQBUFS -> EXPBUF -> poll -> DQBUF)
    │  (Tự code Ring Buffer, khóa Mutex và đếm ref_count = 2 cho từng dmabuf_fd)
    ├──► [Thread 2: Hiển thị] Tự gọi libdrm / KMS vẽ lên màn hình & canh xung VSync
    └──► [Thread 3: Ghi hình] Tự gọi V4L2 M2M / VPU SDK lấy gói H.264 thô
    │                         ──► Tự tính PTS/DTS gọi FFmpeg (libavformat) ghi .mp4
    ▼
[Chờ CẢ 2 nhánh dùng xong (ref_count == 0) mới gọi ioctl QBUF trả lại cho Camera]
```

### Đánh Đổi Thực Tế Giữa Hai Cách Làm

| Tiêu chí | Có dùng GStreamer | Không dùng GStreamer (Tự viết C/C++ thuần) |
| :--- | :--- | :--- |
| **Độ phức tạp code** | **Rất gọn (~30 – 80 dòng)**, GStreamer lo sẵn chia luồng, đàm phán định dạng và đồng bộ đồng hồ. | **Rất lớn (~1.500 – 3.000+ dòng)**. Quản lý sai thời điểm trả `QBUF` gây xé hình hoặc treo cứng Camera sau 4 frame. |
| **Đổi sang chip SoC khác** | **Cực nhanh:** Chỉ đổi tên cục nén cứng trong chuỗi pipeline. | **Rất cực:** Dính chặt vào VPU SDK riêng của từng hãng chip, phải viết lại phần lớn code. |
| **Tài nguyên & Tốc độ Boot** | Tốn thêm **~15 – 30 MB RAM** thư viện và mất **~200 – 400 ms** khởi tạo Pipeline. | **Siêu nhẹ (< 2 MB RAM)**, lên hình cực nhanh trong **< 30 – 50 ms** ngay khi Kernel vừa chạy. |

- **Khi nào chọn DÙNG GStreamer (90% dự án):** Infotainment, Camera đa luồng, Streaming mạng (RTSP/WebRTC), kết hợp AI/ADAS — cần phát triển nhanh, ổn định, dễ bảo trì và dễ đổi SoC.
- **Khi nào chọn KHÔNG dùng GStreamer:** **Camera lùi ô tô (Early Rear-View Camera)** bắt buộc lên hình `< 1,5 giây` ngay khi vừa nổ máy (đi tắt thẳng `V4L2 → DRM/KMS` không chờ nạp thư viện lớn), hoặc thiết bị giá rẻ có RAM quá nhỏ (`< 64 MB`).
