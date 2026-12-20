# 📷 Project Design: `RPi3-SmartCam` — Hệ Thống Camera Nhúng Thông Minh Trên Raspberry Pi 3B+ (V4L2 `unicam` + `bcm2835-isp` + `libcamera 3A` + Hardware H.264 Zero-Copy)

> **Phần cứng mục tiêu:** **1x Raspberry Pi 3B+ (`Broadcom BCM2837B0`, 4x Cortex-A53 @ 1.4GHz, 1GB RAM)** + **1x Module Camera Pi (Cáp dẹt CSI 15-pin)** *(hỗ trợ cả chạy có màn hình HDMI hoặc chạy Headless qua SSH/Wi-Fi xem hình trực tiếp trên Laptop)*.  
> **Mục tiêu kỹ thuật:** Triển khai từ **A → Z** một dự án Embedded Linux thực thụ — bắt đầu từ cấu hình **Yocto Machine, Boot Config, Device Tree (`.dtb`/`.dtbo`), Linux Kernel V4L2/Media Controller, vùng nhớ CMA DMA-BUF**, cho đến lập trình **Direct V4L2 C API (`open/ioctl/mmap/poll`)**, **`libcamera` (`Pipeline Handler · IPA · 3A`)** và **`GStreamer` Hardware H.264**, kèm **Cổng Kiểm Thử (Test Gate)** nghiệm thu chặt chẽ ở từng công đoạn.

---

## 1. Ánh Xạ Chuẩn Xác Sơ Đồ Kiến Trúc Sang Phần Cứng `Raspberry Pi 3B+`

Sơ đồ gốc minh họa kiến trúc Linux Camera hiện đại trên Pi 5 (`rp1-cfe` + `pisp-be`). Trên chiếc **Raspberry Pi 3B+** của bạn (chạy Kernel 6.x qua Yocto hoặc Raspberry Pi OS Bookworm), nhân Linux vận hành **kiến trúc phân tách tương đương 1–1**. Đặc biệt, **Pi 3B+ còn sở hữu khối nén H.264 phần cứng (`bcm2835-codec` tại `/dev/video11`)** giúp quay/stream `720p@30fps` chỉ tốn **< 18% CPU** và chạy cực kỳ nhẹ nhàng trên 1GB RAM:

![Sơ đồ Kiến trúc Camera Stack trên Raspberry Pi 3B+](./docs/rpi3_camera_architecture.svg)

### Bảng Đối Chiếu Từng Khối Giữa Sơ Đồ Gốc Và Raspberry Pi 3B+

| Khối trên Sơ đồ gốc | Thành phần thực tế trên **Raspberry Pi 3B+** | Vai trò trong Project của bạn |
| :--- | :--- | :--- |
| `Camera Module 3 (IMX708)` | **Module Cam Pi đang có** (`OV5647` v1 / `IMX219` v2 / `IMX708` v3) | Xuất ảnh thô **Raw Bayer 10-bit** qua cáp dẹt `MIPI CSI-2 (2 lanes)` và nhận lệnh cấu hình phơi sáng/gain qua bus `I2C`. |
| `rp1-cfe (CSI-2 rx)` | **`bcm2835-unicam`** (`/dev/video0`, `/dev/media0`) | Cổng thu MIPI CSI-2 của SoC BCM2837, dùng DMA ghi thẳng khung ảnh Raw Bayer vào vùng nhớ vật lý `CMA DRAM`. |
| `pisp-be (ISP back end · m2m)` | **`bcm2835-isp`** (`/dev/video13` → `/dev/video14, 15, 16`) | Khối ISP **Memory-to-Memory (`m2m`)**: đọc Raw Bayer từ DRAM, khử nhiễu/cân bằng màu và xuất đồng thời **2 luồng ảnh sạch** (`720p NV12` + `320x240 YUV`) kèm thống kê sáng `Stats`. |
| `libcamera (pipeline · IPA · 3A)` | **`libcamera` (`vc4` pipeline handler + `rpi/vc4` IPA)** | Đọc thống kê từ `/dev/video16`, tính toán thuật toán **`3A` (Auto-Exposure, Auto-White-Balance)** rồi cập nhật ngược xuống `bcm2835-isp` và thanh ghi `I2C` của Camera ở từng khung hình. |
| `libv4l2 (open · ioctl · mmap · poll)` *(Nhánh Trái không cần USB Cam!)* | **Thực hành trực tiếp trên `/dev/video0` (`unicam`) + `/dev/video11` (`bcm2835-codec`)** | Không cần mua thêm Webcam USB — bạn vẫn tự tay viết code C thuần `open/ioctl/mmap/expbuf/poll` bắt thẳng khung Raw Bayer từ `unicam` và điều khiển bộ nén cứng H.264 M2M! |

---

## 2. Cấu Trúc Tổ Chức Mã Nguồn & Tài Liệu Của Project (`d:\ITV\V4L2\`)

