# TỔNG QUAN GSTREAMER & QUY TRÌNH TỪ A–Z HỆ THỐNG CAMERA (V4L2 + GSTREAMER) TRÊN EMBEDDED LINUX

---

## 1. Tóm Gọn Bản Chất GStreamer Trong 1 Phút

Nếu tự viết phần mềm từ đầu để thu hình Camera (`/dev/video0`) → đổi hệ màu → nén H.264 bằng phần cứng → phát lên màn hình hoặc lưu trữ, kỹ sư phải tự lập trình hàng nghìn dòng giao tiếp Kernel, quản lý bộ nhớ DMA, chia luồng và canh đồng hồ. **GStreamer đóng gói sẵn mọi thứ thành các khúc ống rời để ghép nối lại:**

```text
[Source: Đầu lấy] ──(Pad ! Pad)──► [Filter/Codec: Khúc xử lý] ──(Pad ! Pad)──► [Sink: Đầu xuất]
     v4l2src                              v4l2h264enc                            waylandsink
(Camera /dev/video0)                 (Chip nén H.264 cứng)                  (Màn hình của Board)
```

Chỉ cần nắm **6 từ khóa cốt lõi**:

- **`Pipeline` (Đường ống tổng):** Chiếc khung chứa toàn bộ các khúc ống, cấp đồng hồ chung (`Clock`) để đồng bộ thời gian thực và quản lý kênh thông báo sự kiện (`Bus`).
- **`Element` (Khúc ống):** Mỗi khối đảm nhận đúng 1 nhiệm vụ chuyên biệt, chia làm 3 loại:
  - **Source (Đầu vào):** Lấy dữ liệu từ Camera (`v4l2src`), Micro (`alsasrc`), File (`filesrc`), Mạng (`udpsrc`).
  - **Filter / Codec (Ở giữa):** Đổi màu (`videoconvert`), nén/giải nén (`v4l2h264enc`, `avdec_h264`), ngã ba chia nhánh (`tee`), bộ đệm tách luồng (`queue`), đóng gói tệp (`mp4mux`).
  - **Sink (Đầu ra):** Vẽ lên màn hình (`waylandsink`), phát loa (`alsasink`), ghi file (`filesink`), phát qua mạng (`udpsink`).
- **`Pad` (Khớp nối):** Cổng ra (`src` pad) của khối đứng trước cắm vào cổng vào (`sink` pad) của khối đứng sau.
- **`Caps` (Cỡ ống / Định dạng):** Trước khi dữ liệu chảy, hai cổng nối tự đàm phán xem có chung định dạng không (ví dụ: hệ màu `NV12`, độ phân giải `1280x720`, tốc độ `30fps`, kiểu bộ nhớ `DMABuf`). Nếu Camera chỉ xuất `YUY2` mà Bộ nén chỉ nhận `NV12` (không có khối chuyển đổi ở giữa) → đường ống không khớp, dừng ngay với lỗi **`not-negotiated`**.
- **`Buffer` & `Bus`:** `Buffer` là từng khung hình chảy xuôi trong ống (mang nhãn thời gian hiển thị `PTS` và con trỏ vùng nhớ); còn `Bus` là đường dây báo động riêng gửi thông báo từ các luồng ngầm về chương trình chính khi kết thúc luồng (`EOS`) hoặc xảy ra lỗi phần cứng như tuột cáp Camera (`ERROR`).
- **4 nấc công tắc (`State`):** `NULL` (Tắt, đóng thiết bị) → `READY` (Mở thiết bị `/dev/video0`) → `PAUSED` (Kích hoạt các cổng Pad, mở luồng xử lý và chuẩn bị vùng đệm; với nguồn phát tệp sẽ *Preroll* nạp sẵn khung hình đầu tiên tới sát màn hình, còn với *Live Camera* sẽ báo `NO_PREROLL` để không tích trữ ảnh cũ) → `PLAYING` (Đồng hồ chạy, hình ảnh chảy liên tục).

---

## 2. Phân Tích Tường Tận Từ A–Z Hệ Thống Camera Dùng V4L2 Và GStreamer

**Bài toán chuẩn trong dự án thực tế:** Trên một board Embedded Linux (như NXP i.MX8, Renesas R-Car, TI AM62x hoặc Raspberry Pi), một cảm biến Camera độ phân giải `1280x720 @ 30fps` được kết nối vào SoC. Hệ thống cần vừa **hiển thị trực tiếp lên màn hình độ trễ cực thấp**, vừa đồng thời **nén H.264 bằng phần cứng để lưu video `.mp4`** mà không làm tốn tài nguyên CPU.