```text
V4L2/
├── README.md                           # Đặc tả kiến trúc & Lộ trình WBS chi tiết từ A -> Z
├── CMakeLists.txt                      # Hệ thống build C/C++17 (Native trên RPi 3B+ hoặc Yocto SDK)
├── yocto/
│   ├── local.conf.sample               # Cấu hình Machine raspberrypi3-64, CMA, GPU_MEM & Packages
│   ├── camera-v4l2.cfg                 # Kernel Configuration Fragment bật V4L2, Unicam, ISP, Codec
│   └── rpi3-smartcam_1.0.bb            # Yocto Recipe đóng gói ứng dụng & systemd service vào RootFS
├── scripts/
│   ├── 01_test_dts_and_i2c.sh          # Script kiểm chứng Công đoạn 1 (Device Tree & I2C Bus 10)
│   ├── 02_export_media_graph.sh        # Script kiểm chứng Công đoạn 2 (Xuất đồ thị /dev/media* ra .svg)
│   ├── 03_cli_smoke_test.sh            # Script kiểm chứng Công đoạn 3 (Test Raw CSI, ISP & HW H.264)
│   ├── 04_test_direct_v4l2.sh          # Script kiểm chứng Công đoạn 4 (Direct V4L2 Raw Bayer & PPM)
│   ├── 04_laptop_viewer.sh             # Script chạy trên Laptop để xem luồng Video H.264 từ Pi 3B+
│   ├── 05_test_libcamera_dual_3a.sh    # Script kiểm chứng Công đoạn 5 (Dual-Stream ISP & IPA 3A)
│   ├── 06_pi_stream_and_record.sh      # Script kiểm chứng Công đoạn 6 (RTP/UDP Wi-Fi + Hộp đen MP4)
│   ├── 07_benchmark_and_burnin.sh      # Script đo Benchmark HW vs SW & nghiệm thu Công đoạn 7
│   └── stream_5000.sdp                 # File mô tả SDP mở luồng RTP/UDP cổng 5000 trên VLC/FFplay
├── src/
│   ├── 01_v4l2_inspector.c             # [Công đoạn 2] Quét ioctl QUERYCAP phân loại toàn bộ /dev/video*
│   ├── 02_v4l2_raw_unicam.c            # [Công đoạn 4] Code C thuần (open/ioctl/mmap/expbuf/poll) bắt Raw Bayer
│   ├── 03_libcamera_dual_3a.cpp        # [Công đoạn 5] Code C++ libcamera: mở 2 luồng ISP + đọc/khóa IPA 3A
│   └── 04_smartcam/                    # [Công đoạn 7] Daemon C++17 tách module Header/Source theo tính năng:
│       ├── smartcam_types.hpp          #   ├─ Cấu hình (SmartCamConfig), Struct dữ liệu & Đọc nhiệt độ SoC
│       ├── dual_camera_capture.hpp/.cpp#   ├─ Module 1: Thu hình kép ISP (720p + 320x240) + mmap(offset=0) + 3A
│       ├── motion_detector.hpp/.cpp    #   ├─ Module 2: Trừ nền Luma 320x240 (< 0.3% CPU) + Warm-up 3A 30 frames
│       ├── h264_stream_engine.hpp/.cpp #   ├─ Module 3: Nén cứng /dev/video11 1 lần -> RTP/UDP + AppSink H.264
│       ├── event_mp4_recorder.hpp/.cpp #   ├─ Module 4: Vòng đệm Pre-Roll 2s + Đóng gói sự kiện .mp4 (IDR + MOOV)
│       └── main.cpp                    #   └─ Nhạc trưởng điều phối 4 module chạy 24/7 & bắt SIGTERM an toàn
├── systemd/
│   └── rpi3-smartcam.service           # Unit file tự khởi chạy dịch vụ Camera sau khi boot
└── docs/
    ├── rpi3_camera_architecture.svg    # Sơ đồ kiến trúc 4 tầng trên Raspberry Pi 3B+
    └── project_roadmap.svg             # Sơ đồ lộ trình 8 công đoạn & cổng kiểm thử (Test Gates)
```

---

## 3. Lộ Trình Triển Khai Chia Nhỏ Từ A → Z (8 Công Đoạn & Bài Test Từng Bước)

> **Nguyên tắc kỹ sư BSP / Embedded Linux:** Tuyệt đối không viết ứng dụng C++/GStreamer ở tầng trên khi chưa xác nhận tầng dưới đã thông suốt. Mỗi công đoạn dưới đây đều kết thúc bằng một **Cổng Kiểm Thử (Test Gate)** — phải đạt đủ các dấu tích `Pass` mới chuyển sang công đoạn tiếp theo.

![Lộ trình 8 Công đoạn thực hiện dự án từ A đến Z](./docs/project_roadmap.svg)

---

### 🔹 CÔNG ĐOẠN 0: Cấu Hình Machine, Bootloader Tham Số & Hệ Điều Hành (Yocto / RPi OS)

**Mục tiêu:** Thiết lập đúng cấu hình phần cứng `BCM2837B0` 64-bit, phân bổ hợp lý **1GB RAM** giữa Linux Kernel, vùng đệm liên tục **CMA (`256MB`)** cho `videobuf2 dma-buf` và **GPU Firmware (`128MB`)** cho khối nén cứng H.264.

#### Các đầu việc chi tiết
- **Việc 0.1 — Chọn nhánh triển khai OS phù hợp:**
  - *Cách 1 (Chuẩn BSP Yocto Project — nhánh `scarthgap` LTS):* Thêm các layer `poky`, `meta-openembedded/meta-oe`, `meta-openembedded/meta-multimedia`, `meta-openembedded/meta-python` và **`meta-raspberrypi`** vào `conf/bblayers.conf`.
  - *Cách 2 (Bring-up nhanh trên Raspberry Pi OS Bookworm Lite 64-bit):* Flash bản 64-bit Lite lên thẻ nhớ SD để có sẵn môi trường chuẩn đối chiếu phần cứng trước hoặc song song với bản build Yocto.
- **Việc 0.2 — Cấu hình Machine & Biến hệ thống cho Raspberry Pi 3B+:**
  - Nếu build **Yocto (`conf/local.conf`)**:
    ```bitbake
    # 1. Định nghĩa Machine 64-bit cho Raspberry Pi 3B+ (Cortex-A53)
    MACHINE = "raspberrypi3-64"

    # 2. Bật kiến trúc đồ họa/camera chuẩn DRM/KMS & V4L2 hiện đại (loại bỏ legacy MMAL cũ)
    VC4GRAPHICS = "1"
    VC4DTBO = "vc4-kms-v3d,cma-256"
    GPU_MEM = "128"

    # 3. Bật bus ngoại vi phục vụ Debug & Camera
    ENABLE_UART = "1"
    ENABLE_I2C = "1"
    RPI_EXTRA_CONFIG = "\ncamera_auto_detect=1\n"

    # 4. Cài đặt trọn bộ công cụ chẩn đoán tầng thấp, libcamera và GStreamer V4L2
    IMAGE_INSTALL:append = " \
        kernel-modules i2c-tools v4l-utils media-ctl \
        libcamera libcamera-apps libcamera-gst \
        gstreamer1.0 gstreamer1.0-plugins-base \
        gstreamer1.0-plugins-good gstreamer1.0-plugins-bad \
    "
    ```
  - Nếu cấu hình trực tiếp trên thẻ nhớ (`/boot/firmware/config.txt` hoặc `/boot/config.txt`):
    ```ini
    arm_64bit=1
    enable_uart=1
    dtparam=i2c_arm=on
    camera_auto_detect=1
    dtoverlay=vc4-kms-v3d,cma-256
    gpu_mem=128
    ```
- **Việc 0.3 — Flash thẻ nhớ, đấu nối UART Console (GPIO 14 TX / GPIO 15 RX — `115200 8N1`) và thiết lập IP tĩnh qua Wi-Fi/Ethernet để SSH.**

#### 🧪 Bước Test Công Đoạn 0 (Test Gate 0 — Nghiệm thu Machine & Phân bổ RAM)
Chạy các lệnh kiểm tra sau trên Raspberry Pi 3B+:
```bash
# 1. Xác nhận Kernel đã chạy ở chế độ 64-bit (aarch64) trên đúng dòng board Pi 3B+:
uname -m && tr -d '\0' < /proc/device-tree/model && echo ""

# 2. Xác nhận vùng nhớ CMA (Contiguous Memory Allocator) đã được cấp đúng ~256MB (262144 kB):
grep -i cma /proc/meminfo
dmesg | grep -i cma

# 3. Kiểm tra tổng RAM còn lại cho Linux và bộ nhớ GPU VPU:
free -h
```
- **Tiêu chí qua cổng (Pass Criteria):**
  - [ ] Model báo đúng `Raspberry Pi 3 Model B Plus Rev 1.3`, kiến trúc `aarch64`.
  - [ ] `CmaTotal` đạt `~262144 kB` (`256 MB`). *(Nếu `CmaTotal: 0 kB` hoặc chỉ `64 MB`, khi mở Camera 720p/1080p Zero-Copy sẽ bị lỗi `ENOMEM` không cấp phát được `dma-buf`!).*

---

### 🔹 CÔNG ĐOẠN 1: Cấu Hình Device Tree (`.dtb` / `.dtbo`), Phân Luồng Bus I2C & Cấp Nguồn Cảm Biến

**Mục tiêu:** Đảm bảo Device Tree mô tả đúng phần cứng của Pi 3B+ (`bcm2710-rpi-3-b-plus.dtb`), kích hoạt đúng Overlay của cảm biến Camera, cấp xung `24MHz` + nguồn GPIO và nhìn thấy chip Camera trả lời ACK trên đường dây **I2C**.

#### Các đầu việc chi tiết
- **Việc 1.1 — Đấu nối vật lý cáp dẹt CSI 15-pin & Xác định mã Cảm biến:**
  - Tắt nguồn Pi 3B+ trước khi cắm cáp dẹt vào khe **CAMERA** (nằm giữa cổng HDMI và cổng Audio 3.5mm; mặt tiếp điểm kim loại màu bạc hướng về phía cổng HDMI).
  - Xác định loại Module Cam Pi của bạn để chọn đúng Overlay nếu tắt `camera_auto_detect`:
    - Cam Pi v1 (5MP): chip **`ov5647`** → địa chỉ I2C **`0x36`** → `dtoverlay=ov5647`
    - Cam Pi v2 (8MP): chip **`imx219`** → địa chỉ I2C **`0x10`** → `dtoverlay=imx219`
    - Cam Pi v3 (12MP Autofocus): chip **`imx708`** → địa chỉ I2C **`0x1a`** → `dtoverlay=imx708`