### 2.0. Giải Đáp 2 Câu Hỏi Bản Chất Trước Khi Đi Vào Chi Tiết Cấu Hình

#### Câu hỏi 1: Tại sao lại phải nén `H.264` rồi lưu thành `.mp4` để làm gì? Nếu chỉ xem Camera thì có cần không?

1. **Nếu chỉ cần mở Camera chiếu lên màn hình tại chỗ (như Camera lùi ô tô khi cài số R):**
   - **Hoàn toàn KHÔNG CẦN** nhánh nén `H.264` hay đóng gói `.mp4`! Lúc đó đường ống chỉ là 1 đường thẳng cực ngắn lấy ảnh thô vẽ thẳng lên màn hình: `v4l2src (lấy ảnh NV12 từ /dev/video0) ──► waylandsink (vẽ lên màn hình)`.
   - Ví dụ trong tài liệu này chia ngã ba (`tee`) ra **2 nhánh** là để bao quát bài toán **Camera hành trình (Dashcam) / Hộp đen**: Nhánh 1 cho người dùng **xem trực tiếp trên màn hình**, còn Nhánh 2 **lưu video vào thẻ nhớ** (hoặc gửi qua mạng Wi-Fi/4G).
2. **Tại sao khi lưu thẻ nhớ hoặc gửi qua mạng BẮT BUỘC phải nén `H.264` mà không lưu thẳng ảnh thô `NV12`?**
   - Một bức ảnh thô chưa nén (`NV12` cỡ `1280x720`) nặng **`1,38 MB`**.
   - Ở tốc độ `30 hình/giây` → **1 giây tốn `41,4 MB`** → **1 phút ngốn `2,5 GB`** → **1 tiếng ngốn `150 GB`!** Thẻ nhớ không ghi kịp tốc độ này và thẻ 32GB chỉ quay **12 phút là đầy sạch**.
   - Đưa qua **Chip nén cứng `H.264` (`v4l2h264enc`)**, chip chỉ giữ lại phần chuyển động khác biệt giữa các khung hình nên ép dung lượng **nhỏ đi gần 100 lần** (1 phút từ **`2,5 GB`** giảm xuống chỉ còn **`~25 MB`**).
3. **Đã nén ra `H.264` rồi, tại sao còn phải qua `mp4mux` đóng thành đuôi `.mp4`?**
   - Chuỗi dữ liệu `H.264` trần trụi chỉ là các khung ảnh nén nối đuôi nhau, **không có thông tin tổng thời lượng và không có mục lục vị trí**. Nếu lưu thẳng ra file thì trình xem phim không biết video dài bao nhiêu phút, **không kéo thanh tua nhanh (seek) được** và không ghép chung với tiếng thu từ Micro được.
   - Khối **`mp4mux`** đóng vai trò **làm bìa và mục lục cuốn sách**: đóng gói luồng `H.264` (cùng âm thanh nếu có) vào vỏ hộp chuẩn `.mp4`, đánh dấu từng giây nằm ở byte thứ mấy để mở trên mọi thiết bị đều tua xem mượt mà.

#### Câu hỏi 2: Tại sao giữa Camera và SoC lại có 2 đường dây ngược chiều nhau, và chúng nối vào `/dev/video0` + GStreamer như thế nào?

Bản thân con mắt Camera gắn ngoài bo mạch khi mới cấp điện chỉ là một **con chip "ngủ đông"** — nó không tự biết khi nào phải quay hay quay ở độ phân giải nào. Do đó trên mạch điện giữa **Chip SoC (bộ não chạy Linux)** và **Con mắt Camera** luôn phải kéo **2 đường dây đi ngược chiều nhau**:

- **Đường số 1 (Mũi tên từ SoC ──► sang Camera): Đường "Đánh thức & Ra lệnh" (`GPIO` + `Clock` + `I2C`)**
  - **`GPIO Reset`:** Công tắc nguồn để SoC bật điện đánh thức Camera dậy.
  - **`Clock MCLK`:** Xung nhịp tim (`24MHz`) do SoC cấp sang cho Camera hoạt động.
  - **`Dây I2C`:** Đường "bộ đàm" tốc độ rất chậm, chỉ dùng để Driver của SoC gửi vài byte lệnh bảo Camera: *"Hãy cài chế độ 1280x720, 30 hình/giây và BẮT ĐẦU QUAY!"* *(Dây I2C quá chậm nên không thể truyền hình ảnh qua dây này).*