- **Việc 1.2 — Giải phẫu cấu trúc Device Tree của tuyến Camera trên RPi 3B+:**
  - Dùng `dtc` dịch ngược file `.dtb` / `.dtbo` (hoặc đọc trực tiếp `/proc/device-tree/`) để nắm rõ 4 mắt xích phần cứng được nối nhau trong Device Tree:
    1. **Bộ chuyển mạch I2C (`i2c0mux` → `i2c_csi_dsi`):** Trên Pi 3B+, bộ điều khiển `i2c0` được đa hợp chân Pinmux; nhánh nối ra khe cắm Camera xuất hiện trên Linux dưới tên **`/dev/i2c-10`**.
    2. **Nguồn & Xung nhịp Camera:** Node `cam1_reg` (điều khiển chân GPIO bật nguồn 2.8V/1.8V cho cảm biến) và `cam1_clk` (cấp xung tham chiếu `24.000.000 Hz`).
    3. **Node Cảm biến trong `i2c@1` (`/dev/i2c-10`):** Chứa `compatible` (ví dụ `"sony,imx219"`), địa chỉ `reg = <0x10>` và cổng xuất `port { cam_ep: endpoint { remote-endpoint = <&csi1_ep>; data-lanes = <1 2>; }; };`.
    4. **Node Khối thu MIPI CSI-2 của SoC (`csi@7e801000`):** Có `compatible = "brcm,bcm2835-unicam"`, trạng thái **`status = "okay"`**, và cổng nhận `csi1_ep` trỏ ngược lại `remote-endpoint = <&cam_ep>`.

#### 🧪 Bước Test Công Đoạn 1 (Test Gate 1 — Nghiệm thu Device Tree & Giao tiếp Vật lý I2C)
```bash
# 1. Kiểm tra khối phần cứng CSI1 (unicam) đã được bật 'okay' trong Device Tree đang chạy chưa:
tr -d '\0' < /proc/device-tree/soc/csi@7e801000/status && echo ""

# 2. Kiểm tra node cảm biến Camera đã xuất hiện trên nhánh I2C dành cho CSI chưa:
ls -la /proc/device-tree/soc/i2c0mux/i2c@1/

# 3. Liệt kê các bus I2C và quét trực tiếp bus I2C số 10 (bus nối ra cáp dẹt Camera):
i2cdetect -l
i2cdetect -y 10
```
- **Tiêu chí qua cổng (Pass Criteria):**
  - [ ] Trạng thái `csi@7e801000/status` in ra đúng chữ **`okay`**.
  - [ ] Trong `/proc/device-tree/soc/i2c0mux/i2c@1/` xuất hiện thư mục cảm biến (`ov5647@36`, `imx219@10` hoặc `imx708@1a`) có `status` là `okay`.
  - [ ] Bảng `i2cdetect -y 10` xuất hiện địa chỉ của chip (`36`, `10` hoặc `1a`) hoặc hiện chữ **`UU`** *(chữ `UU` là dấu hiệu tốt nhất: chip đã sống trên bus I2C và đã được Kernel Sensor Driver nhận quản lý!)*.
  - *Xử lý nếu lỗi:* Nếu `i2cdetect -y 10` trống trơn toàn dấu `--` và `dmesg` báo `failed to read chip id / -EREMOTEIO (-121)` → 95% là do **cắm ngược mặt cáp dẹt CSI**, cáp bị gãy ngầm, hoặc quên bật nguồn cấp trước khi probe.

---

### 🔹 CÔNG ĐOẠN 2: Cấu Hình Linux Kernel (`Kconfig`), Nạp Driver Modules & Giải Phẫu Đồ Thị Media Controller

**Mục tiêu:** Đảm bảo toàn bộ các tầng trong khối `KERNEL SPACE · EL1` và `DEVICE NODES` trên sơ đồ đều được biên dịch đúng, nạp sạch vào nhân và nối thành đồ thị `/dev/media*` hoàn chỉnh.

#### Các đầu việc chi tiết
- **Việc 2.1 — Kiểm tra / Cấu hình Kernel (`bitbake virtual/kernel -c menuconfig` → tạo `camera-v4l2.cfg`):**
  ```ini
  # Khung lõi V4L2, Subdev & Media Controller
  CONFIG_MEDIA_SUPPORT=y
  CONFIG_MEDIA_CAMERA_SUPPORT=y
  CONFIG_MEDIA_CONTROLLER=y
  CONFIG_VIDEO_DEV=y
  CONFIG_VIDEO_V4L2_SUBDEV_API=y

  # Hàng đợi bộ nhớ videobuf2 hỗ trợ mmap & CMA dma-buf Zero-Copy
  CONFIG_VIDEOBUF2_CORE=y
  CONFIG_VIDEOBUF2_V4L2=y
  CONFIG_VIDEOBUF2_DMA_CONTIG=y
  CONFIG_DMA_CMA=y

  # Driver cổng thu CSI-2 (bcm2835-unicam) & các cảm biến Camera Pi
  CONFIG_VIDEO_BCM2835_UNICAM=m
  CONFIG_VIDEO_OV5647=m
  CONFIG_VIDEO_IMX219=m
  CONFIG_VIDEO_IMX708=m

  # Driver phần cứng BCM2835 ISP M2M & Hardware H.264 Codec M2M
  CONFIG_BCM2835_VCHIQ=y
  CONFIG_VIDEO_BCM2835_ISP=m
  CONFIG_VIDEO_BCM2835_CODEC=m
  ```
- **Việc 2.2 — Viết công cụ C đầu tiên `01_v4l2_inspector.c`:**
  - Duyệt mở `/dev/video0` → `/dev/video31`, gọi `ioctl(fd, VIDIOC_QUERYCAP, &cap)` để đọc tên `driver`, `card`, `bus_info` và giải mã mặt nạ bit `device_caps` (phân biệt rõ đâu là node *Single-planar Capture* của `unicam`, đâu là node *Multi-planar M2M* của `bcm2835-codec` H.264, đâu là node *Metadata/Stats* của `bcm2835-isp`).
- **Việc 2.3 — Viết script `02_export_media_graph.sh`:**
  - Dùng `media-ctl --print-dot` xuất cấu trúc kết nối thật của `/dev/media0..3` ra tệp `.dot` và render thành ảnh `.svg`.

#### 🧪 Bước Test Công Đoạn 2 (Test Gate 2 — Nghiệm thu Kernel Drivers & Device Nodes)
```bash
# 1. Xác nhận đủ 4 nhóm Kernel Module đã được nạp tự động:
lsmod | grep -E "unicam|bcm2835_isp|bcm2835_codec|ov5647|imx219|imx708|videobuf2"

# 2. Liệt kê toàn bộ cây Device Nodes theo từng khối phần cứng:
v4l2-ctl --list-devices

# 3. Kiểm tra chi tiết liên kết 'MC link' giữa Sensor Subdev và bcm2835-unicam:
media-ctl -d /dev/media0 -p
```
- **Tiêu chí qua cổng (Pass Criteria):**
  - [ ] `v4l2-ctl --list-devices` hiển thị đầy đủ cả **3 khối phần cứng cốt lõi**:
    1. `unicam` (`/dev/video0`, `/dev/video1`)
    2. `bcm2835-isp` (`/dev/video13`, `/dev/video14`, `/dev/video15`, `/dev/video16`...)
    3. `bcm2835-codec-decode` / `encode` (`bcm2835-codec-encode` nằm tại **`/dev/video11`**).
  - [ ] Output của `media-ctl -p` trên thiết bị `unicam` thấy rõ thực thể cảm biến (`entity 1: imx219 10-0010` hoặc `ov5647 10-0036`) có đường link `-> "unicam-image":0 [ENABLED,IMMUTABLE]`.

---

### 🔹 CÔNG ĐOẠN 3: Bring-Up Tuyến Phần Cứng & Test Độc Lập Từng Khối Bằng Lệnh CLI (Smoke Test)

**Mục tiêu:** Kích hoạt dòng dữ liệu chảy qua từng khối phần cứng một cách độc lập bằng công cụ chuẩn của hệ thống để chứng minh **Cáp CSI-2 + DMA + ISP + Bộ nén H.264** đều hoạt động 100% ở `30fps` trước khi viết bất kỳ dòng code thu hình nào.

#### Các đầu việc chi tiết
- **Việc 3.1 — Test Cô Lập Khối 1 (`Sensor` → `MIPI CSI-2` → `bcm2835-unicam` `/dev/video0`):**
  - Dùng `media-ctl` đồng bộ độ phân giải đầu ra trên pad của Sensor khớp với định dạng thu trên `/dev/video0`.
  - Dùng `v4l2-ctl --stream-mmap` hút trực tiếp 150 khung ảnh Raw Bayer từ `/dev/video0` để kiểm tra băng thông cáp MIPI CSI-2 và ngắt DMA.
- **Việc 3.2 — Test Cô Lập Khối 2 (`bcm2835-isp` + Vòng lặp `libcamera IPA 3A`):**
  - Chạy tiện ích kiểm thử `rpicam-still` / `rpicam-vid` (hoặc `cam`) chụp thử 1 bức ảnh `.jpg` đã qua ISP xử lý màu để kiểm tra chất lượng thấu kính, độ nét và cân bằng trắng.
- **Việc 3.3 — Test Cô Lập Khối 3 (`bcm2835-codec` `/dev/video11` — Bộ nén cứng H.264):**
  - Dùng `gst-inspect-1.0 v4l2h264enc` xác nhận GStreamer đã nhận diện `/dev/video11` thành phần tử `v4l2h264enc`, chạy thử nén 100 khung hình giả lập vào `fakesink` để kiểm tra firmware VPU (`gpu_mem=128`).

#### 🧪 Bước Test Công Đoạn 3 (Test Gate 3 — Nghiệm thu Dòng Chảy Phần Cứng)
```bash
# Test 3A - Bắt thử 150 frames Raw trực tiếp tại cổng CSI-2 unicam (/dev/video0):
# (Ví dụ với IMX219 ở chế độ 1640x1232 10-bit Bayer; với OV5647 đổi thành SGBRG10_1X10/1296x972)
media-ctl -d /dev/media0 --set-v4l2 '"imx219 10-0010":0[fmt:SRGGB10_1X10/1640x1232]'
v4l2-ctl -d /dev/video0 --set-fmt-video=width=1640,height=1232,pixelformat=pRAA --stream-mmap=4 --stream-count=150

# Test 3B - Kiểm tra chuỗi đầy đủ Sensor -> unicam -> bcm2835-isp -> IPA 3A xuất ảnh JPEG sạch:
rpicam-jpeg -o /tmp/test_isp_3a.jpg -t 2000 --width 1280 --height 720

# Test 3C - Kiểm tra riêng chip nén H.264 cứng (/dev/video11) qua GStreamer:
gst-launch-1.0 videotestsrc num-buffers=150 ! video/x-raw,format=NV12,width=1280,height=720,framerate=30/1 ! v4l2h264enc ! fakesink -v
```
- **Tiêu chí qua cổng (Pass Criteria):**
  - [ ] Lệnh `v4l2-ctl --stream-mmap` chạy mượt in ra liên tục `<<<< 30.00 fps`, không bị treo chờ ngắt và `dmesg` không báo lỗi CRC trên đường truyền MIPI CSI-2. *(Nếu báo `VIDIOC_STREAMON returned -1 (Broken pipe)` là do độ phân giải đặt ở `media-ctl` và `v4l2-ctl` chưa khớp nhau!).*
  - [ ] File `/tmp/test_isp_3a.jpg` mở ra sáng rõ, màu sắc tự nhiên (chứng minh `bcm2835-isp` và thuật toán `3A` hoạt động chuẩn).
  - [ ] Lệnh `v4l2h264enc` hoàn tất 150 buffers không báo lỗi thiếu bộ nhớ GPU.