- **Đường số 2 (Mũi tên đôi từ Camera ══► về SoC): Đường "Ống cao tốc đổ hình ảnh về" (`MIPI CSI-2`)**
  - Nhận lệnh xong, Camera chụp liên tục 30 tấm/giây và bắn luồng điểm ảnh thô ồ ạt về SoC qua cáp cao tốc **MIPI CSI-2** *(ghi chú: `SerDes` chỉ là cặp chip nối dài dây cáp đồng trục nếu Camera đặt ở đuôi xe cách đầu xe 5 mét; nếu gắn gần trên board thì nối thẳng MIPI CSI-2)*.

**Sơ đồ bức tranh tổng thể nối liền mạch từ Con mắt Camera → `/dev/video0` → GStreamer:**

```text
[NGOÀI BO MẠCH]                   [BÊN TRONG BỤNG CHIP SoC - TẦNG LINUX KERNEL]
+-------------+   1. Dây I2C      +--------------------------------------------------------+
|             |<------------------| Driver SoC ra lệnh: "Bật nguồn, quay 720p @ 30fps đi!" |
|  CON MẮT    |                   +--------------------------------------------------------+
|  CAMERA     |   2. Cáp MIPI     +--------------+    +---------------+    +---------------+
|             |==================>| Cổng thu     | -> | Khối ISP      | -> | Bộ ghi DMA    |
+-------------+  (Đổ ảnh thô về)  | (CSI-2 Rx)   |    | (Làm đẹp ảnh, |    | (Cất thẳng ảnh|
                                  | Đón tín hiệu |    |  đổi ra NV12) |    |  vào vùng RAM)|
                                  +--------------+    +---------------+    +-------+-------+
                                                                                   |
                                    Linux Kernel mở một "cửa giao nhận" đặt tên: /dev/video0
                                                                                   |
                                                      (Chỉ trao mã thẻ vùng nhớ: dmabuf_fd)
                                                                                   v
[TẦNG ỨNG DỤNG - GSTREAMER]         v4l2src (đứng ở cửa /dev/video0 nhận ảnh) ──► tee (chia 2)
                                       ├──► Nhánh 1: queue ──► waylandsink (Đưa thẳng ra Màn)
                                       └──► Nhánh 2: queue ──► v4l2h264enc ──► mp4mux (.mp4)
```

Sau khi nắm rõ bức tranh nối liền mạch trên, dưới đây là chi tiết **5 giai đoạn cấu hình và vận hành tuần tự từ A đến Z**:

---

### Giai Đoạn A: Cấu Hình Phần Cứng, Device Tree, Kernel Và Yocto (Trước Khi Chạy)

Ở tầng thấp nhất, cảm biến Camera giao tiếp với chip SoC qua **2 nhóm đường dây vật lý tách biệt**, đòi hỏi phải khai báo đầy đủ trong Device Tree và bật đúng các thành phần trong Linux Kernel / Yocto:

```text
+------------------+   1. Điều khiển: I2C + Clock MCLK + GPIO Reset   +------------------+
|                  |<-------------------------------------------------|                  |
| CẢM BIẾN CAMERA  |                                                  |     CHIP SoC     |
| (Sensor/SerDes)  |   2. Dữ liệu ảnh cao tốc: MIPI CSI-2 (2/4 lane)  | (CSI-2 Rx / ISP) |
|                  |=================================================>|                  |
+------------------+                                                  +------------------+
```

1. **Cấu hình trong Device Tree (`.dts`):**
   - **Trên nhánh Bus I2C:** Khai báo node của cảm biến Camera (địa chỉ Slave I2C, chuỗi định danh `compatible` để gọi driver cảm biến, chân nguồn/reset GPIO và tần số xung nhịp đầu vào `MCLK` thường là `24MHz`).
   - **Trên nhánh Thu hình của SoC (`CSI-2 Receiver` & `ISP`):** Bật trạng thái hoạt động (`status = "okay"`).
   - **Liên kết đồ thị cổng (`port` / `endpoint`):** Khai báo mối nối hai chiều (`remote-endpoint`) nối từ cổng phát của Cảm biến sang cổng thu MIPI CSI-2 của SoC, chỉ định rõ số làn dữ liệu (`data-lanes`, ví dụ 2 làn hoặc 4 làn) và tần số truyền bit.