---

### 🔹 CÔNG ĐOẠN 4: Lập Trình C Thuần `Direct V4L2 Capture Engine` (`02_v4l2_raw_unicam.c`)

**Mục tiêu:** Tự tay hiện thực hóa nhánh bên trái của sơ đồ (`Application → open · ioctl · mmap/expbuf · poll → /dev/video0 → V4L2 core ↔ videobuf2`) bằng ngôn ngữ C thuần không qua bất kỳ thư viện đa phương tiện nào.

#### Các đầu việc chi tiết
- **Việc 4.1 — Khởi tạo & Đàm phán định dạng trực tiếp với `unicam`:**
  - Mở `/dev/video0` với cờ `O_RDWR | O_NONBLOCK` và mở `/dev/v4l-subdev0` để điều khiển trực tiếp thanh ghi cảm biến (`V4L2_CID_EXPOSURE`, `V4L2_CID_ANALOGUE_GAIN`).
  - Gọi `VIDIOC_S_FMT` khóa định dạng Raw Bayer của cảm biến và kiểm tra lại kích thước `sizeimage`, `bytesperline` mà Kernel trả về.
- **Việc 4.2 — Quản lý hàng đợi bộ nhớ `videobuf2` (`MMAP` & `DMABUF`):**
  - Gọi `VIDIOC_REQBUFS` cấp phát 4 vùng đệm trong CMA RAM.
  - Cài đặt tùy chọn dòng lệnh `--mode=mmap` (`VIDIOC_QUERYBUF` + `mmap()`) và `--mode=dmabuf` (`VIDIOC_EXPBUF` trích xuất `dmabuf_fd`) để hiểu rõ cơ chế Zero-Copy từ gốc System Call.
- **Việc 4.3 — Vòng lặp thu hình Event-Driven & Giải mã Bayer cơ bản:**
  - Nạp 4 buffer trống vào driver (`VIDIOC_QBUF`), bật `VIDIOC_STREAMON`, dùng `poll()` chờ khung hình mới với `0% CPU` khi ngủ, rút frame bằng `VIDIOC_DQBUF`, tính chính xác khoảng cách thời gian giữa các frame (`struct timeval timestamp`) rồi trả lại bằng `VIDIOC_QBUF`.
  - Viết hàm C ~30 dòng nội suy nhanh mảng điểm ảnh Bayer (`RGGB`/`GBRG`) ra tệp ảnh màu `.ppm` để xem trực tiếp kết quả.

#### 🧪 Bước Test Công Đoạn 4 (Test Gate 4 — Nghiệm thu Code C V4L2 Thuần)
```bash
# Biên dịch với cờ cảnh báo nghiêm ngặt và chạy thu thử 300 khung hình:
gcc -Wall -Wextra -Werror -O2 src/02_v4l2_raw_unicam.c -o build/v4l2_raw_unicam
./build/v4l2_raw_unicam --frames 300 --gain 64 --exposure 800 --save-ppm /tmp/raw_sensor.ppm

# Soi trực tiếp chuỗi System Calls bằng strace để xác minh không có lỗi ngầm:
strace -e trace=openat,ioctl,mmap,munmap,poll ./build/v4l2_raw_unicam --frames 10
```
- **Tiêu chí qua cổng (Pass Criteria):**
  - [ ] Thu đủ 300/300 frames ở tốc độ ổn định, không rớt frame, kết thúc chương trình giải phóng sạch `munmap()` / `close(dmabuf_fd)` và `VIDIOC_STREAMOFF`.
  - [ ] Thay đổi tham số `--exposure 100` so với `--exposure 1000` thấy bức ảnh `/tmp/raw_sensor.ppm` tối/sáng khác hẳn nhau (chứng minh bạn đã điều khiển thẳng thanh ghi I2C của cảm biến từ code C!).

---

### 🔹 CÔNG ĐOẠN 5: Lập Trình C++ `libcamera` — Điều Khiển `bcm2835-isp` Đa Luồng & Vòng Lặp `IPA 3A`

**Mục tiêu:** Tự tay hiện thực hóa nhánh bên phải của sơ đồ (`Application → libcamera → /dev/mediaN + /dev/video13..16`) để khai thác phần cứng ISP tách 2 luồng ảnh đồng thời và làm chủ thông số `3A`.