2. **Cấu hình trong Linux Kernel (`menuconfig`):**
   - Bật **V4L2 Core & Media Controller Framework**: Cho phép Kernel quản lý chuỗi các khối phần cứng xử lý ảnh nối tiếp nhau và xuất giao diện `/dev/media0`, `/dev/v4l-subdev*`, `/dev/video*`.
   - Bật **Bộ cấp phát vùng nhớ DMA liên tục (`CMA - Contiguous Memory Allocator` & `videobuf2-dma-contig`)**: Dành riêng một vùng RAM vật lý lớn liên tục (ví dụ `128MB – 256MB`) để chứa các khung hình độ phân giải cao phục vụ truyền **Zero-Copy (`DMABuf`)** giữa Camera, Bộ nén và Màn hình.
   - Bật **3 nhóm Driver phần cứng:** (1) Driver điều khiển cảm biến Camera qua I2C, (2) Driver khối thu MIPI CSI / ISP của SoC (tạo `/dev/video0`), và (3) Driver khối giải mã/mã hóa phần cứng VPU theo chuẩn **V4L2 Memory-to-Memory** (tạo `/dev/video11`).
3. **Cấu hình gói phần mềm trong Yocto Project (`RootFS`):**
   - Đóng gói bộ công cụ cấu hình tầng thấp **`v4l-utils`** (chứa `media-ctl` và `v4l2-ctl`).
   - Đóng gói **GStreamer Core** kèm bộ plugin chứa `v4l2src` (`plugins-good`), bộ điều khiển bộ nén phần cứng `v4l2h264enc` / màn hình `waylandsink` (`plugins-bad` hoặc BSP plugin của hãng SoC) và dịch vụ hiển thị `Wayland/Weston`.

---

### Giai Đoạn B: Khởi Động Driver & Thiết Lập Tuyến Phần Cứng V4L2 (`Media Controller Setup`)

Khi board khởi động, các driver Kernel dò tìm phần cứng và tạo ra một **đường ống phần cứng bên trong Kernel** trước cả khi GStreamer được gọi lên:

```text
[TRONG LINUX KERNEL: ĐỒ THỊ PHẦN CỨNG QUẢN LÝ BỞI /dev/media0]

  /dev/v4l-subdev0         /dev/v4l-subdev1          /dev/v4l-subdev2         /dev/video0
+-----------------+     +--------------------+     +------------------+     +---------------+
|  Camera Sensor  |     | MIPI CSI2 Receiver |     |   Khối ISP SoC   |     | V4L2 Capture  |
| (Raw Bayer 10b) | ==> | (Thu gói tín hiệu) | ==> | (Chuyển ra NV12) | ==> | (Đầu ra App)  |
+-----------------+     +--------------------+     +------------------+     +---------------+
   [Pad 0: 720p]           [Pad 0 -> Pad 1]           [Pad 0 -> Pad 1]       [Format: NV12]
```

- **Bước 1 — Ghép nối bất đồng bộ lúc Boot (`V4L2 Async Binding`):** Driver CSI của SoC khởi chạy trước và đứng chờ; ngay khi Driver Cảm biến I2C cấp nguồn, lắc chân Reset và đọc đúng mã `CHIP_ID` của cảm biến, Kernel tự động ghép toàn bộ chuỗi trên thành đồ thị `/dev/media0` và sinh ra nút thiết bị **`/dev/video0`**.
- **Bước 2 — Thiết lập tuyến và đồng bộ định dạng phần cứng (bằng `media-ctl` & `v4l2-ctl`):**
  - Trên các SoC nhúng phức tạp, `/dev/video0` chỉ là cửa nhận dữ liệu vào RAM ở cuối chuỗi. Trước khi chạy GStreamer, hệ thống (thông qua kịch bản khởi động hoặc dịch vụ cấu hình) phải bật liên kết (enable link) và **thiết lập định dạng đồng bộ tại từng điểm nối phần cứng**:
    - Cảm biến được cấu hình xuất ảnh thô (ví dụ chuẩn Bayer `1280x720 @ 30fps`).
    - Khối `MIPI CSI Receiver` được cấu hình nhận đúng chuẩn Bayer `1280x720`.
    - Khối `ISP` nhận Bayer `1280x720`, tự khử nhiễu/cân bằng trắng bằng phần cứng và chuyển đầu ra thành hệ màu **`NV12` (`1280x720`)** đẩy tới `/dev/video0`.
  - *Lưu ý sống còn:* Nếu một mắt xích trung gian trong `/dev/media0` bị đặt lệch độ phân giải (ví dụ Sensor xuất `1080p` nhưng ISP đặt nhận `720p`), khi GStreamer mở `/dev/video0` sẽ lập tức bị Kernel từ chối với lỗi đứt đường ống (**`EPIPE - Broken Pipe`**).

---

### Giai Đoạn C: Thiết Lập & Khởi Tạo Đường Ống GStreamer (`Setup, Negotiation & Buffer Allocation`)

Sau khi `/dev/video0` đã sẵn sàng nhả ảnh `NV12 1280x720 @ 30fps`, ứng dụng khởi tạo GStreamer Pipeline gồm 2 nhánh (Hiển thị & Ghi hình) và kích hoạt chuỗi chuyển trạng thái từ `NULL` lên `PLAYING`. Bên dưới hậu trường diễn ra **4 bước cấu hình tự động**:

```text
[TRÌNH TỰ SETUP TỰ ĐỘNG KHI BẬT PIPELINE: NULL ──► READY ──► PAUSED ──► PLAYING]

  1. NULL ──► READY (Mở thiết bị phần cứng):
     • v4l2src mở /dev/video0, kiểm tra năng lực phần cứng (QUERYCAP: hỗ trợ DMABuf).
     • v4l2h264enc mở bộ nén cứng /dev/video11; waylandsink kết nối tới Wayland Server.

  2. READY ──► PAUSED (Đàm phán định dạng & Cấp phát vùng đệm Zero-Copy):
     • Bước 2a - Caps Negotiation: capsfilter khóa yêu cầu [NV12, 1280x720, 30fps, DMABuf],
       truyền qua tee xuống cả waylandsink và v4l2h264enc để xác nhận cả 2 nhánh đều đọc
       trực tiếp được NV12 mà không cần khối chuyển đổi màu bằng CPU.
     • Bước 2b - Chốt cấu hình V4L2: v4l2src gọi xuống /dev/video0 đặt định dạng NV12 720p
       (VIDIOC_S_FMT) và khóa tốc độ 30fps (VIDIOC_S_PARM).
     • Bước 2c - Cấp phát BufferPool trên CMA RAM: v4l2src xin Kernel cấp phát 4–6 vùng đệm
       vật lý liên tục trong CMA RAM (REQBUFS), xuất mỗi vùng thành mã dmabuf_fd (EXPBUF),
       rồi xếp sẵn toàn bộ 4–6 vùng trống vào hàng đợi nhận ảnh của Driver Camera (QBUF).
     • Bước 2d - Mở 3 Luồng xử lý (Streaming Threads): 1 luồng cho v4l2src, và tại 2 khối
       queue sau tee tự động tách thêm 2 luồng riêng cho nhánh Màn hình và nhánh Ghi hình.

  3. PAUSED ──► PLAYING (Mở van dòng chảy):
     • Pipeline cấp phát đồng hồ chuẩn toàn cục (GstClock).
     • v4l2src phát lệnh mở luồng phần cứng (VIDIOC_STREAMON) -> Cảm biến bơm khung hình!
```

**Các tham số cấu hình then chốt trên từng khối GStreamer trong giai đoạn này:**
- **Tại `v4l2src`:** Phải đặt chế độ vào/ra là **`dmabuf`** (thay vì `mmap`/copy mặc định) để kích hoạt đường truyền Zero-Copy.
- **Tại `queue` của nhánh Hiển thị:** Cấu hình giới hạn hàng đợi chỉ giữ tối đa **1–2 khung hình** và bật chế độ xả tràn đầu ra (**`leaky = downstream`**). Nếu màn hình tạm thời bận, hàng đợi tự động bỏ khung hình cũ nhất để luôn nạp khung hình mới nhất vừa chụp, triệt tiêu hoàn toàn hiện tượng hình ảnh bị trễ (lag).
- **Tại `waylandsink`:** Đặt chế độ đồng bộ đồng hồ **`sync = false`** để khung hình vừa tới là vẽ lên màn hình ngay lập tức, đạt độ trễ tối thiểu cho Camera quan sát trực tiếp.
- **Tại `v4l2h264enc` (nhánh Ghi hình):** Cấu hình mức `bitrate` mục tiêu và chu kỳ chèn khung hình khóa (`GOP / IDR interval`, ví dụ mỗi 30 frame có 1 khung I-frame độc lập) để video `.mp4` tua mượt và không bị vỡ hình kéo dài.