#### Các đầu việc chi tiết
- **Việc 5.1 — Thiết lập cấu hình Dual-Stream trên `bcm2835-isp` (`03_libcamera_dual_3a.cpp`):**
  - Dùng `CameraManager` lấy đối tượng Camera CSI, gọi `generateConfiguration({ StreamRole::VideoRecording, StreamRole::Viewfinder })`:
    - **Luồng 0 (Hi-Res):** `1280x720`, định dạng `NV12` (sẵn sàng cho bộ nén cứng H.264).
    - **Luồng 1 (Lo-Res):** `320x240`, định dạng `YUV420` (được phần cứng `bcm2835-isp` tự thu nhỏ sẵn trên DMA với 0% tải CPU!).
- **Việc 5.2 — Vòng đời `FrameBufferAllocator` & `Request` Queue:**
  - Lấy File Descriptor `dmabuf_fd` của từng vùng đệm do `libcamera` cấp phát, gắn vào tập các đối tượng `Request` và quay vòng tái sử dụng (`request->reuse(Request::ReuseBuffers)`) bên trong callback `requestCompleted`.
- **Việc 5.3 — Khai thác & Điều khiển Thuật toán `IPA · 3A`:**
  - Ở mỗi khung hình hoàn tất, trích xuất `request->metadata()` để đọc thời gian phơi sáng (`ExposureTime` µs), độ khuếch đại (`AnalogueGain`), độ sáng môi trường (`Lux`) và hệ số cân bằng trắng (`ColourGains` Red/Blue).
  - Bổ sung cơ chế nạp `ControlList` vào `Request` để khóa/mở `AeEnable`, `AwbEnable` hoặc bù sáng `ExposureValue` động trong lúc đang chạy.

#### 🧪 Bước Test Công Đoạn 5 (Test Gate 5 — Nghiệm thu Dual-Stream ISP & Phản hồi 3A)
```bash
# Chạy chương trình đo kiểm đồng thời 2 luồng ISP + in thông số 3A mỗi 30 frames:
./build/libcamera_dual_3a --duration 20
```
- **Tiêu chí qua cổng (Pass Criteria):**
  - [ ] Cả 2 luồng (`1280x720` và `320x240`) đồng thời trả về đủ `30.0 FPS`, tổng tải CPU của tiến trình trên Pi 3B+ **< 8%**.
  - [ ] **Bài test phản ứng `3A`:** Đang chạy lấy bàn tay che gần ống kính → quan sát trên Terminal giá trị `ExposureTime` tự động tăng vọt lên tới `~33000 µs` và `AnalogueGain` tăng từ `1.0x` lên `8.0x`; bỏ tay ra hướng về bóng đèn → `ExposureTime` lập tức giảm xuống `< 2000 µs` mượt mà!

---

### 🔹 CÔNG ĐOẠN 6: Ghép Nối `GStreamer` Zero-Copy Với Khối Nén Cứng H.264 (`/dev/video11`)

**Mục tiêu:** Nối luồng ảnh `NV12 720p@30fps` từ `libcamera` sang khối phần cứng `bcm2835-codec` (`v4l2h264enc`) theo chuẩn **Zero-Copy (`dma-buf`)** để vừa phát trực tiếp qua Wi-Fi về Laptop độ trễ cực thấp, vừa ghi tệp `.mp4` chuẩn.

#### Các đầu việc chi tiết
- **Việc 6.1 — Tối ưu hóa tham số cho bộ nén phần cứng `v4l2h264enc` trên Pi 3B+:**
  - Cấu hình `video_bitrate=2500000` (2.5 Mbps — sắc nét ở 720p mà nhẹ băng thông Wi-Fi 2.4GHz của Pi 3B+), `h264_i_frame_period=30` (mỗi 1 giây chèn 1 khung IDR để Laptop mở xem giữa chừng lên hình ngay lập tức) và `h264_profile=4` (High Profile).
- **Việc 6.2 — Thiết kế đồ thị GStreamer 2 nhánh (`tee` + `queue` chống Deadlock):**
  - **Nhánh 1 (Wi-Fi RTP/UDP Live Stream):** `queue max-size-buffers=2 leaky=downstream` → `rtph264pay config-interval=1 pt=96` → `udpsink host=<IP_LAPTOP> port=5000 sync=false`.
  - **Nhánh 2 (Ghi Hộp đen Cuốn chiếu):** `queue` → `h264parse` → `splitmuxsink location=/tmp/cam_segment_%03d.mp4 max-size-time=60000000000` (tự cắt file `.mp4` mới mỗi 60 giây không mất một khung hình nào!).
- **Việc 6.3 — Viết script `04_laptop_viewer.sh` chạy trên máy tính của bạn để thu và hiển thị luồng RTP H.264.**

#### 🧪 Bước Test Công Đoạn 6 (Test Gate 6 — Nghiệm thu Streaming & Ghi Hình Phần Cứng)
```bash
# 1. Trên Laptop (IP ví dụ 192.168.1.10), mở cửa sổ đón luồng độ trễ thấp:
gst-launch-1.0 udpsrc port=5000 caps="application/x-rtp,media=video,clock-rate=90000,encoding-name=H264,payload=96" ! \
  rtph264depay ! h264parse ! avdec_h264 ! videoconvert ! autovideosink sync=false

# 2. Trên Raspberry Pi 3B+, phát đồng thời lên Laptop và ghi file MP4 bằng phần cứng /dev/video11:
gst-launch-1.0 -e libcamerasrc ! video/x-raw,format=NV12,width=1280,height=720,framerate=30/1 ! \
  v4l2h264enc extra-controls="controls,video_bitrate=2500000,h264_i_frame_period=30" ! \
  video/x-h264,level=(string)4 ! h264parse ! tee name=t \
    t. ! queue max-size-buffers=2 leaky=downstream ! rtph264pay config-interval=1 pt=96 ! udpsink host=192.168.1.10 port=5000 sync=false \
    t. ! queue ! mp4mux ! filesink location=/tmp/test_hw_rec.mp4
```
- **Tiêu chí qua cổng (Pass Criteria):**
  - [ ] Cửa sổ trên Laptop lên hình `720p@30fps` sắc nét; đặt đồng hồ bấm giờ trước Camera thấy độ trễ truyền qua Wi-Fi **< 80 ms**.
  - [ ] Mở tab SSH thứ 2 trên Pi 3B+ gõ `top`: tổng CPU tiêu thụ của `gst-launch-1.0` chỉ nằm ở mức **12% – 18%**!
  - [ ] Nhấn `Ctrl+C` (nhờ cờ `-e` gửi sự kiện `EOS`), kiểm tra file `/tmp/test_hw_rec.mp4` bằng `gst-discoverer-1.0` báo đầy đủ thời lượng và tua xem mượt mà.

---

### 🔹 CÔNG ĐOẠN 7: Tích Hợp Ứng Dụng `RPi3-SmartCam`, Đo Benchmark & Đóng Gói Sản Phẩm (`systemd` + Yocto Recipe)

**Mục tiêu:** Đóng gói toàn bộ thành quả thành một ứng dụng Embedded C++ tự động hoàn toàn, có bảng số liệu Benchmark thực nghiệm và tự khởi chạy như một thiết bị thương mại khi cắm nguồn.

#### Các đầu việc chi tiết
- **Việc 7.1 — Thiết kế kiến trúc tách Module C++17 (`src/04_smartcam/*.hpp` + `*.cpp`):**
  - Phân tích độ biến thiên độ sáng (Luma `Y` plane) trên luồng phụ `320x240` (chỉ duyệt `320 × 240 = 76.800` byte mỗi vài frame → tốn `< 1.5% CPU`).
  - Bình thường hệ thống luôn stream nhẹ về Laptop; ngay khi phát hiện có người/vật thể di chuyển qua vùng giám sát, ứng dụng tự động kích hoạt nhánh lưu clip sự kiện `event_<timestamp>.mp4` trong 15 giây kèm ghi log thông số `3A` & nhiệt độ CPU.
- **Việc 7.2 — Thực hiện phép đo Benchmark đối chứng (Lưu vào `docs/rpi3_benchmark_notes.md`):**
  - Đo và lập bảng so sánh thực tế trên chính chiếc Pi 3B+ của bạn giữa:
    1. **Kiến trúc Tối ưu (`DMA-BUF Zero-Copy` + Hardware ISP Scale + `v4l2h264enc`)**
    2. **Kiến trúc Truyền thống (`CPU memcpy` + Software Scale + Software `x264enc`)**
    theo 4 chỉ số: `% CPU`, `FPS thực tế đạt được`, `Nhiệt độ SoC (°C)` và `Lượng RAM tiêu thụ (MB)`.
- **Việc 7.3 — Đóng gói Dịch vụ `systemd` & Yocto Recipe (`rpi3-smartcam_1.0.bb`):**
  - Tạo file `/etc/systemd/system/rpi3-smartcam.service` (`After=network-online.target`, `Restart=always`, `RestartSec=3`, xử lý `SIGTERM` gửi `EOS` đóng file `.mp4` trước khi thoát).
  - Đưa recipe `rpi3-smartcam_1.0.bb` (`inherit cmake systemd`) vào layer Yocto riêng để build trực tiếp ra file ảnh thẻ nhớ hoàn chỉnh (`bitbake rpi3-smartcam` — chỉ build riêng gói mới, không build lại từ đầu!).

#### 🧪 Bước Test Công Đoạn 7 (Test Gate 7 — Burn-in Stress Test Nghiệm Thu Cuối)
```bash
# 1. Kích hoạt service và theo dõi trạng thái khởi động tự động:
sudo systemctl enable --now rpi3-smartcam.service
sudo journalctl -u rpi3-smartcam.service -f

# 2. Theo dõi định kỳ mỗi 5 phút trong suốt 1 giờ chạy liên tục (Burn-in Test):
watch -n 10 "grep -E 'MemAvailable|CmaFree' /proc/meminfo; cat /sys/class/thermal/thermal_zone0/temp"
```
- **Tiêu chí hoàn thành toàn bộ Dự án (Final Sign-off Checklist):**
  - [ ] **Burn-in 60 phút liên tục:** Giá trị `CmaFree` và `MemAvailable` giữ phẳng ổn định (chứng minh **0% Memory Leak / 0% DMA-BUF Leak**).
  - [ ] **Nhiệt độ & Nguồn ổn định:** Nhiệt độ SoC BCM2837 giữ dưới `68°C`, kiểm tra `vcgencmd get_throttled` trả về đúng `throttled=0x0`.
  - [ ] **Khởi động tự hành (Cold-Boot Test):** Rút nguồn Pi 3B+, cắm lại → trong vòng `< 20 giây` Laptop tự động nhận lại luồng hình ảnh Camera mà không cần gõ bất kỳ lệnh tay nào!