---

### Giai Đoạn D: Luồng Chạy Thời Gian Thực Của Từng Khung Hình & Vòng Tuần Hoàn Trả Buffer

Khi đã ở trạng thái `PLAYING`, cứ mỗi **`33,3 mili-giây`** (`30fps`), một khung hình đi xuyên từ ống kính Camera tới cả Màn hình lẫn tệp `.mp4` theo sơ đồ luồng 3 tầng khép kín sau:

```text
====================================================================================
1. TẦNG PHẦN CỨNG (SoC Hardware — Dữ liệu Pixel thật CHỈ nằm yên trong CMA RAM!)
====================================================================================
  [Cảm biến Camera] ──(MIPI CSI-2)──► [ISP] ──(Ghi DMA)──► (( VÙNG ĐỆM CMA RAM #0 ))
                                                                │               │
                                                     (Đọc DMA)  │               │ (Đọc DMA)
                                                                ▼               ▼
                                                       [Display / LCD]   [Chip VPU H.264]

====================================================================================
2. TẦNG NHÂN LINUX (Kernel Space — Quản lý ngắt phần cứng & hàng đợi DMA)
====================================================================================
  [V4L2 Capture: /dev/video0]               [DRM / Wayland]     [V4L2 M2M: /dev/video11]
       │               ▲                           ▲                    ▲        │
  (1) DQBUF       (6) QBUF trả                     │                    │        │ (Gói H.264
  (Xuất fd #0)     khi ref == 0             (4a) Gửi fd #0       (4b) Gửi fd #0  │  đã nén)
       ▼               │                           │                    │        ▼
====================================================================================
3. TẦNG USER SPACE — GSTREAMER (Chỉ truyền mã 'dmabuf_fd #0' nhẹ vài chục byte!)
====================================================================================
  [Thread 1: Thu hình]
     v4l2src (nhận fd #0, gắn giờ PTS, tạo GstBuffer có ref_count = 1)
        ──► capsfilter ──► tee (tăng bộ đếm ref_count lên = 2, chia 2 ngả)
                            │
                            ├──► [Thread 2: Hiển thị - tách bởi queue 1]
                            │     queue (leaky) ──► waylandsink (vẽ xong: ref - 1)
                            │
                            └──► [Thread 3: Ghi hình - tách bởi queue 2]
                                  queue ──► v4l2h264enc (VPU nén xong: ref - 1)
                                        ──► h264parse ──► mp4mux ──► filesink (.mp4)
```

**Giải thích chi tiết cơ chế phối hợp trong 1 chu kỳ khung hình:**
1. **Ghi DMA & Báo ngắt:** Khối ISP ghi xong toàn bộ `1,38 MB` dữ liệu ảnh `NV12` của khung hình vào **Vùng đệm CMA RAM #0** rồi phát ngắt phần cứng đánh thức driver `/dev/video0`.
2. **Đóng gói không sao chép (`DQBUF`):** Luồng `Thread 1` (`v4l2src`) thức dậy, rút thẻ bài `dmabuf_fd #0` ra khỏi driver (lúc này Vùng đệm #0 tạm thời thuộc quyền giữ của GStreamer), đóng dấu thời gian `PTS` lấy từ `GstClock` và bọc vào vỏ `GstBuffer`.
3. **Phân nhánh không nhân đôi RAM tại `tee`:** Khối `tee` **không hề copy `1,38 MB` ảnh ra làm hai bản**, mà chỉ tăng biến đếm tham chiếu của Vùng đệm #0 lên **`ref_count = 2`**, rồi đẩy thẻ bài vào 2 hàng đợi `queue` của 2 nhánh chạy song song trên 2 nhân CPU khác nhau:
   - **Nhánh Hiển thị (`Thread 2`):** Đưa `dmabuf_fd #0` xuống hệ thống đồ họa Wayland/DRM để bộ điều khiển màn hình đọc thẳng CMA RAM quét lên LCD. Quét xong, nhánh này báo nhả buffer (`ref_count` giảm từ `2` xuống `1`).
   - **Nhánh Ghi hình (`Thread 3`):** Đưa `dmabuf_fd #0` vào bộ nén cứng `v4l2h264enc` (`/dev/video11`). Phần cứng VPU đọc thẳng CMA RAM nén khối ảnh `1,38 MB` thành gói H.264 chỉ còn khoảng `15 KB` đẩy tiếp cho `h264parse` → `mp4mux` → `filesink` lưu xuống bộ nhớ Flash. Ngay khi VPU đọc xong ảnh gốc, nhánh này nhả buffer (`ref_count` giảm từ `1` về **`0`**).
4. **Tự động thu hồi vùng đệm (`Recycle / QBUF`):** Ngay khoảnh khắc `ref_count` chạm mốc **`0`** (tức là chắc chắn cả Màn hình lẫn VPU đều đã dùng xong), `BufferPool` của `v4l2src` tự động gọi lệnh `VIDIOC_QBUF` trả Vùng đệm CMA RAM #0 về lại hàng đợi của `/dev/video0` để hứng khung hình mới. Nhờ vòng tuần hoàn này, toàn bộ hệ thống chạy hàng nhiều giờ liên tục chỉ với cố định 4–6 vùng đệm RAM và **CPU chỉ tiêu tốn ~5%**.

---

### Giai Đoạn E: Quy Trình Đóng Luồng An Toàn (`EOS`) & Bảng Kiểm Chứng Lỗi Thực Chiến

1. **Quy trình dừng hệ thống chuẩn (Tránh hỏng file `.mp4`):**
   - Định dạng `.mp4` bắt buộc phải ghi bảng mục lục tổng kết (`moov atom`) ở thời điểm kết thúc quay. Nếu tắt ngang ứng dụng hoặc rút điện đột ngột, file `.mp4` dù có dung lượng hàng trăm MB vẫn không thể mở xem được.
   - **Luồng đóng chuẩn trong GStreamer:** Ứng dụng phát tín hiệu **`EOS` (`End-Of-Stream`)** vào đầu đường ống → `v4l2src` ngừng lấy ảnh mới và truyền cờ `EOS` xuôi qua `tee` xuống cả 2 nhánh → `v4l2h264enc` xả nốt các khung hình còn nằm trong bộ nhớ đệm VPU → `mp4mux` nhận được `EOS` liền chốt bảng mục lục đóng file hoàn chỉnh → cả 2 Sink đồng loạt báo đã nhận đủ `EOS` lên `GstBus` → ứng dụng chính thức chuyển Pipeline về trạng thái **`NULL`** (phát lệnh `VIDIOC_STREAMOFF`, đóng `/dev/video0` và trả toàn bộ CMA RAM về cho Kernel).

2. **Bảng chẩn đoán nhanh các lỗi cấu hình thường gặp nhất từ A–Z:**

| Hiện tượng lỗi khi vận hành | Tầng phát sinh | Nguyên nhân gốc rễ & Cách xử lý cấu hình |
| :--- | :--- | :--- |
| Không xuất hiện `/dev/video0` sau khi boot | **Giai đoạn A / B** (Device Tree / I2C) | Sai địa chỉ I2C, thiếu nguồn/xung `MCLK` cấp cho Sensor, hoặc khai báo thiếu liên kết `remote-endpoint` giữa Sensor và CSI trong Device Tree. |
| Có `/dev/video0` nhưng vừa chạy báo lỗi `Broken pipe (EPIPE)` | **Giai đoạn B** (Media Controller) | Chưa bật link trên `/dev/media0` hoặc đặt lệch độ phân giải/hệ màu giữa các khối `Sensor → CSI → ISP` (cần đồng bộ lại bằng `media-ctl`). |
| Pipeline dừng ngay lập tức với lỗi `not-negotiated (-4)` | **Giai đoạn C** (Caps Negotiation) | Định dạng yêu cầu ở `capsfilter` không khớp với định dạng `/dev/video0` hỗ trợ, hoặc hệ màu Camera xuất ra (`YUY2`) khác hệ màu VPU nhận vào (`NV12`). |
| Pipeline treo đứng không lên hình ở bước `PAUSED` | **Giai đoạn C** (Threading) | Quên đặt khối **`queue`** ở ngay đầu mỗi nhánh sau ngã ba **`tee`**, làm 1 luồng duy nhất bị khóa cứng khi chờ cả 2 Sink cùng Preroll (**Deadlock**). |
| Hình chạy được nhưng CPU vọt lên 80% – 100% | **Giai đoạn C / D** (Buffer / Codec) | Chưa bật `io-mode=dmabuf` (bị copy ảnh qua CPU) hoặc dùng nhầm bộ đổi màu/nén bằng phần mềm (`videoconvert`, `x264enc`) thay vì khối phần cứng SoC. |
| Hình trên màn hình bị trễ 1 – 2 giây so với thực tế | **Giai đoạn C** (Queue / Clock) | Để `queue` mặc định tích trữ tới 200 frame cũ hoặc chưa tắt `sync=false` trên Sink hiển thị (cần giới hạn `max-size-buffers=2` + `leaky=downstream`). |

---

## 3. Đối Chiếu: Nếu KHÔNG Dùng GStreamer Thì Hệ Thống Hoạt Động Như Thế Nào?

Nếu giữ nguyên phần cứng và cấu hình V4L2 ở Giai đoạn A & B nhưng **bỏ GStreamer ra khỏi User Space**, ứng dụng của bạn phải tự gọi trực tiếp xuống từng giao diện Kernel và tự khâu nối mọi thứ bằng tay:

```text
[Thread 1: Tự điều khiển V4L2 Capture /dev/video0] (Mở thiết bị -> REQBUFS -> EXPBUF -> DQBUF)
    │  (Tự lập trình Ring Buffer, khóa đồng bộ Mutex và tự quản lý bộ đếm ref_count = 2)
    ├──► [Thread 2: Hiển thị] Tự gọi thư viện libdrm / KMS ánh xạ dmabuf_fd vẽ ra màn hình
    └──► [Thread 3: Ghi hình] Tự điều khiển 2 hàng đợi vào/ra của V4L2 M2M (/dev/video11)
    │                         lấy gói H.264 thô ──► Tự tính nhãn giờ PTS/DTS gọi FFmpeg ghi .mp4
    ▼
[Phải tự kiểm soát khi CẢ 2 nhánh đều dùng xong (ref_count == 0) mới gọi QBUF trả lại Camera]
```

| Tiêu chí so sánh | Có dùng GStreamer | Không dùng GStreamer (Tự viết trực tiếp trên V4L2/DRM/FFmpeg) |
| :--- | :--- | :--- |
| **Khối lượng công việc** | Rất gọn nhẹ; GStreamer tự lo đàm phán định dạng, chia Thread, quản lý `BufferPool`, đếm `ref_count` và đóng gói `.mp4`. | Khối lượng phát triển gấp 15 – 20 lần; chỉ cần sơ suất quản lý sai 1 nhịp trả `QBUF` sẽ gây xé hình hoặc cạn buffer làm treo cứng Camera sau 4 khung hình. |
| **Khả năng đổi dòng chip SoC** | **Rất cao:** Đổi từ chip NXP sang Renesas/TI chỉ cần đổi tên khối nén phần cứng trong cấu hình đường ống. | **Rất thấp:** Phụ thuộc chặt vào API/SDK riêng của từng hãng SoC, đổi chip phải viết lại phần lớn tầng xử lý. |
| **Bộ nhớ RAM & Tốc độ lên hình lúc mới Boot** | Tốn thêm **~15 – 30 MB RAM** cho hệ thống thư viện/plugin và mất **~200 – 400 ms** khởi tạo đường ống. | **Siêu nhẹ (< 2 MB RAM)**, mở Camera vẽ thẳng lên màn hình chỉ trong **< 30 – 50 ms** ngay khi Kernel vừa khởi động xong. |

- **Khi nào chọn DÙNG GStreamer (90% hệ thống nhúng):** Hệ thống giải trí trung tâm (Infotainment), Camera đa luồng vừa xem vừa ghi hình/phát mạng (RTSP/WebRTC), hệ thống ADAS kết hợp AI — cần kiến trúc chuẩn hóa, ổn định, dễ mở rộng và dễ bảo trì.
- **Khi nào chọn KHÔNG dùng GStreamer:** Bài toán **Camera lùi ô tô (Early Rear-View Camera)** bắt buộc xuất hình lên màn `< 1,5 giây` ngay từ lúc vặn chìa khóa khởi động (nối tắt trực tiếp `V4L2 → DRM/KMS` ở giai đoạn boot sớm, không chờ nạp cả hệ thống đồ họa và thư viện lớn), hoặc thiết bị giá rẻ có dung lượng RAM/Flash quá hạn chế (`< 64 MB`).
