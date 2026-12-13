# 📘 Tài Liệu Tổng Hợp, Đối Chiếu Năng Lực & Phân Tích Chuyên Sâu Embedded Linux

> **Vai trò biên soạn:** Senior Embedded Linux Engineer & Technical Mentor  
> **Nguồn dữ liệu tổng hợp:**  
> 1. Biên bản đánh giá năng lực kỹ thuật `mettingnote.md` (Audit giữa Mentor/Auditor **Kho** và 3 kỹ sư nhúng **Dai**, **Minh**, **Hieu**).  
> 2. Khóa học video thực chiến **YouTube Playlist `EMB_LINUX`** (`https://youtube.com/playlist?list=PLLDiRucUFrdj5HjxdfjU2SHo50q3sMjCn` — gồm **41 video / 21 buổi học**, tổng thời lượng **~43.5 giờ**, thực hành trên **Ubuntu 22.04 WSL2** và board **Raspberry Pi Zero W - Broadcom BCM2835**).  
> **Mục tiêu tài liệu:** Phân tích tận gốc khoảng trống năng lực giữa *"biết dùng cấu hình/driver có sẵn trong dự án"* và *"làm chủ kiến trúc hệ thống từ phần cứng → Bootloader → Kernel/Driver → Network/USB Stack → User Space"*, đồng thời cung cấp bộ tài liệu tham chiếu kỹ thuật toàn diện và lộ trình Hands-on Labs nghiệm thu thực tế.

---

## 📑 Mục Lục Tổng Thể

- [0. Chuẩn Hóa Thuật Ngữ Speech-to-Text (STT) & Bối Cảnh Đánh Giá](#0-chuẩn-hóa-thuật-ngữ-speech-to-text-stt--bối-cảnh-đánh-giá)
- [PHẦN 1: Phân Tích Chuyên Sâu Biên Bản Audit (`mettingnote.md`) Theo 7 Mảng Cốt Lõi](#phần-1-phân-tích-chuyên-sâu-biên-bản-audit-mettingnotemd-theo-7-mảng-cốt-lõi)
  - [1.0. Hồ sơ năng lực hiện tại của 3 kỹ sư được Audit](#10-hồ-sơ-năng-lực-hiện-tại-của-3-kỹ-sư-được-audit)
  - [1.1. Mảng 1: Linux Architecture & Boot Process](#11-mảng-1-linux-architecture--boot-process)
  - [1.2. Mảng 2: Yocto Project & BitBake Build System](#12-mảng-2-yocto-project--bitbake-build-system)
  - [1.3. Mảng 3: Device Driver & Device Tree](#13-mảng-3-device-driver--device-tree)
  - [1.4. Mảng 4: Wi-Fi / Bluetooth & Network Stack](#14-mảng-4-wi-fi--bluetooth--network-stack)
  - [1.5. Mảng 5: Process, Thread & IPC](#15-mảng-5-process-thread--ipc)
  - [1.6. Mảng 6: USB Driver & Testing Tools](#16-mảng-6-usb-driver--testing-tools)
  - [1.7. Mảng 7: Bảo Mật Hệ Thống & Secure Boot](#17-mảng-7-bảo-mật-hệ-thống--secure-boot)
- [PHẦN 2: Phân Tích Cấu Trúc & Nội Dung Chi Tiết 41 Video Trong YouTube Playlist (`EMB_LINUX`)](#phần-2-phân-tích-cấu-trúc--nội-dung-chi-tiết-41-video-trong-youtube-playlist-emb_linux)
  - [2.1. Tổng quan cấu trúc Series & Nền tảng phần cứng thực hành](#21-tổng-quan-cấu-trúc-series--nền-tảng-phần-cứng-thực-hành)
  - [2.2. Bảng danh mục đầy đủ 41/41 Video trong Playlist](#22-bảng-danh-mục-đầy-đủ-4141-video-trong-playlist)
  - [2.3. Phân tích chi tiết các đầu mục kiến thức theo từng Buổi / Nhóm bài giảng (Buổi 1 → Buổi 21)](#23-phân-tích-chi-tiết-các-đầu-mục-kiến-thức-theo-từng-buổi--nhóm-bài-giảng-buổi-1--buổi-21)
- [PHẦN 3: Bảng Mapping Tổng Quan (`Meeting Note` ↔ `YouTube Playlist` ↔ `Kiến Thức Bổ Sung`)](#phần-3-bảng-mapping-tổng-quan-meeting-note--youtube-playlist--kiến-thức-bổ-sung)
- [PHẦN 4: Danh Mục Liệt Kê Kiến Thức Chi Tiết (Detailed Knowledge Checklist & Breakdown)](#phần-4-danh-mục-liệt-kê-kiến-thức-chi-tiết-detailed-knowledge-checklist--breakdown)
- [PHẦN 5: Tài Liệu Phân Tích Kỹ Thuật Chuyên Sâu Theo Từng Chuyên Đề (Deep-Dive Reference)](#phần-5-tài-liệu-phân-tích-kỹ-thuật-chuyên-sâu-theo-từng-chuyên-đề-deep-dive-reference)
- [PHẦN 6: Lộ Trình Thực Hành Thực Chiến (Hands-on Labs) Bám Sát Follow-up Tasks](#phần-6-lộ-trình-thực-hành-thực-chiến-hands-on-labs-bám-sát-follow-up-tasks)

---

## 0. Chuẩn Hóa Thuật Ngữ Speech-to-Text (STT) & Bối Cảnh Đánh Giá

Trong quá trình xử lý biên bản ghi âm tự động `mettingnote.md` và tiêu đề các video trong Playlist, các lỗi nhận diện giọng nói / chính tả kỹ thuật đã được rà soát và hiệu chỉnh chuẩn xác như sau:

| Thuật ngữ gốc (STT / Typo) | Thuật ngữ chuẩn Embedded Linux | Giải thích ngữ cảnh kỹ thuật |
| :--- | :--- | :--- |
| `"Rockto"` | **`Yocto` (`Yocto Project`)** | Framework công nghiệp xây dựng bản phân phối Embedded Linux tùy chỉnh (gồm Poky, BitBake, OpenEmbedded-Core, Layers, Recipes). |
| `"menuconfig"` | **`make menuconfig` (`Kconfig`)** | Giao diện cấu hình tính năng/driver của Linux Kernel, U-Boot hoặc BusyBox dựa trên hệ thống `Kconfig`, xuất ra file `.config`. |
| `"BL1, BL2 hoặc BL31"` | **TF-A (`ARM Trusted Firmware-A`: `BL1`, `BL2`, `BL31`)** | Các giai đoạn Bootloader bảo mật chuẩn ARMv8-A TrustZone trước khi chuyển quyền cho `BL33` (`U-Boot Proper`). |
| `"SPL"` | **`U-Boot SPL` (`Secondary Program Loader`)** | Bootloader giai đoạn đầu siêu gọn chạy trong Internal SRAM để khởi tạo DDR Controller trước khi nạp U-Boot đầy đủ vào DRAM. |
| `"VFS"` | **`VFS` (`Virtual File System`)** | Lớp trừu tượng hóa hệ thống tập tin trong Linux Kernel, thống nhất giao diện System Call (`open`/`read`/`write`/`ioctl`) cho mọi filesystem và device driver. |
| `"associate và authentication"` | **IEEE 802.11 `Authentication` & `Association`** | Hai bước trao đổi Management Frames cốt lõi ở tầng MAC 802.11 khi Wi-Fi Station kết nối vào Access Point trước bước 4-Way Handshake (EAPOL). |
| `"Shemaphores"` *(Playlist)* | **`Semaphores` (`POSIX / System V Semaphore`)** | Cơ chế đồng bộ hóa nguyên tử dựa trên biến đếm giữa các Process hoặc Thread. |
| `"GPIO_Subsystem_Descriptor_Base"` *(Playlist)* | **Descriptor-based GPIO Interface (`gpiod_*`)** | Chuẩn điều khiển GPIO hiện đại trong Linux Kernel thông qua `struct gpio_desc *` liên kết trực tiếp với Device Tree (`<linux/gpio/consumer.h>`). |

---

# PHẦN 1: Phân Tích Chuyên Sâu Biên Bản Audit (`mettingnote.md`) Theo 7 Mảng Cốt Lõi

## 1.0. Hồ Sơ Năng Lực Hiện Tại Của 3 Kỹ Sư Được Audit

> [!IMPORTANT]
> **Nhận định cốt lõi từ góc nhìn Technical Mentor:** Cả ba kỹ sư (**Dai**, **Minh**, **Hieu**) đều đã tham gia vận hành dự án thực tế (Automotive Infotainment — CarPlay/Android Auto, Wireless Wi-Fi/BT/GNSS, giao tiếp ngoại vi USB/SPI) và thực hiện được các thao tác tích hợp ở mức **System Integrator / Application User**. Tuy nhiên, cả nhóm đang mắc chung một **"bẫy kinh nghiệm dự án"**: quen dùng BSP, driver, script build toàn cục và thư viện có sẵn từ hãng SoC/khách hàng, dẫn đến **hổng kiến thức nền tảng khi cần tự viết driver từ thanh ghi phần cứng, tối ưu vòng lặp build đơn lẻ, tự viết công cụ kiểm thử hệ thống hoặc chẩn đoán lỗi ở tầng gói tin giao thức**.

| Kỹ sư | Phạm vi phụ trách thực tế | Điểm mạnh đã thể hiện | Điểm yếu & Khoảng trống cốt lõi cần khắc phục |
| :--- | :--- | :--- | :--- |
| **Dai** | Chuỗi khởi động, Yocto layer/recipe, tích hợp Bluetooth (UART + GPIO) | Trình bày mạch lạc chuỗi boot, vai trò U-Boot, cấu trúc Yocto (layer/recipe), phân biệt build-in vs module và giao tiếp vật lý của Bluetooth. | Chưa từng can thiệp/sửa mã nguồn hoặc thêm module vào U-Boot; chưa tự viết trọn vẹn một Device Driver từ phần cứng đến VFS; chưa vạch rõ ranh giới xử lý dữ liệu bên trong Linux Bluetooth Stack; chưa nắm sâu chuỗi xác thực Secure Boot. |
| **Minh** | Dự án CarPlay & Android Auto, phụ trách module Wi-Fi (SDIO) và GNSS | Hiểu kiến trúc 3 tầng của Linux, chuỗi boot, cấu trúc Yocto/BitBake (`.bb`, `.bbappend`, `local.conf`), nắm rõ sự phân tách vật lý Wi-Fi (SDIO) – Bluetooth (UART) – GNSS trên combo module. | Phụ thuộc build full Yocto image, chưa tự cấu hình và cross-compile Kernel độc lập; chưa nắm sâu User Space, VFS, quản lý Process; chưa từng dùng `Wireshark` bắt và phân tích bản tin 802.11 Authentication/Association để tìm nguyên nhân gốc khi lỗi kết nối Wi-Fi. |
| **Hieu** | Phụ trách ngoại vi USB (USB Device) và giao tiếp SPI | Nắm được các tầng boot (`SPL`, `BL31`), biết bật SPI/USB driver dạng module, chỉnh sửa Device Tree (`reg`, `clocks`), phân biệt đúng bộ nhớ Process vs Thread trên lý thuyết. | Dừng ở việc bật driver có sẵn qua config + Device Tree, chưa tự viết SPI Driver hoàn chỉnh (`probe`, `spi_driver`, đăng ký & xử lý Interrupt); chưa hiểu sâu USB Host vs Device Enumeration & Mount thủ công; chưa tự viết System Testing Tool bằng System Calls; chưa code thực tế bài toán IPC / Producer-Consumer (UART full-duplex); chưa tìm hiểu sâu Secure Boot. |

---

## 1.1. Mảng 1: Linux Architecture & Boot Process

### 1. Kiến thức & thao tác đã có trong dự án
- **Phân tách kiến trúc 3 tầng (Minh):** Nhận diện đúng hệ thống Embedded Linux gồm **Hardware**, **Kernel Space** (quản lý bộ nhớ, điều phối tiến trình, quản lý device drivers và điều khiển phần cứng) và **User Space** (nơi thực thi các ứng dụng người dùng và dịch vụ hệ thống).
- **Nắm chuỗi khởi động đa giai đoạn trên SoC ARM (Dai, Minh, Hieu):**
  - Mô tả được luồng khởi chạy tuần tự: **BootROM** (khởi tạo phần cứng tối thiểu trong chip) $\rightarrow$ các tầng Bootloader trung gian như **SPL (Secondary Program Loader)** hoặc **BL1, BL2, BL31 (ARM Trusted Firmware)** kèm các gói firmware đặc thù của nền tảng $\rightarrow$ **U-Boot** nạp **Linux Kernel** và **Device Tree (`.dtb`)** vào RAM $\rightarrow$ **Kernel** khởi tạo các subsystem, nạp device drivers, khởi chạy tiến trình đầu tiên và hệ thống dịch vụ.
- **Biên dịch hệ thống thông qua Yocto (Minh, Dai):** Đã thực hiện build OS image hoàn chỉnh chứa đầy đủ bootloader, kernel và rootfs bằng công cụ Yocto trong dự án.

### 2. Khoảng trống kiến thức (Knowledge Gaps) & Điểm yếu kỹ thuật
- **Thiếu kỹ năng cấu hình và biên dịch Linux Kernel độc lập (Standalone Kernel Build):** Minh chỉ quen gọi Yocto để build cả image lớn; chưa thực hành tự cấu hình Kernel bằng `make menuconfig` hoặc sửa trực tiếp các file cấu hình (`defconfig` / `.config` / config fragments `.cfg`) và dùng các lệnh `make` độc lập (`Image`/`zImage`, `modules`, `dtbs`) để chỉ biên dịch lại riêng phần Kernel khi có thay đổi nhỏ.
- **Chưa từng can thiệp vào tầng Bootloader U-Boot (Dai):** Dù mô tả được vai trò của U-Boot trên lý thuyết nhưng chưa từng đọc sửa mã nguồn U-Boot, chưa thử thêm mới một module/driver hay custom command vào U-Boot.
- **Mờ nhạt về cơ chế nội tại giữa User Space – VFS – Kernel Space (Minh):** Chưa giải thích được chi tiết kiến trúc **Virtual File System (VFS)** đóng vai trò cầu nối từ User Space xuống Device Driver như thế nào, cũng như cơ chế khởi tạo và quản lý tiến trình ở tầng hệ điều hành.
- **Chưa nắm rõ tính tùy biến của kiến trúc Boot & Firmware theo từng SoC (Hieu):** Chưa tìm hiểu sâu mối liên hệ giữa firmware khởi động (PMU/DDR/ATF firmware), cấu hình Kernel chuyên sâu và việc không tồn tại một chuỗi boot cứng nhắc duy nhất cho mọi dòng chip.

### 3. Danh sách yêu cầu từ Follow-up tasks
- Phục vụ trực tiếp nền tảng cho task **Bổ Sung Thực Hành Device Driver (Kho)** (đòi hỏi cấu hình/build kernel module, kết nối qua VFS lên User Space) và task **Ôn Tập Process Và IPC / Thực Hành Công Cụ Kiểm Thử Linux (Hieu)** (làm việc trực tiếp với VFS và User Space System Calls).

---

## 1.2. Mảng 2: Yocto Project & BitBake Build System

### 1. Kiến thức & thao tác đã có trong dự án
- **Hiểu mô hình tổ chức của Yocto Project (Minh, Dai):** Nắm được Yocto gồm **Metadata**, **Layers (`meta-*`)** và **Recipes**; biết cách tùy biến bản build cho dự án bằng cách tích hợp thêm layer và recipe phục vụ phần cứng hoặc tính năng mới (ví dụ thêm gói/layer hỗ trợ Bluetooth).
- **Nắm vai trò của BitBake và phân biệt `.bb` vs `.bbappend` (Minh, Dai):**
  - Hiểu **BitBake** là build engine đọc metadata trong recipe để tự động hóa chuỗi tác vụ: tải mã nguồn (fetch), cấu hình (configure), biên dịch (compile) và đóng gói (package).
  - Phân biệt chính xác file **`.bb`** (recipe gốc định nghĩa cách build một package) và file **`.bbappend`** (file mở rộng dùng để ghi đè biến, chèn bản vá `.patch` hoặc bổ sung cấu hình mà không được phép sửa trực tiếp file `.bb` gốc của hãng/cộng đồng).
- **Nhận diện file cấu hình Distribution & Image (Dai, Minh):** Xác định được `conf/local.conf` và các file cấu hình distribution là nơi thiết lập loại board (`MACHINE`), tính năng bản phân phối (`DISTRO_FEATURES` / `IMAGE_FEATURES`), danh sách gói cài đặt thêm và các tham số điều khiển quá trình build.

### 2. Khoảng trống kiến thức (Knowledge Gaps) & Điểm yếu kỹ thuật
- **Thói quen build lại toàn bộ Image gây lãng phí thời gian nghiêm trọng (Dai, Minh):** Khi chỉ sửa vài dòng trong Linux Kernel hoặc chỉnh một recipe đơn lẻ, học viên vẫn chạy lệnh build lại toàn bộ Yocto image thay vì sử dụng các lệnh BitBake mục tiêu (`bitbake virtual/kernel`, `bitbake <recipe-name>`, `bitbake -c compile -f`, `devtool`) để biên dịch riêng đúng thành phần đó rồi nạp nhanh lên board kiểm thử.
- **Chưa hoàn toàn làm chủ hệ thống file cấu hình phân lớp của Yocto:** Còn lúng túng khi phân định rạch ròi phạm vi trách nhiệm giữa cấu hình cục bộ của lập trình viên (`build/conf/local.conf`, `bblayers.conf`) với cấu hình phần cứng (`conf/machine/*.conf`), chính sách hệ thống (`conf/distro/*.conf`) và định nghĩa gói trong Image Recipe (`recipes-core/images/*.bb`).

### 3. Danh sách yêu cầu từ Follow-up tasks
- Áp dụng trực tiếp quy trình build độc lập Kernel/Module/Recipe vào các bài thực hành **Bổ Sung Thực Hành Device Driver (Kho)**, **Làm Rõ Cơ Chế SPI Driver (Hieu)** và đóng gói công cụ trong **Thực Hành Công Cụ Kiểm Thử Linux (Hieu)**.

---

## 1.3. Mảng 3: Device Driver & Device Tree

### 1. Kiến thức & thao tác đã có trong dự án
- **Nhận diện đặc thù từng loại ngoại vi và cơ chế tích hợp (Dai, Minh, Hieu):**
  - Hiểu mỗi driver (GPIO, I2C, SPI, Wi-Fi, Bluetooth, USB) gắn với một chuẩn giao tiếp vật lý khác nhau và đóng vai trò cung cấp API/interface cho subsystem hoặc ứng dụng tầng trên.
  - Phân biệt được driver **Build-in (`=y`)** (tích hợp thẳng vào file ảnh Kernel lúc khởi động, như phần Bluetooth trong dự án của Dai) và **Loadable Kernel Module (`=m`, file `.ko`)** (nạp động khi cần, như các module Wi-Fi của Minh và SPI driver của Hieu).
- **Thao tác cấu hình Device Tree & bật Controller có sẵn (Hieu):** Đã thực hiện quy trình tích hợp SPI trong dự án gồm: bật SPI Controller trong cấu hình Kernel, thêm node thiết bị vào Device Tree, khai báo xung nhịp (`clocks`) và địa chỉ (`reg`), sau đó build và nạp lên board.
- **Khái niệm cơ bản về Interrupt trong Driver (Hieu):** Biết rằng để bắt sự kiện ngắt SPI thì trong driver phải viết một hàm xử lý ngắt (Interrupt Handler / Callback) và đăng ký nó thông qua cấu trúc/hàm của Kernel.

### 2. Khoảng trống kiến thức (Knowledge Gaps) & Điểm yếu kỹ thuật
- **Khoảng trống lớn nhất toàn buổi Audit — Nhầm lẫn giữa *"Bật/Dùng Driver có sẵn"* và *"Phát triển Device Driver thực thụ"* (Dai, Minh, Hieu):**
  - Cả 3 học viên chủ yếu chỉ bật cờ `CONFIG_*` của các driver đã được cộng đồng/hãng SoC viết sẵn, chỉnh sửa Device Tree cho khớp chân rồi viết ứng dụng User Space gọi xuống.
  - **Chưa từng tự tay viết một Driver hoàn chỉnh từ con số 0** xuyên suốt từ thanh ghi/bus phần cứng $\rightarrow$ đăng ký với Kernel Bus/Subsystem $\rightarrow$ tạo VFS Character Device (`/dev/*`) $\rightarrow$ viết ứng dụng kiểm thử.
- **Thiếu hụt kiến thức triển khai vòng đời Driver (`Driver Lifecycle`) và `file_operations`:** Chưa thực hành viết đầy đủ cấu trúc khai báo thiết bị/driver (`platform_driver`, `spi_driver`, `i2c_driver`), bảng matching Device Tree (`of_device_id`), hàm khởi tạo thiết bị **`probe()`**, hàm dọn dẹp **`remove()`**, và bảng thao tác file **`struct file_operations`** (`open`, `read`, `write`, `unlocked_ioctl`, `release`).
- **Chưa kết nối được quy trình Khai báo Ngắt Device Tree $\leftrightarrow$ Khởi tạo trong `probe()` (Hieu):** Hieu biết phải có hàm callback ngắt nhưng chưa nắm rõ toàn bộ chuỗi liên kết: khai báo `interrupt-parent` & `interrupts` trong Device Tree $\rightarrow$ hàm `probe()` trích xuất số IRQ (`spi->irq` / `platform_get_irq` / `gpiod_to_irq`) $\rightarrow$ cấu hình thanh ghi phần cứng $\rightarrow$ đăng ký ISR bằng `devm_request_threaded_irq()` $\rightarrow$ đánh thức tiến trình đọc/ghi khi sự kiện truyền nhận xảy ra.

### 3. Danh sách yêu cầu từ Follow-up tasks
- **Bổ Sung Thực Hành Device Driver (Kho):** Cập nhật nội dung/bài tập bao quát trọn vẹn quy trình phát triển device driver từ phần cứng, hàm khởi tạo, đăng ký driver (`probe`, `remove`, `file_operations`) đến kiểm thử; áp dụng vào ví dụ driver Bluetooth hoặc tương đương.
- **Làm Rõ Cơ Chế SPI Driver (Hieu):** Xác định và hiện thực rõ các hàm bắt buộc của một SPI driver (hàm đăng ký `spi_driver`, hàm `probe()` và cơ chế đăng ký/xử lý ngắt), đảm bảo nắm bản chất phát triển driver chứ không chỉ khai báo Device Tree bật driver có sẵn.

---

## 1.4. Mảng 4: Wi-Fi / Bluetooth & Network Stack

### 1. Kiến thức & thao tác đã có trong dự án
- **Hiểu rõ sơ đồ kết nối phần cứng của Combo Module Không Dây (Minh, Dai):**
  - Xác định chính xác trên board dự án (CarPlay / Android Auto): dù Wi-Fi và Bluetooth nằm chung trên một module vật lý nhưng sử dụng hai đường bus độc lập — **Wi-Fi truyền dữ liệu tốc độ cao qua bus SDIO**, **Bluetooth giao tiếp qua cổng UART** kết hợp các chân **GPIO** điều khiển cấp nguồn/reset/trạng thái module; trong khi **chip định vị GNSS** là một thành phần phần cứng tách biệt.
- **Vận hành cấu hình kết nối ở tầng trên (Minh, Dai):**
  - Dự án sử dụng sẵn Linux TCP/IP Network Stack để cấu hình chế độ hoạt động (Station / Access Point), kênh truyền (Channel), băng tần (2.4GHz / 5GHz) và thông số bảo mật/mật khẩu Wi-Fi.
  - Phía Bluetooth sử dụng sẵn Bluetooth Stack trên Linux, cấu hình tham số và viết service/application kết nối lên stack.

### 2. Khoảng trống kiến thức (Knowledge Gaps) & Điểm yếu kỹ thuật
- **Chưa nắm rõ cơ chế giao tiếp giữa Wi-Fi Driver và Chip Firmware qua SDIO (Minh):** Chưa hiểu tường tận cách Wi-Fi driver nạp file firmware binary của hãng xuống RAM của chip Wi-Fi lúc khởi tạo, cũng như cơ chế đóng gói các bản tin điều khiển (Control Commands: quét mạng, đặt chế độ AP/STA, gửi thông tin xác thực) và nhận phản hồi sự kiện (Events) qua bus SDIO.
- **Thiếu hoàn toàn kỹ năng bắt gói và phân tích giao thức IEEE 802.11 bằng `Wireshark` (Minh):**
  - Khi kiểm thử kết nối Wi-Fi, Minh chỉ nhìn kết quả cuối cùng ở tầng ứng dụng (quét có thấy tên mạng không, báo Connected hay Disconnected).
  - Chưa từng đưa card mạng vào chế độ Monitor để bắt gói tin không dây bằng `tcpdump`/`Wireshark`, dẫn đến **không thể chẩn đoán chính xác lỗi nằm ở bước `Authentication`, bước `Association` hay bước `4-Way Handshake`**, bản tin nào bị thiếu hay bị Access Point từ chối với mã lỗi nào.
- **Mơ hồ về ranh giới xử lý dữ liệu trong Linux Bluetooth Stack (Dai):** Chỉ biết module xử lý phần vật lý và Linux có sẵn stack, nhưng chưa chỉ ra được ranh giới cụ thể: tầng nào nằm trong Firmware của chip Bluetooth (Controller), giao thức nào chạy trên đường dây UART (`HCI H4/H5`), thành phần nào nằm trong Linux Kernel (`HCI Core`, `L2CAP`, `RFCOMM`, `SCO`, `BNEP`) và daemon/thư viện nào chạy ở User Space (`BlueZ bluetoothd`, `D-Bus`, ứng dụng dự án).
- **Chưa phân tích sâu các tầng của Linux Network Stack (Minh):** Mặc định coi TCP/IP stack là "hộp đen" có sẵn nên chưa nắm luồng đi của gói tin (`sk_buff`) từ Netdevice Driver qua Kernel Network Stack lên Socket của ứng dụng CarPlay/Android Auto.

### 3. Danh sách yêu cầu từ Follow-up tasks
- **Thực Hành Phân Tích Giao Thức Wi-Fi (Minh):** Thực hiện bắt gói và phân tích chi tiết các bản tin Wi-Fi bằng Wireshark, trọng tâm là hai giai đoạn **Authentication** và **Association**, để xác định tận gốc nguyên nhân lỗi kết nối thay vì chỉ kiểm tra trạng thái cuối cùng.
- **Làm Rõ Bluetooth Stack (Dai):** Xác định và ghi nhận chi tiết luồng xử lý dữ liệu Bluetooth trong dự án, phân định rõ ranh giới giữa Module phần cứng Bluetooth, Linux Bluetooth Stack (Kernel + User Space Daemon) và tầng Ứng dụng.

---

## 1.5. Mảng 5: Process, Thread & IPC

### 1. Kiến thức & thao tác đã có trong dự án
- **Nắm vững lý thuyết phân biệt không gian bộ nhớ giữa Process và Thread (Hieu):** Giải thích đúng rằng các **Process** độc lập sở hữu vùng nhớ ảo riêng biệt nên muốn trao đổi dữ liệu bắt buộc phải thông qua các cơ chế **IPC (Inter-Process Communication)**; trong khi các **Thread** nằm trong cùng một Process chia sẻ chung vùng nhớ và tài nguyên của Process đó nên cần các cơ chế đồng bộ hóa (Synchronization) phù hợp.

### 2. Khoảng trống kiến thức (Knowledge Gaps) & Điểm yếu kỹ thuật
- **Thiếu kỹ năng lập trình ứng dụng hệ thống trên User Space (Minh):** Minh mới nghe qua khái niệm Process nhưng chưa học bài bản và chưa thực hành viết ứng dụng C trên Linux User Space để khởi tạo, quản lý vòng đời tiến trình (PID) và luồng.
- **Thiếu kinh nghiệm lập trình thực chiến bài toán Producer–Consumer & IPC (Hieu):**
  - Dù hiểu lý thuyết nhưng Hieu chưa thực hành đầy đủ các bài toán kinh điển kết hợp đa tiến trình/đa luồng với IPC.
  - Đặc biệt, trước bài toán kiểm thử thực tế do Mentor Kho đặt ra — **Kiểm thử truyền thông UART Full-Duplex** (1 process/thread liên tục truyền dữ liệu TX, 1 process/thread đồng thời nhận dữ liệu RX và phản hồi, kết hợp chương trình trên máy test đối chiếu tính toàn vẹn giữa dữ liệu gửi đi và nhận về) — Hieu chưa từng thiết kế và triển khai thực tế.

### 3. Danh sách yêu cầu từ Follow-up tasks
- **Ôn Tập Process Và IPC (Hieu):** Củng cố lý thuyết và lập trình thực hành về sự khác biệt giữa Process và Thread, cơ chế chia sẻ vùng nhớ (Shared Memory), đồng bộ hóa và các giao thức IPC trong Linux thông qua một bài kiểm thử truyền nhận dữ liệu thực tế.

---

## 1.6. Mảng 6: USB Driver & Testing Tools

### 1. Kiến thức & thao tác đã có trong dự án
- **Tích hợp chế độ USB Device trên board nhúng (Hieu):** Đã cấu hình bật driver USB Device có sẵn trong Kernel, khai báo node tương ứng trong Device Tree và sử dụng ứng dụng/thư viện do khách hàng cung cấp để truyền nhận dữ liệu.

### 2. Khoảng trống kiến thức (Knowledge Gaps) & Điểm yếu kỹ thuật
- **Chưa phân biệt rõ kiến trúc USB Host vs USB Device và quy trình Enumeration (Hieu):** Chưa giải thích được đầy đủ sự khác nhau về vai trò phần cứng/phần mềm giữa USB Host và USB Device (Gadget), cũng như toàn bộ quá trình **Device Enumeration** khi cắm một thiết bị USB vào hệ thống cho đến khi nó được expose thành interface/device node trên User Space.
- **Đánh đồng việc cấu hình bật Driver có sẵn với phát triển USB Driver (Hieu):** Chưa tự viết hoặc mổ xẻ cấu trúc một USB driver thực thụ (với `probe`, `disconnect`, `open`, `read`, `write`, quản lý URB).
- **Thụ động trong quy trình Mount Filesystem và phụ thuộc vào lệnh hệ thống / thư viện khách hàng (Hieu):**
  - Chưa thành thạo quy trình kiểm thử USB Mass Storage từ bước kiểm tra nhận diện thiết bị, xử lý trường hợp hệ thống không tự động mount bằng cách `mount` thủ công vào thư mục đích để truy xuất filesystem.
  - Chỉ quen gõ các lệnh có sẵn của Linux (`ls`, `cat`) hoặc gọi hàm đóng gói sẵn của khách hàng; **chưa từng tự viết một System Testing Tool riêng bằng C** dùng trực tiếp các System Calls của Linux để liệt kê thư mục, đọc/ghi file và kiểm증 trực tiếp hoạt động của USB driver/device.

### 3. Danh sách yêu cầu từ Follow-up tasks
- **Thực Hành Công Cụ Kiểm Thử Linux (Hieu):** Tự xây dựng một công cụ chạy trên Linux bằng C có chức năng tương tự các lệnh đọc và liệt kê file (`cat`, `ls`) sử dụng System Calls để kiểm thử trực tiếp driver hoặc thiết bị USB trong dự án.
- **Hoàn Thiện Kiểm Thử USB Driver (Hieu):** Thiết lập và thực hiện quy trình kiểm thử USB driver hoàn chỉnh với thiết bị USB vật lý thực tế cùng công cụ kiểm tra ở tầng File System, thay vì chỉ dừng ở bước bật driver có sẵn qua cấu hình.

---

## 1.7. Mảng 7: Bảo Mật Hệ Thống & Secure Boot

### 1. Kiến thức & thao tác đã có trong dự án
- **Nắm khái niệm cơ bản về xác thực khởi động (Dai, Hieu):**
  - Dai hiểu mục đích của Secure Boot là kiểm tra mã băm (**Hash**) hoặc chữ ký số (**Signature**) của các thành phần phần mềm trong quá trình khởi động.
  - Hieu nhận biết sự hiện diện của các boot stages (`SPL`, `BL31`) trong dự án và hiểu rằng việc bật Secure Boot hay dùng firmware bảo mật phụ thuộc vào thiết kế riêng của từng nền tảng phần cứng.

### 2. Khoảng trống kiến thức (Knowledge Gaps) & Điểm yếu kỹ thuật
- **Đứt gãy bức tranh tổng thể về Chuỗi Tín Nhiệm (`Chain of Trust`) (Dai, Hieu):** Chưa trình bày được cơ chế xác thực nối tiếp, khép kín từ gốc phần cứng (**Hardware Root of Trust / BootROM**) $\rightarrow$ xác thực Bootloader đầu (`SPL`/`BL1`-`BL2`) $\rightarrow$ xác thực `BL31`/`U-Boot` $\rightarrow$ U-Boot xác thực `Linux Kernel` & `Device Tree` $\rightarrow$ Kernel xác thực `Root Filesystem`.
- **Chưa nắm quy trình quản lý Khóa mật mã (Cryptographic Keys) và Lưu trữ Khóa phần cứng (Dai):** Chưa hiểu rõ quy trình sinh cặp khóa bất đối xứng (Private Key dùng để ký image trên máy build bảo mật; Public Key / Hash của Public Key được đốt vào vùng nhớ bất biến **OTP / eFuse** của SoC hoặc lưu trong chip bảo mật **TPM / Secure Element**), do trong dự án phần này do khách hàng hoặc nhà cung cấp chip thiết lập sẵn.

### 3. Danh sách yêu cầu từ Follow-up tasks
- Dù dự án hiện tại do khách hàng quản lý khóa nên chưa giao thành task code bắt buộc trong tuần, Mentor Kho đã trực tiếp kiểm tra kiến thức này ở cả Dai và Hieu. Do đó, **kiến thức về Chain of Trust, OTP/eFuse Key Provisioning và U-Boot Verified Boot (FIT Image Signature)** được tổng hợp đầy đủ và đưa vào lộ trình thực hành mở rộng ở Phần 5 & Phần 6 của tài liệu này.

---

# PHẦN 2: Phân Tích Cấu Trúc & Nội Dung Chi Tiết 41 Video Trong YouTube Playlist (`EMB_LINUX`)

## 2.1. Tổng Quan Cấu Trúc Series & Nền Tảng Phần Cứng Thực Hành

- **Tên Playlist:** `EMB_LINUX` (Kênh: *Lâm Nguyễn Thừa* — `@biubiu0165`, bản ghi đầy đủ khóa huấn luyện kỹ sư Embedded Linux thực chiến).
- **Quy mô:** **41 video**, chia thành **21 buổi học chính thức (Buổi 1 $\rightarrow$ Buổi 21)** với tổng thời lượng **~43 giờ 33 phút**. *(Lưu ý thứ tự danh sách phát: Video `Buổi 1 General Knowledge` đang được xếp ở vị trí cuối cùng `#41` của playlist, trong khi vị trí `#01` bắt đầu từ `Buổi 2 File System`; khi học cần xem `#41` đầu tiên).*
- **Môi trường & Phần cứng thực hành xuyên suốt khóa học:**
  - **Build Host:** Máy tính chạy **Ubuntu 22.04 LTS (trên WSL2 / Linux Native)**, sử dụng VS Code Remote WSL và MobaXterm (kết nối Serial Console qua mạch chuyển USB-UART `CP210x`).
  - **Target Hardware (từ Buổi 13 đến Buổi 21):** Board mạch nhúng **Raspberry Pi Zero W** (SoC **Broadcom BCM2835** ARM1176JZF-S, tích hợp Wi-Fi/BT), chạy bản phân phối Linux tùy chỉnh tự build bằng **Yocto Project (`MACHINE = "raspberrypi0-wifi"`, Linux Kernel `6.12.x`)**.
  - **Ngoại vi thực hành Driver:** Đèn LED, Nút nhấn (GPIO & External Interrupt), Màn hình **OLED 0.96 inch SSD1306 chuẩn I2C** và Màn hình **OLED 0.96 inch SSD1306 chuẩn 4-wire SPI**.

```mermaid
flowchart LR
    subgraph P1["GIAI ĐOẠN 1: LINUX SYSTEM PROGRAMMING (USER SPACE)<br/>Buổi 1 -> Buổi 12 (21 Videos)"]
        B1["Buổi 1: Build System<br/>Makefile, GCC, Lib .a/.so"]
        B25["Buổi 2-5: Core OS<br/>VFS File I/O, Process,<br/>Thread, Mutex/Cond, Signal"]
        B711["Buổi 7-11: Toàn bộ IPC<br/>Socket, Pipe/FIFO, MsgQueue,<br/>Shared Memory, Semaphore"]
        B612["Buổi 6 & 12: Code Review<br/>Chat App, Sensor Gateway<br/>& Ứng dụng AI thực chiến"]
        B1 --> B25 --> B711 --> B612
    end

    subgraph P2["GIAI ĐOẠN 2: YOCTO, DEVICE TREE & KERNEL DEVICE DRIVER<br/>Buổi 13 -> Buổi 21 (20 Videos - Target: Raspberry Pi Zero W)"]
        B13["Buổi 13: Yocto Project<br/>Poky, BitBake, Layers,<br/>Build Image RPi Zero W"]
        B1415["Buổi 14-15: Kernel Core<br/>LKM (.ko), Char Driver,<br/>cdev, fops, udev"]
        B1619["Buổi 16-19: GPIO & DTS<br/>ioremap BCM2835 -> Integer<br/>-> Device Tree -> gpiod_*"]
        B2021["Buổi 20-21: Bus Drivers<br/>I2C Driver & SPI Driver<br/>(OLED SSD1306 thực tế)"]
        B13 --> B1415 --> B1619 --> B2021
    end

    P1 --> P2
```

---

## 2.2. Bảng Danh Mục Đầy Đủ 41/41 Video Trong Playlist

| STT Playlist | Thứ tự học chuẩn | Tên Video gốc trong Playlist | Thời lượng | Video ID & Đường dẫn trực tiếp | Nhóm chuyên đề |
| :---: | :---: | :--- | :---: | :--- | :--- |
| **#41** | **Buổi 01** | `Buổi 1  General Knowledge` | `2:18:08` | [`6364g8oNcaU`](https://www.youtube.com/watch?v=6364g8oNcaU) | Build System & C Libraries |
| **#01** | **Buổi 02** | `Buổi 2  File System` | `2:00:22` | [`Fe8xY1hbYyE`](https://www.youtube.com/watch?v=Fe8xY1hbYyE) | Linux VFS & File I/O |
| **#02** | **Buổi 03** | `Buổi 3  Process` | `2:17:11` | [`MSFwFYNHIPE`](https://www.youtube.com/watch?v=MSFwFYNHIPE) | Process Management |
| **#03** | **Buổi 04** | `Buổi 4  Thread` | `2:10:48` | [`QwOOwmufujU`](https://www.youtube.com/watch?v=QwOOwmufujU) | Multi-threading & Sync |
| **#04** | **Buổi 05 (P1)** | `Buổi 5.1 Signal` | `0:34:51` | [`rRokXtcEBRc`](https://www.youtube.com/watch?v=rRokXtcEBRc) | IPC: Software Interrupts |
| **#05** | **Buổi 05 (P2)** | `Buổi 5.2 Signal` | `1:08:04` | [`e_1HjGRRlj0`](https://www.youtube.com/watch?v=e_1HjGRRlj0) | IPC: Software Interrupts |
| **#06** | **Buổi 06 (P1)** | `Buổi 6.1 Review Code 01` | `1:03:52` | [`q0QjRD9fqOQ`](https://www.youtube.com/watch?v=q0QjRD9fqOQ) | Audit & Review Code Đợt 1 |
| **#07** | **Buổi 06 (P2)** | `Buổi 6.2 Review Code 01` | `0:42:24` | [`p1sCAtax4TU`](https://www.youtube.com/watch?v=p1sCAtax4TU) | Audit & Review Code Đợt 1 |
| **#08** | **Buổi 07 (P1)** | `Buổi 7.1 Socket` | `0:23:06` | [`lEwtAaLcxmo`](https://www.youtube.com/watch?v=lEwtAaLcxmo) | IPC: Unix & Network Socket |
| **#09** | **Buổi 07 (P2)** | `Buổi 7.2 Socket` | `0:50:14` | [`GqH4HbtEMew`](https://www.youtube.com/watch?v=GqH4HbtEMew) | IPC: Unix & Network Socket |
| **#10** | **Buổi 07 (P3)** | `Buổi 7.3 Socket` | `0:39:27` | [`BkAhxZ_k5_c`](https://www.youtube.com/watch?v=BkAhxZ_k5_c) | IPC: Unix & Network Socket |
| **#11** | **Buổi 08** | `Buổi 8. Pipe` | `1:49:11` | [`H4Kwue_15xM`](https://www.youtube.com/watch?v=H4Kwue_15xM) | IPC: Pipe & Named FIFO |
| **#12** | **Buổi 09 (P1)** | `Buổi 9.1 Msg Queue` | `0:05:22` | [`hjES0l2KqLM`](https://www.youtube.com/watch?v=hjES0l2KqLM) | IPC: Message Queues |
| **#13** | **Buổi 09 (P2)** | `Buổi 9.2 Msg Queue` | `0:44:02` | [`n1ksNyHKyP8`](https://www.youtube.com/watch?v=n1ksNyHKyP8) | IPC: Message Queues |
| **#14** | **Buổi 09 (P3)** | `Buổi 9.3 Msg Queue` | `1:07:39` | [`dPcrpsyXiBE`](https://www.youtube.com/watch?v=dPcrpsyXiBE) | IPC: Message Queues |
| **#15** | **Buổi 10 (P1)** | `Buổi 10.1 Shared Memory` | `0:11:42` | [`3kn5NuuMSHA`](https://www.youtube.com/watch?v=3kn5NuuMSHA) | IPC: Zero-Copy Shared Mem |
| **#16** | **Buổi 10 (P2)** | `Buổi 10.2 Shared Memory` | `0:31:04` | [`9na_ijhRmpU`](https://www.youtube.com/watch?v=9na_ijhRmpU) | IPC: Zero-Copy Shared Mem |
| **#17** | **Buổi 10 (P3)** | `Buổi 10.3 Shared Memory` | `1:10:27` | [`iwgzWM_eSPY`](https://www.youtube.com/watch?v=iwgzWM_eSPY) | IPC: Zero-Copy Shared Mem |
| **#18** | **Buổi 11 (P1)** | `Buổi 11.1 Shemaphores` | `0:11:08` | [`O-PogsO4niw`](https://www.youtube.com/watch?v=O-PogsO4niw) | IPC: Semaphores & Sync |
| **#19** | **Buổi 11 (P2)** | `Buổi 11.2 Shemaphores` | `0:22:53` | [`Xv3KZyRcxY0`](https://www.youtube.com/watch?v=Xv3KZyRcxY0) | IPC: Semaphores & Sync |
| **#20** | **Buổi 11 (P3)** | `Buổi 11.3 Shemaphores` | `1:11:28` | [`vicRiIDuuqM`](https://www.youtube.com/watch?v=vicRiIDuuqM) | IPC: Semaphores & Sync |
| **#21** | **Buổi 12** | `Buổi 12. Review Code 02 and AI` | `1:26:45` | [`G_mu2Ld1hxk`](https://www.youtube.com/watch?v=G_mu2Ld1hxk) | Review Dự án IPC & AI |
| **#22** | **Buổi 13** | `Buổi 13. Yocto Project 01` | `2:06:52` | [`a8JlRARgJV4`](https://www.youtube.com/watch?v=a8JlRARgJV4) | Yocto Build System & BSP |
| **#23** | **Buổi 14** | `Buổi 14. Kernel Module` | `1:57:30` | [`7SteWej8tJE`](https://www.youtube.com/watch?v=7SteWej8tJE) | Loadable Kernel Module |
| **#24** | **Buổi 15 (P1)** | `Buổi 15.1 Character device driver` | `0:25:51` | [`YyLPN55Dhqo`](https://www.youtube.com/watch?v=YyLPN55Dhqo) | Character Device Driver |
| **#25** | **Buổi 15 (P2)** | `Buổi 15.2 Character device driver` | `1:30:36` | [`6ZH6VKuo0VM`](https://www.youtube.com/watch?v=6ZH6VKuo0VM) | Character Device Driver |
| **#26** | **Buổi 16 (P1)** | `Buổi 16.1 GPIO Legacy` | `0:01:41` | [`niUTzwdB_VU`](https://www.youtube.com/watch?v=niUTzwdB_VU) | Register-Level MMIO GPIO |
| **#27** | **Buổi 16 (P2)** | `Buổi 16.2 GPIO Legacy` | `0:51:22` | [`xReDhNjjWIg`](https://www.youtube.com/watch?v=xReDhNjjWIg) | Register-Level MMIO GPIO |
| **#28** | **Buổi 17** | `Buổi 17. GPIO Integer` | `1:40:17` | [`_ypICxvti_Q`](https://www.youtube.com/watch?v=_ypICxvti_Q) | Legacy Integer `gpiolib` |
| **#29** | **Buổi 18** | `Buổi 18. Device Tree` | `2:10:25` | [`BLbjXekyUJ4`](https://www.youtube.com/watch?v=BLbjXekyUJ4) | Device Tree & Platform Drv |
| **#30** | **Buổi 19** | `Buổi 19. GPIO_Subsystem_Descriptor_Base` | `1:44:52` | [`Iydw496B03g`](https://www.youtube.com/watch?v=Iydw496B03g) | Modern `gpiod_*` Subsystem |
| **#31** | **Buổi 20 (P1)** | `Buổi 20.1 I2C Driver` | `0:18:07` | [`gBeTtxVmus0`](https://www.youtube.com/watch?v=gBeTtxVmus0) | Linux I2C Client Driver |
| **#32** | **Buổi 20 (P2)** | `Buổi 20.2 I2C Driver` | `0:17:13` | [`y8UsXn1EKYo`](https://www.youtube.com/watch?v=y8UsXn1EKYo) | Linux I2C Client Driver |
| **#33** | **Buổi 20 (P3)** | `Buổi 20.3 I2C Driver` | `0:45:24` | [`_Ta36Zwwl9s`](https://www.youtube.com/watch?v=_Ta36Zwwl9s) | Linux I2C Client Driver |
| **#34** | **Buổi 20 (P4)** | `Buổi 20.4 I2C Driver` | `0:00:57` | [`wHxTfIfWJLU`](https://www.youtube.com/watch?v=wHxTfIfWJLU) | Linux I2C Client Driver |
| **#35** | **Buổi 20 (P5)** | `Buổi 20.5 I2C Driver` | `0:40:11` | [`5Pjl5J5ApBM`](https://www.youtube.com/watch?v=5Pjl5J5ApBM) | Linux I2C Client Driver |
| **#36** | **Buổi 21 (P1)** | `Buổi 21.1 SPI Driver` | `0:00:35` | [`R8nZwfcCvYc`](https://www.youtube.com/watch?v=R8nZwfcCvYc) | Linux SPI Protocol Driver |
| **#37** | **Buổi 21 (P2)** | `Buổi 21.2 SPI Driver` | `0:11:04` | [`YAE8v8oRrWI`](https://www.youtube.com/watch?v=YAE8v8oRrWI) | Linux SPI Protocol Driver |
| **#38** | **Buổi 21 (P3)** | `Buổi 21.3 SPI Driver` | `0:13:56` | [`ayZp-xoRO7w`](https://www.youtube.com/watch?v=ayZp-xoRO7w) | Linux SPI Protocol Driver |
| **#39** | **Buổi 21 (P4)** | `Buổi 21.4 SPI Driver` | `0:54:36` | [`KTMnpds3bHI`](https://www.youtube.com/watch?v=KTMnpds3bHI) | Linux SPI Protocol Driver |
| **#40** | **Buổi 21 (P5)** | `Buổi 21.5 SPI Driver` | `0:28:44` | [`hINrp0a6dEU`](https://www.youtube.com/watch?v=hINrp0a6dEU) | Linux SPI Protocol Driver |

---

## 2.3. Phân Tích Chi Tiết Các Đầu Mục Kiến Thức Theo Từng Buổi / Nhóm Bài Giảng (Buổi 1 → Buổi 21)

### Nhóm A — Nền Tảng Biên Dịch & Lập Trình Hệ Thống Linux (Buổi 1 → Buổi 6)

#### 1. Buổi 1: General Knowledge (Video `#41` — `2:18:08`)
- **Khái niệm & Kiến trúc:** Tổng quan môi trường phát triển Linux; 4 giai đoạn biên dịch mã nguồn C (`Preprocessing` `.i` $\rightarrow$ `Compilation` `.s` $\rightarrow$ `Assembly` `.o` $\rightarrow$ `Linking` ELF executable); so sánh kiến trúc bộ nhớ và cơ chế nạp giữa **Static Library (`.a`)** và **Shared/Dynamic Library (`.so`)**; phân biệt Native Compilation (`gcc`) và Cross-Compilation (`arm-linux-gnueabihf-gcc` / `arm-poky-linux-gnueabi-gcc`).
- **Cơ chế hoạt động:** Nguyên lý kiểm tra `timestamp` giữa `target` và `prerequisites` của GNU Make để chỉ biên dịch lại các file bị thay đổi; cơ chế Position-Independent Code (`-fPIC`) và trình liên kết động `ld-linux.so` tra cứu đường dẫn thư viện lúc runtime.
- **Câu lệnh, Cờ biên dịch & File cấu hình:**
  - `gcc -E`, `gcc -S`, `gcc -c`, `gcc -I./inc -L./lib -l<name>`
  - Đóng gói Static lib: `ar rcs libcalc.a basic.o advance.o`
  - Tạo Shared lib: `gcc -c -fPIC src.c -o src.o` và `gcc -shared src.o -o libcalc.so`
  - Quản lý Shared lib runtime: `ldd ./bin/exam`, biến môi trường `export LD_LIBRARY_PATH=$PWD/lib:$LD_LIBRARY_PATH`, cấu hình `/etc/ld.so.conf.d/*.conf` + lệnh `sudo ldconfig`.
  - Cú pháp `Makefile`: quy tắc `target: prerequisites` (bắt buộc thụt lề bằng `TAB`), biến tự động `$@`, `$<`, `$^`, wildcard `$(wildcard src/*.c)`, patsubst, `.PHONY: all clean`.
- **Ví dụ thực hành:** Xây dựng cấu trúc project chuẩn (`inc/`, `src/`, `obj/`, `lib/`, `bin/`, `Makefile`) cho thư viện tính toán tạo cả bản liên kết tĩnh (`.a`) và liên kết động (`.so`).

#### 2. Buổi 2: Linux File System (Video `#01` — `2:00:22`)
- **Khái niệm & Kiến trúc:** Triết lý *"Everything is a File"* trong Unix/Linux; 7 loại file (`-`, `d`, `c`, `b`, `l`, `s`, `p`); chuẩn cây thư mục FHS (`/bin`, `/etc`, `/dev`, `/proc`, `/sys`, `/var`, `/tmp`); kiến trúc lớp **VFS (Virtual File System)** và mối liên kết 3 bảng trong Kernel (**Process File Descriptor Table** $\rightarrow$ **System-wide Open File Table (`struct file`)** $\rightarrow$ **Inode Table (`struct inode`)**).
- **Cơ chế hoạt động:** Phân biệt Buffered I/O của thư viện chuẩn C (`FILE*`: `fopen`, `fread`, `fwrite`) với Unbuffered System Call I/O (`fd`: `open`, `read`, `write`); cơ chế chia sẻ `File Offset` khi `dup()`/`fork()` so với mở độc lập; hành vi nguyên tử của cờ `O_APPEND` (luôn ép ghi vào cuối file bất chấp `lseek`); sự khác biệt ở mức Inode giữa Hard Link (`ln`) và Symbolic Link (`ln -s`); cơ chế khóa file (`flock`, `fcntl`).
- **Câu lệnh & POSIX API:**
  - CLI: `ls -li` (xem số inode), `stat`, `df -h`, `du -sh`, `ln`, `ln -s`, `strace`.
  - System Calls (`<fcntl.h>`, `<unistd.h>`, `<sys/stat.h>`, `<dirent.h>`): `open()`, `read()`, `write()`, `lseek(fd, offset, SEEK_SET/SEEK_CUR/SEEK_END)`, `close()`, `stat()`/`lstat()`/`fstat()`, `opendir()`, `readdir()`, `closedir()`, `flock()`.
- **Ví dụ thực hành:** (1) Kiểm chứng cờ `O_APPEND` kết hợp `lseek`; (2) Phân tích dữ liệu ghi chồng của nhiều `fd` mở cùng 1 file; (3) Viết tool CLI đọc/ghi N bytes bất kỳ của file; (4) Đọc và giải mã metadata từ `struct stat` (loại file dùng macro `S_ISREG`/`S_ISDIR`/`S_ISCHR`, quyền hạn, kích thước, `mtime`).

#### 3. Buổi 3: Process (Video `#02` — `2:17:11`)
- **Khái niệm & Kiến trúc:** Phân biệt Program (file ELF thụ động trên đĩa) và Process (thực thể đang chạy được Kernel quản lý qua `struct task_struct`); bố cục không gian địa chỉ ảo 32/64-bit (`Text`, `Initialized Data`, `BSS`, `Heap`, `Memory Mapping`, `Stack`, `Kernel Space`); đối số dòng lệnh (`argc`, `argv`) và biến môi trường (`environ`, `getenv`, `setenv`).
- **Cơ chế hoạt động:** Vòng đời tiến trình và cây phân cấp từ `PID 1` (`systemd`/`init`); cơ chế nhân bản tiến trình bằng `fork()` kèm tối ưu **Copy-on-Write (CoW)** trên MMU; cơ chế thay thế image thực thi bằng họ hàm `exec*()` (giữ nguyên PID); sự hình thành **Orphan Process** và **Zombie Process (`<defunct>`)**; thu hồi trạng thái thoát bất đồng bộ qua tín hiệu `SIGCHLD`.
- **Câu lệnh & POSIX API:**
  - CLI: `ps aux`, `ps -ef`, `pstree`, `top`/`htop`, `cat /proc/<pid>/maps`, `cat /proc/<pid>/status`, `size ./app`, `kill`.
  - API (`<unistd.h>`, `<sys/wait.h>`, `<stdlib.h>`): `getpid()`, `getppid()`, `fork()`, `execl()`/`execlp()`/`execv()`/`execvp()`, `exit()` vs `_exit()`, `wait(&status)`, `waitpid(pid, &status, WNOHANG)`, các macro kiểm tra `WIFEXITED(status)`, `WEXITSTATUS(status)`, `WIFSIGNALED(status)`.
- **Ví dụ thực hành:** Tạo tiến trình Cha–Con in PID/PPID; dùng biến môi trường điều khiển Con gọi `execlp("ls", ...)` hoặc `date`; bắt `WEXITSTATUS`; chủ động tái hiện Zombie Process trên `ps` và viết `SIGCHLD` handler dùng vòng lặp `while (waitpid(-1, NULL, WNOHANG) > 0)` để dọn sạch Zombie.

#### 4. Buổi 4: Thread (Video `#03` — `2:10:48`)
- **Khái niệm & Kiến trúc:** Bản chất POSIX Thread (`pthread` / Lightweight Process tạo bởi `clone()`); so sánh chi tiết tài nguyên dùng chung (`Text`, `Data`, `BSS`, `Heap`, `File Descriptors`) và tài nguyên riêng của từng Thread (`Thread ID`, `Stack`, bộ thanh ghi `PC`/`SP`, `errno`, `Signal Mask`); phân biệt Concurrency và Parallelism.
- **Cơ chế hoạt động:** Trạng thái Joinable vs Detached; bản chất hiện tượng **Race Condition** ở mức chu kỳ lệnh CPU (`Read-Modify-Write` không nguyên tử trên biến chung); cơ chế khóa loại trừ tương hỗ **Mutex (`pthread_mutex_t`)**, khóa đọc-ghi **Read-Write Lock (`pthread_rwlock_t`)**, và cơ chế ngủ chờ sự kiện **Condition Variable (`pthread_cond_t`)** tránh vòng lặp `while` bận (*busy-waiting*); các kịch bản gây **Deadlock**.
- **Câu lệnh & POSIX API (`<pthread.h>`, biên dịch với cờ `-pthread`):**
  - Quản lý luồng: `pthread_create()`, `pthread_join()`, `pthread_detach()`, `pthread_exit()`, `pthread_self()`, `pthread_cancel()`.
  - Đồng bộ hóa: `pthread_mutex_init/lock/trylock/unlock/destroy()`, `pthread_cond_init/wait/signal/broadcast/destroy()`, `pthread_rwlock_rdlock/wrlock/unlock()`.
- **Ví dụ thực hành:** (1) 3 thread cùng tăng biến toàn cục `counter` 1.000.000 lần (so sánh kết quả sai lệch khi không có Mutex và chính xác `3.000.000` khi có Mutex); (2) Bài toán kinh điển **Producer–Consumer** với Circular Buffer, 1 Mutex và 2 Condition Variables (`not_full`, `not_empty`); (3) 5 Reader + 2 Writer với `rwlock`; (4) Chia mảng 1 triệu phần tử cho 4 thread tính tổng song song.

#### 5. Buổi 5: IPC Signal (Video `#04` `34:51` + `#05` `1:08:04`)
- **Khái niệm & Kiến trúc:** Bản chất Signal là Software Interrupt bất đồng bộ gửi tới Process; phân biệt Hardware Interrupt (GIC $\rightarrow$ CPU $\rightarrow$ Kernel ISR) và Software Signal (Kernel $\rightarrow$ User Process); bảng các tín hiệu chuẩn (`SIGINT=2`, `SIGQUIT=3`, `SIGKILL=9`, `SIGSEGV=11`, `SIGPIPE=13`, `SIGALRM=14`, `SIGTERM=15`, `SIGCHLD=17`, `SIGSTOP=19`, `SIGTSTP=20`, `SIGUSR1=10`, `SIGUSR2=12`).
- **Cơ chế hoạt động:** Ba giai đoạn của Signal (*Generation $\rightarrow$ Pending trong bitmask của `task_struct` $\rightarrow$ Delivery*); Signal Mask (chặn tạm thời signal bằng `sigprocmask` khi đang thực thi đoạn code nhạy cảm); lý do `SIGKILL` và `SIGSTOP` không thể bị bắt, bỏ qua hay chặn; quy tắc sống còn **Async-Signal-Safety** (dùng `volatile sig_atomic_t`, không gọi `printf`/`malloc` trong handler).
- **Câu lệnh & POSIX API (`<signal.h>`):**
  - CLI: `kill -l`, `kill -SIGINT <pid>`, `kill -9 <pid>`, `killall`.
  - API: `signal()`, `sigaction()` (chuẩn khuyến nghị với `struct sigaction`, `sa_mask`, `SA_RESTART`, `SA_SIGINFO`), `kill(pid, sig)`, `raise(sig)`, `alarm(sec)`, `pause()`, `sigemptyset()`, `sigfillset()`, `sigaddset()`, `sigprocmask(SIG_BLOCK / SIG_UNBLOCK / SIG_SETMASK, ...)`, `sigpending()`.
- **Ví dụ thực hành:** Bắt `SIGINT` đếm đủ 3 lần `Ctrl+C` mới thoát; tạo bộ đếm thời gian bằng `alarm()` + `SIGALRM`; giao tiếp Cha–Con bằng `SIGUSR1`; chặn `Ctrl+Z` (`SIGTSTP`); kết hợp `select()`/`poll()` vừa đọc bàn phím vừa xử lý `SIGINT`/`SIGTERM`.

#### 6. Buổi 6: Review Code 01 (Video `#06` `1:03:52` + `#07` `42:24`)
- **Nội dung đào tạo:** Rà soát trực tiếp mã nguồn bài tập Buổi 1–5 của học viên theo tiêu chuẩn dự án công nghiệp: tổ chức cây thư mục & `Makefile`, bắt buộc kiểm tra mã trả về (`errno`, `perror`, `strerror`) của mọi System Call, lỗi rò rỉ File Descriptor và Memory Leak (`valgrind`), lỗi đặt `if` thay vì `while` ở `pthread_cond_wait`, lỗi gọi hàm không an toàn trong Signal Handler và lỗi quên thu dọn tiến trình con gây Zombie.

---

### Nhóm B — Giao Tiếp Liên Tiến Trình Chuyên Sâu: IPC & Mini/Final Projects (Buổi 7 → Buổi 12)

#### 7. Buổi 7: IPC Socket (Video `#08` `23:06` + `#09` `50:14` + `#10` `39:27`)
- **Khái niệm & Kiến trúc:** Phân loại Socket theo **Domain** (`AF_UNIX`/`AF_LOCAL` giao tiếp nội bộ trên cùng máy qua file socket vs `AF_INET`/`AF_INET6` giao tiếp qua mạng TCP/IP) và theo **Type** (`SOCK_STREAM` hướng kết nối, luồng byte tin cậy — TCP vs `SOCK_DGRAM` không kết nối, bảo toàn biên gói tin — UDP).
- **Cơ chế hoạt động:** Chuyển đổi thứ tự byte Little-Endian (CPU ARM/x86) $\leftrightarrow$ Big-Endian (Network Byte Order); mô hình trạng thái kết nối TCP 3-way handshake, tách biệt giữa `listen_fd` (chỉ đón kết nối mới) và `conn_fd` trả về từ `accept()` (dùng truyền dữ liệu riêng với từng client); lỗi `Address already in use` (`TIME_WAIT`) và cách xử lý bằng `SO_REUSEADDR` (hoặc `unlink()` với Unix Socket).
- **Câu lệnh & POSIX API (`<sys/socket.h>`, `<netinet/in.h>`, `<arpa/inet.h>`, `<sys/un.h>`):**
  - CLI: `ss -tulnp`, `netstat -anp`, `nc` (`netcat`), `ip addr`, `tcpdump`.
  - API: `socket()`, `setsockopt(SO_REUSEADDR)`, `bind()`, `listen()`, `accept()`, `connect()`, `send()`/`recv()`, `sendto()`/`recvfrom()`, `htons()`, `htonl()`, `ntohs()`, `ntohl()`, `inet_pton()`, `inet_ntop()`, `select()`/`poll()`.
- **Ví dụ thực hành (Mini-Project Chat Application):** Xây dựng ứng dụng Chat ngang hàng (Peer-to-Peer) đa luồng qua TCP/IP hỗ trợ CLI: `help`, `myip`, `myport`, `connect <ip> <port>`, `list`, `terminate <id>`, `send <id> <msg>`, `exit`.

#### 8. Buổi 8: IPC Pipe & Named Pipe / FIFO (Video `#11` — `1:49:11`)
- **Khái niệm & Kiến trúc:** Bộ đệm vòng một chiều (Unidirectional Byte Stream, mặc định 64KB) trong không gian Kernel; phân biệt **Anonymous Pipe** (chỉ dùng cho tiến trình có quan hệ huyết thống Cha–Con qua kế thừa `fd[2]`) và **Named Pipe / FIFO** (có đường dẫn file loại `p` trên VFS giúp mọi tiến trình độc lập mở đọc/ghi).
- **Cơ chế hoạt động:** Quy tắc đóng đầu `fd` không sử dụng ngay sau `fork()` để nhận đúng tín hiệu `EOF` (`read() == 0`) và `SIGPIPE`; thiết kế giao tiếp hai chiều (Full-Duplex) bằng 2 đường Pipe riêng biệt (`parent_to_child[2]` và `child_to_parent[2]`); tính nguyên tử khi ghi $\le$ `PIPE_BUF` (4096B); hành vi blocking khi `open()` FIFO.
- **Câu lệnh & POSIX API:** CLI `mkfifo /tmp/myfifo`, toán tử đường ống shell `cmd1 | cmd2`; API `pipe(int pipefd[2])`, `pipe2(pipefd, O_NONBLOCK | O_CLOEXEC)`, `dup2()` (chuyển hướng `stdin`/`stdout`), `popen()`, `mkfifo(pathname, mode)`.
- **Ví dụ thực hành:** Truyền thông điệp Cha $\rightarrow$ Con; chuỗi pipeline 3 tiến trình nối tiếp (`Parent` $\rightarrow$ `Child 1` xử lý chuỗi $\rightarrow$ `Child 2` xuất kết quả); giao tiếp 2 tiến trình độc lập Producer–Consumer qua `/tmp/fifo`.

#### 9. Buổi 9: IPC Message Queues (Video `#12` `5:22` + `#13` `44:02` + `#14` `1:07:39`)
- **Khái niệm & Kiến trúc:** Cơ chế truyền thông điệp theo gói (Message-oriented, giữ nguyên biên bản tin) được lưu trữ dạng danh sách liên kết trong Kernel; so sánh toàn diện **System V Message Queue** và **POSIX Message Queue**.
- **Cơ chế hoạt động:** System V lọc gói tin theo trường `long mtype` trong khi POSIX sắp xếp hàng đợi theo **độ ưu tiên (`msg_prio`)** — tin nhắn có `msg_prio` lớn nhất luôn được `mq_receive()` rút ra trước; quản lý POSIX queue dưới dạng virtual filesystem `/dev/mqueue`; cơ chế thông báo bất đồng bộ `mq_notify()`.
- **Câu lệnh & API:**
  - CLI: `ipcs -q`, `ipcrm -q <msqid>`, `ls -l /dev/mqueue`, `/proc/sys/fs/mqueue/*`.
  - System V (`<sys/msg.h>`): `ftok()`, `msgget()`, `msgsnd()`, `msgrcv()`, `msgctl(IPC_RMID)`.
  - POSIX (`<mqueue.h>`, link với `-lrt`): `mq_open()`, `mq_send()`, `mq_timedsend()`, `mq_receive()`, `mq_timedreceive()`, `mq_getattr()`, `mq_setattr()`, `mq_close()`, `mq_unlink()`.
- **Ví dụ thực hành:** Gửi/nhận struct dữ liệu cảm biến có phân mức ưu tiên cảnh báo; giao tiếp hai chiều bằng 2 POSIX Message Queues và pipeline 3 tiến trình xử lý chuỗi.

#### 10. Buổi 10: IPC Shared Memory (Video `#15` `11:42` + `#16` `31:04` + `#17` `1:10:27`)
- **Khái niệm & Kiến trúc:** Cơ chế IPC có tốc độ cao nhất (**Zero-Copy**) nhờ phần cứng **MMU** ánh xạ cùng một vùng trang RAM vật lý vào không gian địa chỉ ảo của nhiều tiến trình khác nhau; phân biệt File-backed Mapping, Anonymous Mapping, **System V Shared Memory** và **POSIX Shared Memory (`/dev/shm`)**.
- **Cơ chế hoạt động:** Quá trình tạo đối tượng bộ nhớ chia sẻ trên `tmpfs` (`shm_open`), ấn định kích thước (`ftruncate`) và ánh xạ vào dải địa chỉ ảo (`mmap` với cờ `MAP_SHARED` vs `MAP_PRIVATE`); phân tích lý do Shared Memory không tự đồng bộ và bắt buộc phải kết hợp Semaphore/Mutex.
- **Câu lệnh & API:**
  - CLI: `ipcs -m`, `ipcrm -m <shmid>`, `ls -lh /dev/shm`.
  - System V (`<sys/shm.h>`): `shmget()`, `shmat()`, `shmdt()`, `shmctl(IPC_RMID)`.
  - POSIX (`<sys/mman.h>`, `-lrt`): `shm_open()`, `ftruncate()`, `mmap()`, `munmap()`, `msync()`, `shm_unlink()`.
- **Ví dụ thực hành:** Trao đổi cấu trúc dữ liệu lớn giữa hai tiến trình hoàn toàn độc lập (`writer.c` và `reader.c`) qua `/dev/shm`.

#### 11. Buổi 11: IPC Semaphores (Video `#18` `11:08` + `#19` `22:53` + `#20` `1:11:28`)
- **Khái niệm & Kiến trúc:** Cơ chế biến đếm nguyên tử của Kernel (`wait`/`P` giảm biến đếm hoặc ngủ; `post`/`V` tăng biến đếm và đánh thức); phân biệt **Binary Semaphore** vs **Counting Semaphore**; phân biệt **Named Semaphore** (`/dev/shm/sem.*` cho các process độc lập) vs **Unnamed Memory-based Semaphore** (`sem_t` đặt trực tiếp bên trong vùng Shared Memory với `pshared = 1`).
- **Câu lệnh & API (`<semaphore.h>`, `-pthread`):** `sem_open()`, `sem_close()`, `sem_unlink()`, `sem_init(&sem, pshared, value)`, `sem_wait()`, `sem_trywait()`, `sem_timedwait()`, `sem_post()`, `sem_getvalue()`, `sem_destroy()`; System V `semget`/`semop`/`semctl` & cờ chống treo `SEM_UNDO`.
- **Ví dụ thực hành & Final Project Giai đoạn 1 (`Sensor Monitoring System`):**
  - Giải bài toán Producer–Consumer liên tiến trình hoàn chỉnh kết hợp **POSIX Shared Memory + 3 Semaphores (`sem_empty`, `sem_full`, `sem_mutex`)**.
  - Đồ án tổng hợp User Space: Hệ thống **Sensor Gateway** đa tiến trình + đa luồng: *Main Process* gồm 3 luồng (*Connection Manager* nhận TCP từ các node cảm biến, *Data Manager* tính trung bình trượt, *Storage Manager* lưu SQLite) đồng bộ qua Shared Ring Buffer (`sbuffer`), giao tiếp với *Log Process* con thông qua **FIFO** để ghi file `gateway.log` kèm timestamp.

#### 12. Buổi 12: Review Code 02 and AI (Video `#21` — `1:26:45`)
- **Nội dung đào tạo:** Audit kiến trúc và code của đồ án Chat App & Sensor Gateway (xử lý ngắt kết nối TCP đột ngột, tránh deadlock khi đóng hệ thống, giải phóng sạch `/dev/shm` và `/dev/mqueue` khi nhận `SIGINT`); hướng dẫn phương pháp sử dụng AI đúng chuẩn kỹ sư nhúng (dùng AI để tra cứu manpage/API, sinh test cases, phân tích log lỗi, tuyệt đối không copy-paste mù quáng khi chưa hiểu cơ chế Kernel/Hardware bên dưới).

---

### Nhóm C — Yocto Project, Device Tree & Phát Triển Linux Device Driver (Buổi 13 → Buổi 21)

#### 13. Buổi 13: Yocto Project 01 (Video `#22` — `2:06:52`)
- **Khái niệm & Kiến trúc:** Lý do các sản phẩm công nghiệp không dùng Ubuntu/Raspbian cài sẵn mà phải tự xây dựng Custom Linux OS bằng **Yocto Project**; kiến trúc **Poky**, **OpenEmbedded-Core (`meta`)**, **Meta-OpenEmbedded (`meta-oe`, `meta-python`, `meta-networking`)**, **BSP Layer (`meta-raspberrypi`)**, **BitBake Engine**, **Recipes (`.bb` / `.bbappend`)** và kết quả xuất ra tại `tmp/deploy/images/`.
- **Cơ chế hoạt động:** Sự tương thích giữa phiên bản Host OS (Ubuntu 22.04) và nhánh phát hành (branch: *kirkstone* / *scarthgap*) của các repo Yocto; quy trình khởi tạo môi trường build bằng `source oe-init-build-env`; vai trò bộ đệm `downloads` (`DL_DIR`) và `sstate-cache` (`SSTATE_DIR`).
- **Câu lệnh & File cấu hình thực hành:**
  - Clone hệ sinh thái layer: `git clone git://git.yoctoproject.org/poky`, `git clone https://github.com/openembedded/meta-openembedded.git`, `git clone git://git.yoctoproject.org/meta-raspberrypi` (checkout cùng branch).
  - Thêm layer: `bitbake-layers add-layer ../meta-openembedded/meta-oe ../meta-raspberrypi` (cập nhật `build/conf/bblayers.conf`).
  - Chỉnh `build/conf/local.conf`: đặt `MACHINE = "raspberrypi0-wifi"`, bật UART console (`ENABLE_UART = "1"`), bật I2C/SPI/SSH (`IMAGE_FEATURES += "ssh-server-openssh"`, `IMAGE_INSTALL:append = " i2c-tools spidev-test ..."`), giới hạn `BB_NUMBER_THREADS` & `PARALLEL_MAKE` tránh tràn RAM WSL2.
  - Build & Flash thẻ nhớ SD: `bitbake core-image-minimal` (hoặc `core-image-base`), ghi file `.wic.bz2` bằng `bmaptool` / BalenaEtcher / `dd` và đăng nhập qua UART `CP210x` / SSH Wi-Fi.

#### 14. Buổi 14: Kernel Module (Video `#23` — `1:57:30`)
- **Khái niệm & Kiến trúc:** Phân tách không gian Kernel Space vs User Space; cơ chế **Loadable Kernel Module (LKM — `.ko`)** cho phép mở rộng tính năng/driver vào nhân Linux đang chạy mà không cần biên dịch lại toàn bộ Kernel image hay khởi động lại board; cấu trúc cây mã nguồn Linux Kernel thực tế (`drivers/input/mouse`, `Kconfig`, `Makefile`).
- **Cơ chế hoạt động:** Vòng đời nạp (`insmod` $\rightarrow$ thực thi hàm đăng ký qua `module_init`) và gỡ (`rmmod` $\rightarrow$ thực thi hàm dọn dẹp qua `module_exit`); hệ thống log vòng của nhân (`printk` với các mức `KERN_INFO`, `KERN_ERR`, `pr_info`, `pr_err`); truyền tham số động lúc nạp module (`module_param`); sử dụng trực tiếp cây Kernel build directory nằm trong `poky/build/tmp/work/raspberrypi0_wifi-.../linux-raspberrypi/` để cross-compile module `.ko` khớp tuyệt đối `vermagic` với Kernel trên board.
- **Câu lệnh, Kbuild Makefile & Kernel API (`<linux/module.h>`, `<linux/init.h>`, `<linux/kernel.h>`):**
  - Kbuild: `obj-m += hello_kmod.o` kết hợp lệnh `make -C $(KERNEL_SRC) ARCH=arm CROSS_COMPILE=arm-poky-linux-gnueabi- M=$(PWD) modules`.
  - CLI trên board: `insmod hello.ko`, `rmmod hello`, `lsmod`, `modinfo hello.ko`, `modprobe`, `dmesg -w`.
  - Metadata bắt buộc: `MODULE_LICENSE("GPL")`, `MODULE_AUTHOR(...)`, `MODULE_DESCRIPTION(...)`.

#### 15. Buổi 15: Character Device Driver (Video `#24` `25:51` + `#25` `1:30:36`)
- **Khái niệm & Kiến trúc:** Bản chất Character Device truy xuất luồng byte trực tiếp không qua bộ đệm khối; cơ chế định danh cặp số **Major Number** (xác định Driver) và **Minor Number** (xác định thiết bị vật lý cụ thể) đóng gói trong kiểu `dev_t` (`MAJOR(dev)`, `MINOR(dev)`, `MKDEV(ma, mi)`).
- **Cơ chế hoạt động:** Luồng đi chi tiết từ ứng dụng gọi `open("/dev/my_cdev", O_RDWR)` $\rightarrow$ System Call Interface $\rightarrow$ VFS tra cứu `inode->i_cdev` $\rightarrow$ gọi bảng con trỏ hàm **`struct file_operations`** của driver; tự động phát sự kiện `uevent` qua `/sys/class/` để daemon `udev`/`mdev` tạo node `/dev/my_cdev` thay cho lệnh `mknod` thủ công; nguyên tắc bảo mật bộ nhớ bắt buộc dùng `copy_from_user()` / `copy_to_user()`.
- **Kernel API (`<linux/fs.h>`, `<linux/cdev.h>`, `<linux/device.h>`, `<linux/uaccess.h>`):**
  - Cấp phát & hủy số hiệu: `alloc_chrdev_region()` (khuyến nghị) / `register_chrdev_region()`, `unregister_chrdev_region()`.
  - Tạo node tự động: `class_create()`, `device_create()`, `device_destroy()`, `class_destroy()`.
  - Đăng ký thao tác file: `cdev_init()`, `cdev_add()`, `cdev_del()`, hiện thực `.open`, `.release`, `.read`, `.write`, `.unlocked_ioctl`.
- **Ví dụ thực hành:** Viết Character Driver quản lý bộ đệm dữ liệu trong Kernel RAM (`kmalloc`/`kzalloc`), viết app C trên User Space mở `/dev/my_cdev` để ghi dữ liệu xuống, đọc ngược lại và điều khiển qua `ioctl`.

#### 16. Buổi 16: GPIO Legacy — Register-Level Memory-Mapped I/O (Video `#26` `1:41` + `#27` `51:22`)
- **Khái niệm & Kiến trúc:** Phát triển GPIO Driver ở tầng thấp nhất (trực tiếp thao tác thanh ghi phần cứng của SoC như lập trình vi điều khiển STM32 nhưng chạy trong môi trường có MMU của Linux Kernel).
- **Cơ chế hoạt động:** Hướng dẫn cách đọc **Broadcom BCM2835 ARM Peripherals Datasheet** (đối chiếu với Reference Manual của STM32F10x): phân biệt địa chỉ Bus (`0x7E200000`) trong tài liệu và địa chỉ Vật lý ARM (`0x20200000` trên RPi Zero W / BCM2835); vì Kernel bật MMU nên không thể gán thẳng con trỏ vào địa chỉ vật lý mà bắt buộc ánh xạ sang địa chỉ ảo Kernel bằng **`ioremap(GPIO_BASE, size)`**; cấu hình 3 bit chọn chức năng Input/Output trong thanh ghi `GPFSELn`, xuất mức cao bằng `GPSET0`, kéo mức thấp bằng `GPCLR0` và đọc trạng thái chân qua `GPLEV0`.
- **Kernel API (`<linux/io.h>`):** `ioremap()`, `iounmap()`, `iowrite32()` / `writel()`, `ioread32()` / `readl()`, thao tác mặt nạ bit (`|=`, `&= ~`).
- **Ví dụ thực hành:** Viết Character Driver `/dev/led_legacy` điều khiển bật/tắt đèn LED thực tế nối vào chân GPIO của Raspberry Pi Zero W khi gõ `echo 1 > /dev/led_legacy` và `echo 0 > /dev/led_legacy`; đồng thời phân tích nhược điểm chí mạng của cách này (phụ thuộc cứng vào SoC, dễ xung đột với các driver khác cùng sửa thanh ghi).

#### 17. Buổi 17: GPIO Subsystem — Integer-Based Interface (Video `#28` — `1:40:17`)
- **Khái niệm & Kiến trúc:** Chuyển từ thao tác thanh ghi thô sang sử dụng **Linux GPIO Subsystem (`gpiolib`)** giao diện số nguyên (`<linux/gpio.h>`), giúp cùng một mã nguồn driver chạy được trên nhiều dòng chip khác nhau mà không cần biết địa chỉ thanh ghi `GPFSEL`/`GPSET`.
- **Cơ chế hoạt động:** Quản lý quyền chiếm giữ chân GPIO trong Kernel tránh xung đột (`gpio_request`); lưu ý trên Linux Kernel mới (như `6.12` của RPi Zero W) số hiệu GPIO base có thể bị dịch (ví dụ bắt đầu từ `512` thay vì `0`, kiểm tra qua `/sys/kernel/debug/gpio`); ánh xạ chân GPIO sang ngắt phần cứng (`gpio_to_irq`) để bắt sự kiện nhấn nút thay vì polling.
- **Kernel API (`<linux/gpio.h>`, `<linux/interrupt.h>`):** `gpio_is_valid()`, `gpio_request()`, `gpio_free()`, `gpio_direction_output()`, `gpio_direction_input()`, `gpio_set_value()`, `gpio_get_value()`, `gpio_set_debounce()`, `gpio_to_irq()`, `request_irq()`, `free_irq()`.
- **Ví dụ thực hành:** Viết driver điều khiển LED và bắt ngắt sườn xuống của nút nhấn cơ học gắn trên RPi Zero W để đảo trạng thái LED và ghi log vào `dmesg`.

#### 18. Buổi 18: Device Tree (Video `#29` — `2:10:25`)
- **Khái niệm & Kiến trúc:** Lý do ra đời của **Device Tree** trong kiến trúc ARM Linux (tách hoàn toàn phần mô tả phần cứng của từng board ra khỏi mã nguồn C của Kernel); cấu trúc phân cấp `.dtsi` (`bcm283x.dtsi`, `bcm2708.dtsi` cấp SoC) $\rightarrow$ `.dts` (`bcm2708-rpi-zero-w.dts` cấp Board) $\rightarrow$ biên dịch qua `dtc` thành `.dtb` nạp lúc boot; kiến trúc **Platform Bus (`platform_device` $\leftrightarrow$ `platform_driver`)**.
- **Cơ chế hoạt động:** Quy tắc cú pháp Node, Label & Phandle (`&gpio`), các thuộc tính chuẩn (`compatible`, `reg`, `#address-cells`, `#size-cells`, `status = "okay"/"disabled"`, `pinctrl-0`, `interrupt-parent`, `interrupts`); cơ chế Kernel tự động so khớp chuỗi `compatible` trong `.dtb` với mảng `struct of_device_id` trong driver để kích hoạt hàm **`probe(struct platform_device *pdev)`**.
- **Câu lệnh & API thực chiến:**
  - Dịch ngược `.dtb` ra `.dts` để kiểm tra cấu trúc tổng thành sau khi gộp các `.dtsi`: `dtc -I dtb -O dts -o original.dts bcm2708-rpi-zero-w.dtb`.
  - Biên dịch riêng Device Tree từ cây build của Yocto mà không cần chạy lại cả image:
    `make -C <yocto_kernel_src> ARCH=arm CROSS_COMPILE=arm-poky-linux-gnueabi- O=<yocto_kernel_build> dtbs`
  - Kiểm tra Device Tree đang chạy thực tế trên RPi Zero W: `ls /proc/device-tree/`.
  - Kernel API (`<linux/platform_device.h>`, `<linux/of.h>`, `<linux/mod_devicetable.h>`): `struct platform_driver`, `module_platform_driver()`, `MODULE_DEVICE_TABLE(of, ...)`, `of_property_read_u32()`, `of_property_read_string()`, `platform_get_resource()`, `platform_get_irq()`.

#### 19. Buổi 19: GPIO Subsystem — Descriptor-Based Interface (Video `#30` — `1:44:52`)
- **Khái niệm & Kiến trúc:** Chuẩn công nghiệp bắt buộc trên Linux Kernel hiện đại (`<linux/gpio/consumer.h>`): loại bỏ hoàn toàn số nguyên GPIO hardcode (giải quyết triệt để bài toán board phần cứng đổi từ Revision V1 sang V2 thay đổi sơ đồ chân mà không cần sửa code C của driver), thay thế bằng con trỏ **`struct gpio_desc *`** gắn liền với node trong Device Tree.
- **Cơ chế hoạt động:** Khai báo thuộc tính `<prefix>-gpios = <&gpio 17 GPIO_ACTIVE_HIGH>;` trong `.dts`; cơ chế **Logical State vs Physical Voltage** (gọi `gpiod_set_value(desc, 1)` nghĩa là *Bật tính năng*, nếu Device Tree cấu hình `GPIO_ACTIVE_LOW` thì Kernel tự động xuất `0V`); quản lý vòng đời tài nguyên tự động bằng họ hàm `devm_*` tránh rò rỉ khi `probe()` lỗi hoặc `remove()`.
- **Kernel API (`<linux/gpio/consumer.h>`):** `gpiod_get()` / `devm_gpiod_get(dev, "led", GPIOD_OUT_LOW)`, `gpiod_set_value()`, `gpiod_get_value()`, `gpiod_to_irq()`, `devm_request_threaded_irq()`, `gpiod_put()`.
- **Ví dụ thực hành:** Viết custom node trong `bcm2708-rpi-zero-w.dts`, build lại `.dtb` chép vào phân vùng `/boot` của thẻ nhớ RPi Zero W, và viết Platform Driver dùng `devm_gpiod_get()` điều khiển phần cứng hoàn chỉnh.

#### 20. Buổi 20: I2C Device Driver (5 Videos `#31` → `#35` — Tổng thời lượng `2:01:52`)
- **Khái niệm & Kiến trúc:**
  - Giao thức vật lý I2C: 2 dây `SDA` & `SCL` cấu trúc Open-Drain có điện trở kéo lên, điều kiện `START` / `STOP` / `Repeated START`, khung địa chỉ 7-bit + bit `R/W`, xung xác nhận `ACK/NACK`.
  - Kiến trúc 3 tầng của Linux I2C Subsystem: **I2C Adapter/Controller Driver** (`i2c-bcm2835` của hãng SoC quản lý phần cứng Master) $\leftrightarrow$ **I2C Core** $\leftrightarrow$ **I2C Client Driver** (phần kỹ sư nhúng tự viết cho IC ngoại vi gắn trên bus).
- **Cơ chế hoạt động & Các bước phát triển thực tế trên RPi Zero W:**
  1. Đọc Datasheet của IC điều khiển màn hình **OLED SSD1306** (địa chỉ Slave `0x3C`, Control Byte `0x00` cho Command Stream và `0x40` cho Graphic Data RAM, chuỗi lệnh khởi tạo Charge Pump, Contrast, Page/Column Addressing).
  2. Chỉnh sửa Device Tree (`bcm2708-rpi-zero-w.dts`): kích hoạt node `&i2c1 { status = "okay"; clock-frequency = <100000>; ... }` và khai báo node con `ssd1306@3c { compatible = "training,ssd1306-i2c"; reg = <0x3c>; };`, sau đó biên dịch ra `custom-rpi-zero-w-ssd1306-i2c.dtb`.
  3. Viết Kernel Driver `ssd1306_i2c_driver.c`: đăng ký `struct i2c_driver` (`module_i2c_driver`), khớp `of_match_table`, hiện thực hàm `probe()` khởi tạo màn hình qua `i2c_master_send()` / `i2c_transfer()`, đồng thời tạo Character Device `/dev/ssd1306_oled` để nhận chuỗi ký tự từ User Space (`ssd1306_i2c_test.c`) và render font chữ pixel lên màn hình OLED.
- **Câu lệnh & API (`<linux/i2c.h>`):** `i2cdetect -y 1`, `struct i2c_driver`, `struct i2c_client`, `struct i2c_msg`, `i2c_master_send()`, `i2c_master_recv()`, `i2c_transfer()`, `i2c_smbus_read_byte_data()`, `i2c_smbus_write_byte_data()`.

#### 21. Buổi 21: SPI Device Driver (5 Videos `#36` → `#40` — Tổng thời lượng `1:48:55`)
- **Khái niệm & Kiến trúc:**
  - Giao thức vật lý SPI: 4 đường tín hiệu `SCLK`, `MOSI`, `MISO`, `CS` (mỗi Slave một chân Chip Select riêng), cơ chế dịch bit đồng thời Full-Duplex qua cặp Shift Register, phân tích biểu đồ xung của **4 chế độ SPI Mode 0, 1, 2, 3** dựa trên `CPOL` (Clock Polarity) và `CPHA` (Clock Phase).
  - Kiến trúc Linux SPI Subsystem: **SPI Controller Driver** (`spi-bcm2835`) $\leftrightarrow$ **SPI Core** $\leftrightarrow$ **SPI Protocol/Client Driver** (`struct spi_driver`).
- **Cơ chế hoạt động & Các bước phát triển thực tế trên RPi Zero W:**
  1. Phân tích phần cứng module **Waveshare 0.96" OLED 4-wire SPI (`SSD1306`)**: ngoài các chân bus SPI (`CLK`, `DIN/MOSI`, `CS`), module cần thêm 2 chân điều khiển GPIO phụ là **`RES` (Reset)** và **`D/C` (Data/Command Select: mức `0` báo byte đang gửi trên SPI là Lệnh, mức `1` báo là Dữ liệu hiển thị)** — minh họa hoàn hảo sự kết hợp giữa **SPI Subsystem + GPIO Descriptor Subsystem + Device Tree** trong cùng một Driver!
  2. Khai báo Device Tree trong node `&spi0`: vô hiệu hóa node `spidev@0` mặc định đang chiếm chân `CE0` để nhường `reg = <0>` cho node custom OLED SPI, cấu hình `spi-max-frequency`, `dc-gpios` và `reset-gpios`.
  3. Viết `struct spi_driver` (`module_spi_driver`): trong `probe(struct spi_device *spi)` cấu hình `spi->mode = SPI_MODE_0`, `spi->bits_per_word = 8`, `spi_setup(spi)`, xin cấp phát `dc` và `reset` GPIO bằng `devm_gpiod_get()`, đóng gói dữ liệu bằng `spi_write()` / `struct spi_transfer` + `struct spi_message` + `spi_sync()` để xóa màn hình, hiển thị văn bản/đồ họa từ ứng dụng User Space và dọn dẹp sạch trong `remove()`.

---

# PHẦN 3: Bảng Mapping Tổng Quan (`Meeting Note` ↔ `YouTube Playlist` ↔ `Kiến Thức Bổ Sung`)

Bảng đối chiếu dưới đây ánh xạ trực tiếp **toàn bộ 16 chủ đề kỹ thuật & lỗ hổng năng lực** phát hiện trong buổi Audit (`mettingnote.md`) sang **các video tương ứng trong Playlist `EMB_LINUX`**, đánh giá khách quan mức độ bao phủ của khóa học và chỉ rõ phần kiến thức chuyên sâu cần bổ sung để đáp ứng yêu cầu thực tế dự án:

| Chủ đề / Lỗ hổng từ Meeting Note | Video tương ứng trong Playlist | Mức độ bao phủ | Kiến thức cần bổ sung thêm |
| :--- | :--- | :---: | :--- |
| **1. Kiến trúc 3 tầng Linux, VFS & Cơ chế cầu nối User Space ↔ Kernel Space** *(Minh chưa nắm chi tiết User Space & VFS)* | **Buổi 1** (`#41`), **Buổi 2 File System** (`#01`), **Buổi 14 Kernel Module** (`#23`), **Buổi 15.1–15.2 Char Driver** (`#24`, `#25`) | **Đầy đủ (~90%)** | Bổ sung luồng chuyển ngữ cảnh phần cứng ARM (`SVC` instruction: `EL0` $\rightarrow$ `EL1` Exception Vector Table), cơ chế `Page Cache` / `Dirty Pages` và ép đồng bộ xuống Flash bằng `fsync()`/`fdatasync()` chống lỗi khi rút nguồn đột ngột trên xe. |
| **2. Chuỗi khởi động đa tầng (`BootROM` → `SPL` / `BL1-BL2-BL31` → `U-Boot` → `Kernel`) & Can thiệp mã nguồn U-Boot** *(Dai chưa từng sửa/thêm module vào U-Boot; Hieu chưa nắm sâu firmware các tầng boot)* | **Buổi 13 Yocto 01** (`#22` — chỉ đề cập sơ lược phân vùng boot của Raspberry Pi) | **Rất thấp (~10%)** *(Do RPi Zero W dùng GPU `bootcode.bin`/`start.elf` thay vì chuẩn ARM TF-A + U-Boot điển hình)* | **Cần bổ sung toàn diện:** Kiến trúc ARM Trusted Firmware (`BL1` ROM, `BL2` SRAM init DDR, `BL31` EL3 Secure Monitor, `BL32` OP-TEE, `BL33` U-Boot); cấu trúc mã nguồn U-Boot (`cmd/`, `drivers/`, `board/`, `configs/*_defconfig`), cách viết thêm custom command `U_BOOT_CMD` và driver model (`UCLASS_*`) trong U-Boot. |
| **3. Tự cấu hình & Cross-Compile Linux Kernel độc lập ngoài Yocto** *(Minh chỉ build cả image bằng Yocto, chưa tự chạy `make menuconfig` và build riêng Kernel)* | **Buổi 14** (`#23`), **Buổi 18** (`#29`), **Buổi 20.3** (`#33` — có dùng `make -C ... dtbs` và build `.ko` dựa trên cây Kernel của Yocto) | **Một phần (~45%)** | **Cần bổ sung:** Quy trình Standalone Kernel Build hoàn chỉnh từ mainline/vendor git: nạp `make <board>_defconfig`, tinh chỉnh bằng `make menuconfig`, quản lý `Kconfig` & Configuration Fragments (`.cfg`), biên dịch độc lập `Image`/`zImage`, `modules`, `modules_install` (`INSTALL_MOD_PATH`), `dtbs` và nạp nhanh qua TFTP/NFS hoặc SCP để giảm thời gian vòng lặp từ hàng giờ xuống dưới 2 phút. |
| **4. Cấu trúc Yocto (`Layer`, `Recipe .bb/.bbappend`, `local.conf`, `distro.conf`) & Build độc lập từng Recipe/Kernel** *(Dai & Minh luôn build lại toàn bộ image gây tốn thời gian)* | **Buổi 13. Yocto Project 01** (`#22`) | **Một phần (~55%)** *(Mới dừng ở setup Poky, thêm layer, sửa `local.conf` và build full image lần đầu)* | **Cần bổ sung:** Phân định kiến trúc cấu hình 4 tầng (`local.conf` vs `bblayers.conf` vs `machine/*.conf` vs `distro/*.conf`); bộ lệnh BitBake tác động đơn lẻ (`bitbake virtual/kernel -c menuconfig`, `bitbake -c diffconfig`, `bitbake <pkg> -c compile -f`, `bitbake <pkg> -c cleansstate`) và quy trình phát triển nhanh với **`devtool` (`modify` / `build` / `deploy-target` / `finish`)**. |
| **5. Phân biệt Driver Build-in (`=y`) vs Module (`=m`) & Phát triển Device Driver hoàn chỉnh từ Hardware đến User Space** *(Cả Dai, Minh, Hieu chỉ bật driver có sẵn qua config)* | **Buổi 14** (`#23`), **Buổi 15.1–15.2** (`#24`–`#25`), **Buổi 16.1–16.2** (`#26`–`#27`), **Buổi 17** (`#28`), **Buổi 19** (`#30`), **Buổi 20.1–20.5** (`#31`–`#35`), **Buổi 21.1–21.5** (`#36`–`#40`) | **Rất đầy đủ (~90%)** | Bổ sung cách tích hợp driver thẳng vào cây mã nguồn Kernel (*In-tree driver*: viết file `Kconfig` với `tristate` hỗ trợ chọn `[*]` Build-in `=y` hoặc `[M]` Module `=m` và `Makefile` `obj-$(CONFIG_...)`), cơ chế `Wait Queue` (`wait_event_interruptible`), `poll`/`epoll` và viết Yocto recipe `inherit module`. |
| **6. Cấu trúc SPI Driver hoàn chỉnh (`spi_driver`, `probe`, `remove`) & Khai báo/Xử lý Ngắt (Interrupt) từ Device Tree** *(Hieu chỉ khai báo DTS bật driver có sẵn, chưa viết `probe` và gắn IRQ)* | **Buổi 17** (`#28` — có `request_irq` trên GPIO), **Buổi 18 Device Tree** (`#29`), **Buổi 21.1–21.5 SPI Driver** (`#36`–`#40`) | **Khá đầy đủ (~75%)** *(Buổi 21 dạy kỹ `spi_driver` + `probe` cho OLED SSD1306 nhưng OLED chỉ nhận dữ liệu 1 chiều, không có chân Interrupt trả về)* | **Cần bổ sung:** Kết hợp hoàn chỉnh khai báo `interrupt-parent` & `interrupts` trong node SPI của Device Tree $\rightarrow$ lấy `spi->irq` trong `probe()` $\rightarrow$ đăng ký **Threaded IRQ (`devm_request_threaded_irq`)** (vì giao tiếp `spi_sync()` có thể ngủ nên cấm gọi trong Hard IRQ Top-Half!) + kiểm tra thanh ghi `CHIP_ID` phát hiện lỗi mất kết nối phần cứng SPI + lưu ý bộ nhớ DMA-safe (`kmalloc`, cấm dùng biến Stack cho `spi_transfer`). |
| **7. Kiến trúc Combo Module: Phân tách vật lý Wi-Fi (`SDIO`), Bluetooth (`UART` + `GPIO`) & `GNSS` riêng biệt** *(Minh & Dai mô tả đúng sơ đồ dự án; cần hiểu sâu cơ chế Firmware ↔ Driver)* | *Không có bài giảng riêng* *(Dù board RPi Zero W ở Buổi 13 dùng chính combo chip Cypress CYW43438 có Wi-Fi SDIO + BT UART)* | **Chưa có (~5%)** | **Cần bổ sung toàn diện:** Sơ đồ phần cứng và khai báo Device Tree thực tế cho Combo Chip (`mmc/sdio` node + `mmc-pwrseq` điều khiển `WL_REG_ON`, `uart` node với `bluetooth` child node `serdev` điều khiển `BT_REG_ON` & `HOST_WAKE`); cơ chế nạp firmware binary (`/lib/firmware/`) từ driver xuống RAM của chip qua SDIO/UART; kiến trúc `FullMAC` (`cfg80211`) vs `SoftMAC` (`mac80211`) và GNSS (`NMEA` qua UART/I2C + `gpsd`). |
| **8. Linux Network Stack & Bắt gói phân tích bản tin Wi-Fi IEEE 802.11 (`Authentication`, `Association`, `4-Way Handshake`) bằng `Wireshark`** *(Minh chưa từng bắt gói phân tích lỗi kết nối)* | **Buổi 7.1–7.3 Socket** (`#08`–`#10` — chỉ dạy lập trình TCP/UDP Socket ở tầng Application) | **Rất thấp (~10%)** | **Cần bổ sung toàn diện:** Luồng `sk_buff` trong Linux Network Stack; cấu trúc khung tin 802.11 Management/Control/Data; máy trạng thái kết nối Wi-Fi (State 1 $\rightarrow$ State 2 `Authentication` $\rightarrow$ State 3 `Association` $\rightarrow$ `EAPOL 4-Way Handshake`); kỹ thuật bật `Monitor Mode` bằng `iw`, bắt gói radiotap bằng `tcpdump` và bộ Display Filters + bảng giải mã Reason/Status Codes trên `Wireshark`. |
| **9. Phân định ranh giới xử lý dữ liệu trong Linux Bluetooth Stack (`Module` ↔ `Kernel` ↔ `User Space` ↔ `Application`)** *(Follow-up task của Dai & Kho)* | *Không có video trong Playlist* | **Chưa có (0%)** | **Cần bổ sung toàn diện:** Kiến trúc phân tách **Bluetooth Controller** (RF, Baseband, Link Manager trong chip) $\leftrightarrow$ giao thức **HCI UART (`H4`/`H5`/`BCSP`)** & **`serdev` driver (`hci_uart`)** $\leftrightarrow$ **Linux Kernel Bluetooth Subsystem** (`HCI Core`, `L2CAP`, `RFCOMM`, `SCO`, `SMP`) $\leftrightarrow$ **User Space BlueZ (`bluetoothd`, `obexd`, `D-Bus API`, `PipeWire/PulseAudio` cho HFP/A2DP)** $\leftrightarrow$ Application, cùng công cụ bắt gói HCI trực tiếp `btmon`. |
| **10. Phân biệt Process vs Thread, Vùng nhớ dùng chung & Các cơ chế IPC/Synchronization** *(Minh chưa thực hành User Space; Hieu cần củng cố thực hành)* | **Buổi 3 Process** (`#02`), **Buổi 4 Thread** (`#03`), **Buổi 5 Signal** (`#04`–`#05`), **Buổi 7–11 IPC** (`#08`–`#20`), **Buổi 12** (`#21`) | **Đầy đủ (100%)** | Áp dụng trực tiếp nền tảng rất mạnh sẵn có trong Playlist (Mutex, Condition Variable, Pipe/FIFO, POSIX Message Queue, Shared Memory + Semaphore) sang các bài toán giao tiếp ngoại vi thời gian thực trên board nhúng, bổ sung thêm `Priority Inheritance` (`PTHREAD_PRIO_INHERIT`) và `Robust Mutex`. |
| **11. Bài toán Kiểm thử UART Full-Duplex với mô hình Producer–Consumer & Đối chiếu toàn vẹn dữ liệu** *(Kho đặt bài toán, Hieu chưa từng triển khai thực tế)* | **Buổi 4** (`#03` — Producer-Consumer với Thread), **Buổi 8–11** (`#11`–`#20` — IPC), *nhưng chưa ghép với lập trình cổng nối tiếp UART (`termios`)* | **Một phần (~50%)** | **Cần bổ sung:** Lập trình Linux Serial/TTY Subsystem (`<termios.h>`: cấu hình Raw Mode tắt canonical/echo/xon-xoff, đặt baudrate `cfsetispeed`/`cfsetospeed`); thiết kế kiến trúc Full-Duplex không nghẽn (`TX Producer` + `RX Consumer` độc lập dùng `epoll` + Ring Buffer/IPC + đóng gói khung dữ liệu có Sequence Number & `CRC-32` để đối chiếu tự động 100% giữa Board và PC Test). |
| **12. Kiến trúc USB Host vs USB Device (`Gadget`), Quy trình Enumeration & Mount Filesystem** *(Hieu mới dùng driver USB Device có sẵn, lúng túng về Host/Enumeration/Mount)* | *Không có video trong Playlist* | **Chưa có (0%)** | **Cần bổ sung toàn diện:** So sánh phần cứng/phần mềm **USB Host Stack** (`xHCI`/`EHCI` HCD $\rightarrow$ `USB Core` $\rightarrow$ `URB` $\rightarrow$ `struct usb_driver` Class Driver) và **USB Device/Gadget Stack** (`UDC` Driver $\rightarrow$ `Gadget Core` $\rightarrow$ `ConfigFS` Composite Functions: Mass Storage, RNDIS/NCM cho CarPlay/Android Auto, ACM); chi tiết **8 bước USB Enumeration**; quy trình kiểm tra block device và `mount`/`umount` thủ công & tự động (`udev` rules / `/etc/fstab`). |
| **13. Tự viết Công cụ Kiểm thử Hệ thống (System Testing Tools) thay thế lệnh `ls`, `cat`, `dd` bằng System Calls** *(Follow-up task của Hieu)* | **Buổi 2 File System** (`#01` — dạy `open`, `read`, `write`, `lseek`, `stat`) | **Một phần (~55%)** | **Cần bổ sung:** Mở rộng sang bộ API duyệt cây thư mục (`opendir`, `readdir`, `lstat`), kiểm soát đệm phần cứng (`O_SYNC`, `O_DIRECT`, `fsync` để đo tốc độ thật của USB Flash không bị đánh lừa bởi RAM Page Cache), sinh mẫu dữ liệu ngẫu nhiên có kiểm tra mã băm/CRC để phát hiện lỗi bit-flip trên bus USB. |
| **14. Bảo mật Hệ thống & Secure Boot Chain of Trust (`BootROM` → `OTP/eFuse` → `U-Boot` → `Kernel`)** *(Dai & Hieu chưa trình bày được xuyên suốt chuỗi xác thực và lưu trữ khóa)* | *Không có video trong Playlist* | **Chưa có (0%)** | **Cần bổ sung toàn diện:** Nguyên lý mật mã bất đối xứng trong Secure Boot (ký bằng Private Key offline/HSM, xác thực bằng Public Key); cơ chế bất biến của **Hardware Root of Trust** (BootROM + đốt SHA-256 hash của Root Public Key vào **OTP/eFuse**); quy trình **U-Boot Verified Boot** ký **FIT Image (`.itb`)** chứa Kernel + DTB + Initramfs bằng `mkimage` và bảo vệ toàn vẹn RootFS lúc runtime bằng **`dm-verity`**. |

---

# PHẦN 4: Danh Mục Liệt Kê Kiến Thức Chi Tiết (Detailed Knowledge Checklist & Breakdown)

> **Quy ước đánh dấu nguồn gốc kiến thức:**
> - `[Meeting Note]`: Kiến thức, câu hỏi audit hoặc lỗ hổng thực tế được nêu trực tiếp trong `mettingnote.md`.
> - `[Playlist]`: Kiến thức, cơ chế, lệnh và API được giảng dạy trong 41 video của series `EMB_LINUX`.
> - `[Mở rộng bổ sung]`: Kiến thức kỹ thuật chuyên sâu do Senior Mentor bổ sung để lấp đầy hoàn toàn các khoảng trống giữa Playlist và yêu cầu dự án thực chiến.

---

## Domain 1: Build System C, Kiến Trúc Linux, VFS & Quy Trình Khởi Động (Boot Process)

### 1.1. Quy trình Biên dịch C, Thư viện & GNU Make
- **4 giai đoạn biên dịch mã nguồn C sang nhị phân ELF** `[Playlist - Buổi 1]`
  - **Bản chất:** Quá trình chuyển đổi mã nguồn ngôn ngữ bậc cao `.c` thành tệp thực thi máy định dạng **ELF (Executable and Linkable Format)** thông qua chuỗi công cụ Toolchain (`cpp`, `cc1`, `as`, `ld`).
  - **Cơ chế hoạt động:** (1) *Preprocessing (`-E`)* mở rộng `#include`, thay thế `#define` macro và cắt bỏ comment tạo file `.i`; (2) *Compilation (`-S`)* phân tích cú pháp, tối ưu hóa và dịch `.i` sang hợp ngữ Assembly `.s` theo kiến trúc tập lệnh đích (x86_64 hoặc ARM); (3) *Assembly (`-c`)* dịch `.s` sang mã máy nhị phân dạng Relocatable Object `.o` chứa các bảng ký hiệu chưa giải quyết địa chỉ; (4) *Linking* ghép các file `.o` cùng thư viện ngoài, phân bổ địa chỉ ảo cho các phân đoạn (`.text`, `.data`, `.bss`) tạo ra file thực thi cuối cùng.
  - **Khi nào dùng:** Khi cần debug lỗi macro phức tạp (xem file `.i`), tối ưu hóa kích thước/hiệu năng hợp ngữ (`.s`) hoặc xử lý lỗi `undefined reference` ở bước Linking.
  - **Lệnh minh họa:**
    ```bash
    arm-poky-linux-gnueabi-gcc -E main.c -o main.i
    arm-poky-linux-gnueabi-gcc -S main.i -o main.s
    arm-poky-linux-gnueabi-gcc -c main.s -o main.o
    arm-poky-linux-gnueabi-gcc main.o -o app_target
    ```
- **Thư viện Tĩnh (`Static Library .a`) vs Thư viện Chia sẻ (`Shared Library .so`)** `[Playlist - Buổi 1]`
  - **Bản chất:** Hai phương thức đóng gói mã máy dùng lại. Thư viện tĩnh (`.a`) là tập hợp các file `.o` nén lại bằng công cụ `ar`; thư viện động (`.so`) là tệp ELF độc lập vị trí (`Position-Independent Code - PIC`) được nạp vào RAM lúc runtime.
  - **Cơ chế hoạt động:** Với `.a`, Linker sao chép toàn bộ mã máy của các hàm được gọi nhúng thẳng vào trong file thực thi (tăng kích thước file, cập nhật thư viện phải biên dịch lại app, nhưng chạy độc lập không sợ thiếu thư viện). Với `.so`, file thực thi chỉ lưu bảng tham chiếu (`PLT/GOT`); khi khởi chạy, trình `ld-linux.so` mới tìm file `.so` trên hệ thống ánh xạ vào vùng `mmap` để nhiều tiến trình dùng chung duy nhất 1 bản vật lý trên RAM.
  - **Khi nào dùng:** Dùng `.a` cho công cụ cứu hộ/initramfs tối giản hoặc môi trường hạn chế phụ thuộc; dùng `.so` cho toàn bộ dịch vụ User Space trên Embedded Linux để tiết kiệm Flash và DRAM.
  - **Lệnh minh họa:**
    ```bash
    # Tạo Static Library (.a)
    gcc -c src/calc.c -I./inc -o obj/calc.o && ar rcs lib/libcalc.a obj/calc.o
    # Tạo Shared Library (.so) và kiểm tra liên kết động
    gcc -c -fPIC src/calc.c -I./inc -o obj/calc.o && gcc -shared obj/calc.o -o lib/libcalc.so
    gcc main.c -I./inc -L./lib -lcalc -Wl,-rpath,'$ORIGIN/../lib' -o bin/app
    ldd bin/app
    ```
- **Tự động hóa bản dựng với GNU `Makefile`** `[Playlist - Buổi 1]`
  - **Bản chất:** Kịch bản mô tả đồ thị phụ thuộc giữa các tệp đích (`target`) và tệp nguồn (`prerequisites`) giúp tự động hóa biên dịch gia tăng (*incremental build*).
  - **Cơ chế hoạt động:** `make` đọc thời gian sửa đổi (`mtime`) trên filesystem; chỉ những file `.o` nào có file `.c` hoặc `.h` mới hơn mới được biên dịch lại. Hỗ trợ tách biến `CC`, `CFLAGS`, `LDFLAGS` để chuyển đổi tức thời giữa build trên PC và Cross-compile cho board nhúng.
  - **Khi nào dùng:** Xây dựng công cụ kiểm thử hệ thống, ứng dụng User Space và Out-of-tree Kernel Module Makefile.
  - **Code minh họa:**
    ```makefile
    CROSS_COMPILE ?=
    CC      := $(CROSS_COMPILE)gcc
    CFLAGS  := -Wall -Wextra -O2 -g -I./inc
    SRCS    := $(wildcard src/*.c)
    OBJS    := $(patsubst src/%.c,obj/%.o,$(SRCS))

    .PHONY: all clean
    all: bin/test_tool
    bin/test_tool: $(OBJS)
    	@mkdir -p bin
    	$(CC) $^ -o $@ $(LDFLAGS)
    obj/%.o: src/%.c
    	@mkdir -p obj
    	$(CC) $(CFLAGS) -c $< -o $@
    clean:
    	rm -rf obj bin
    ```

### 1.2. Kiến trúc Phân tầng Linux & Cơ chế Virtual File System (VFS)
- **Kiến trúc 3 tầng & Chế độ Đặc quyền Phần cứng (`User Space` ↔ `Kernel Space` ↔ `Hardware`)** `[Meeting Note]` `[Playlist - Buổi 14]` `[Mở rộng bổ sung]`
  - **Bản chất:** Sự phân tách phần cứng trên CPU ARM (Exception Levels: `EL0` Unprivileged cho User Space, `EL1` Privileged cho Linux Kernel, `EL2` cho Hypervisor, `EL3` cho Secure Monitor TF-A) kết hợp bộ quản lý bộ nhớ **MMU** nhằm bảo vệ hệ thống không bị ứng dụng lỗi làm treo toàn bộ thiết bị.
  - **Cơ chế hoạt động:** Ứng dụng ở `EL0` bị cấm truy cập trực tiếp thanh ghi vật lý hoặc vùng nhớ Kernel. Khi cần giao tiếp phần cứng hay cấp phát tài nguyên, ứng dụng gọi hàm bọc trong `glibc` (`open`, `read`, `ioctl`), nạp mã số System Call vào thanh ghi (`r7` trên ARM32 / `x8` trên ARM64) rồi phát lệnh ngắt mềm **`svc #0`**. CPU lập tức chuyển sang `EL1`, nhảy vào bảng Vector của Kernel, kiểm tra quyền hạn và ủy thác cho Subsystem/Driver thực thi.
  - **Khi nào dùng:** Là nền tảng tư duy cốt lõi khi phân định công việc nào nên viết ở User Space App/Daemon và công việc nào bắt buộc viết trong Kernel Driver.
  - **Lệnh kiểm tra các lời gọi hệ thống thực tế:**
    ```bash
    strace -tt -T -e trace=openat,read,write,ioctl ./my_app
    ```
- **Kiến trúc `Virtual File System (VFS)` & Liên kết 3 Bảng trong Kernel** `[Meeting Note]` `[Playlist - Buổi 2, Buổi 15]`
  - **Bản chất:** Lớp giao diện hướng đối tượng viết bằng C bên trong Linux Kernel (`fs/`), định nghĩa một hợp đồng chuẩn (`super_block`, `inode`, `dentry`, `file`, `file_operations`) để User Space thao tác đồng nhất với mọi loại hệ thống tập tin (`ext4`, `FAT32`, `squashfs`, `tmpfs`, `procfs`, `sysfs`) lẫn mọi Device Driver (`/dev/*`).
  - **Cơ chế hoạt động:** Khi tiến trình gọi `fd = open("/dev/spi_sensor", O_RDWR)`:
    1. Kernel cấp 1 chỉ số nguyên `fd` còn trống trong **FD Table** riêng của tiến trình (`current->files`).
    2. Tạo 1 đối tượng **`struct file`** mới trong **Open File Table** toàn cục (lưu `f_flags`, `f_pos`, `private_data`).
    3. Tra cứu **`struct inode`** của `/dev/spi_sensor`: thấy đây là Character Device (`S_IFCHR`) có cặp số `i_rdev = Major:Minor`, VFS tự động gán con trỏ `file->f_op` trỏ thẳng sang bảng `file_operations` mà Driver đã đăng ký với `cdev_add()`, rồi kích hoạt hàm `driver_open(inode, file)`.
  - **Khi nào dùng:** Giải thích cách dữ liệu chảy từ ứng dụng xuống Driver, hiểu vì sao `fork()` chia sẻ chung `f_pos` và vì sao đóng file/crash app thì Kernel tự động gọi `.release()` dọn tài nguyên.

### 1.3. Chuỗi Khởi Động Đa Tầng (Boot Sequence) & Làm Chủ Kernel / U-Boot Độc Lập
- **Chuỗi Khởi động SoC ARM (`BootROM` → `SPL / BL1-BL2` → `BL31 TF-A` → `U-Boot` → `Kernel` → `Init`)** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Chuỗi mồi khởi động đa giai đoạn khắc phục giới hạn phần cứng lúc mới cấp nguồn (External DRAM chưa được cấu hình nên chỉ có vài chục đến vài trăm KB Internal SRAM hoạt động).
  - **Cơ chế hoạt động:**
    - **Stage 1 (`BootROM` / `BL1`):** Khắc cứng trong silicon của SoC; đọc chân `BOOT_MODE`/eFuse để tìm thiết bị khởi động (eMMC, SD, QSPI NOR, USB Serial Downloader) và nạp Stage 2 vào Internal SRAM.
    - **Stage 2 (`U-Boot SPL` hoặc `TF-A BL2`):** Chạy trên SRAM; cấu hình PLL Clocks, Pinmux tối thiểu, UART debug sớm và quan trọng nhất là **khởi tạo & hiệu chuẩn DDR Controller ( kèm DDR PHY Firmware)** để đánh thức RAM ngoài, sau đó nạp `BL31`, `BL32` (OP-TEE nếu có) và `U-Boot Proper` (`BL33`) vào DRAM.
    - **Stage 3 (`TF-A BL31` + `U-Boot Proper`):** `BL31` trụ lại ở `EL3` cung cấp giao diện quản lý nguồn `PSCI` (bật/tắt các nhân CPU phụ, suspend/resume) và Secure Monitor; `U-Boot` chạy ở `EL2`/`EL1` Non-Secure khởi tạo mạng/USB/eMMC, đọc biến môi trường `bootcmd`/`bootargs`, nạp `Image`/`zImage` + `.dtb` (+ `initramfs`) vào DRAM rồi gọi `booti`/`bootz`/`bootm`.
    - **Stage 4 (`Linux Kernel` + `PID 1`):** Kernel tự giải nén, bật MMU, parse `.dtb`, khởi tạo Scheduler/Memory/Subsystems/Drivers, mount RootFS theo `root=...` và thực thi `/sbin/init` (`systemd` hoặc `BusyBox init`).
  - **Khi nào dùng:** Bring-up board mạch mới, debug lỗi treo trước khi lên log Kernel, tối ưu hóa thời gian khởi động (*Fast Boot* dưới 2 giây cho màn hình cam lùi ô tô).
- **Can thiệp, Cấu hình & Thêm Module/Command vào `U-Boot`** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** U-Boot bản chất được tổ chức giống hệt kiến trúc rút gọn của Linux Kernel (cũng dùng `Kconfig`, `make menuconfig`, Device Tree `arch/arm/dts/`, và `Driver Model - DM` với `UCLASS`).
  - **Cơ chế hoạt động:** Để thêm một lệnh kiểm tra phần cứng riêng lúc boot (ví dụ kiểm tra GPIO/I2C hoặc trạng thái factory reset), kỹ sư tạo file `cmd/my_board_diag.c` sử dụng macro `U_BOOT_CMD()`, khai báo biến `config CMD_MY_BOARD_DIAG` trong `cmd/Kconfig` và thêm `obj-$(CONFIG_CMD_MY_BOARD_DIAG) += my_board_diag.o` vào `cmd/Makefile`.
  - **Khi nào dùng:** Khi cần bật nguồn sớm cho màn hình Splash Screen, khởi tạo PHY mạng/USB phục vụ cập nhật firmware khẩn cấp ở bootloader hoặc kiểm tra phần cứng trước khi nạp Linux.
  - **Code & Lệnh minh họa:**
    ```c
    /* File: u-boot/cmd/board_check.c */
    #include <common.h>
    #include <command.h>
    static int do_board_check(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[]) {
        printf("Board Hardware Revision Check: OK\n");
        return CMD_RET_SUCCESS;
    }
    U_BOOT_CMD(bcheck, 1, 1, do_board_check, "Run custom board hardware check", "");
    ```
    ```bash
    make ARCH=arm CROSS_COMPILE=aarch64-linux-gnu- <myboard>_defconfig
    make ARCH=arm CROSS_COMPILE=aarch64-linux-gnu- menuconfig
    make ARCH=arm CROSS_COMPILE=aarch64-linux-gnu- -j$(nproc)
    ```
- **Tự cấu hình (`menuconfig`) và Cross-Compile Linux Kernel Độc lập ngoài Yocto** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Tách riêng quy trình biên dịch nhân Linux ra khỏi hệ thống đóng gói Yocto khổng lồ bằng cách dùng trực tiếp Cross-Toolchain (hoặc SDK xuất từ Yocto `bitbake -c populate_sdk`).
  - **Cơ chế hoạt động:** Hệ thống `Kbuild` đọc file `.config` (sinh ra từ `arch/<arch>/configs/<board>_defconfig` và chỉnh sửa trực quan qua `make menuconfig`). Các tùy chọn dạng `bool` chỉ cho phép `[*]` (`=y`, nhúng thẳng vào `Image`) hoặc `[ ]` (`is not set`); các tùy chọn dạng `tristate` cho phép thêm `[M]` (`=m`, xuất ra file module rời `.ko`).
  - **Khi nào dùng:** Khi phát triển/debug Kernel, tinh chỉnh cấu hình driver Wi-Fi/SPI/USB hàng chục lần mỗi ngày mà chỉ muốn tốn 15–30 giây biên dịch lại rồi đẩy file `Image`/`.dtb`/`.ko` qua SCP/TFTP sang board.
  - **Lệnh minh họa chuẩn:**
    ```bash
    # Nạp môi trường SDK Toolchain (hoặc chỉ định trực tiếp CROSS_COMPILE)
    export ARCH=arm64
    export CROSS_COMPILE=aarch64-poky-linux-

    # 1. Nạp cấu hình gốc của board và mở giao diện tinh chỉnh menuconfig
    make defconfig          # (Với ARM32 RPi Zero W: ARCH=arm make bcmrpi_defconfig)
    make menuconfig         # Nhấn '/' để tìm kiếm nhanh tên CONFIG_*

    # 2. Biên dịch riêng Kernel Image, Device Tree Blob và Loadable Modules
    make Image -j$(nproc)   # (Với ARM32 dùng zImage)
    make dtbs -j$(nproc)
    make modules -j$(nproc)

    # 3. Xuất toàn bộ cây module .ko ra thư mục tạm để đồng bộ sang RootFS của board
    make modules_install INSTALL_MOD_PATH=/tmp/rootfs_mods
    ```

---

## Domain 2: Yocto Project, BitBake & Quản Lý Cấu Hình Phân Tầng

### 2.1. Kiến trúc Layer, Metadata & Các File Cấu Hình Hệ Thống
- **Phân tầng cấu hình trong Yocto: `bblayers.conf` vs `local.conf` vs `machine.conf` vs `distro.conf` vs `image.bb`** `[Meeting Note]` `[Playlist - Buổi 13]` `[Mở rộng bổ sung]`
  - **Bản chất:** Yocto tách bạch triệt để 4 câu hỏi thiết kế hệ thống vào 4 nhóm file cấu hình khác nhau thay vì dồn hết vào `local.conf`:
    1. **`build/conf/bblayers.conf` (*Dùng những Layer nào?*):** Liệt kê biến `BBLAYERS` trỏ tới đường dẫn các layer (`meta`, `meta-poky`, `meta-oe`, `meta-raspberrypi`, `meta-custom`).
    2. **`conf/machine/<board>.conf` (*Chạy trên phần cứng nào?* — nằm trong BSP Layer):** Định nghĩa kiến trúc CPU/Tune, `KERNEL_DEVICETREE`, `PREFERRED_PROVIDER_virtual/kernel`, `UBOOT_MACHINE`, `MACHINE_FEATURES` (`wifi`, `bluetooth`, `usbhost`, `usbgadget`).
    3. **`conf/distro/<mydistro>.conf` (*Chính sách phần mềm toàn hệ thống là gì?* — nằm trong Distro Layer):** Quy định Init Manager (`systemd` hay `sysvinit`), thư viện C (`glibc` hay `musl`), `DISTRO_FEATURES` (`bluetooth`, `wifi`, `alsa`, `wayland`, `seccomp`).
    4. **`recipes-core/images/<my-image>.bb` (*Đóng gói những phần mềm nào vào RootFS?*):** Định nghĩa `IMAGE_INSTALL`, `IMAGE_FEATURES`, định dạng xuất file `IMAGE_FSTYPES` (`wic.bz2`, `ext4`, `tar.gz`).
    5. **`build/conf/local.conf` (*Tùy chỉnh cục bộ trên máy cá nhân của người build*):** Chọn `MACHINE`, `DISTRO`, đường dẫn dùng chung `DL_DIR` / `SSTATE_DIR`, số luồng `BB_NUMBER_THREADS` và thêm nhanh gói tạm thời lúc debug (`CORE_IMAGE_EXTRA_INSTALL`). *Lưu ý thực chiến: `local.conf` không được commit thẳng lên Git sản phẩm; cấu hình chính thức phải đưa vào Distro/Image/Machine layer!*
- **Cơ chế Recipe (`.bb`), Append (`.bbappend`) & Chuỗi Task của BitBake** `[Meeting Note]` `[Playlist - Buổi 13]`
  - **Bản chất:** BitBake phân tích hàng nghìn file `.bb` và áp chồng các file `.bbappend` có cùng tên từ các layer độ ưu tiên cao hơn (`BBFILE_PRIORITY`) để lập đồ thị phụ thuộc (`DEPENDS` lúc biên dịch và `RDEPENDS:${PN}` lúc chạy) rồi thực thi tuần tự các task.
  - **Cơ chế hoạt động của chuỗi Task chuẩn:** `do_fetch` (tải code về `DL_DIR`) $\rightarrow$ `do_unpack` (giải nén vào `${WORKDIR}`) $\rightarrow$ `do_patch` (áp các file `.patch` trong `SRC_URI`) $\rightarrow$ `do_configure` $\rightarrow$ `do_compile` $\rightarrow$ `do_install` (cài vào thư mục giả lập `${D}`) $\rightarrow$ `do_package` (chia thành gói chính `${PN}`, `${PN}-dev`, `${PN}-dbg`) $\rightarrow$ `do_rootfs` & `do_image`.

### 2.2. Kỹ Thuật Build Độc Lập Từng Thành Phần Trong Yocto (Khắc phục triệt để lỗi Build Full Image)
- **Các lệnh BitBake mục tiêu cho từng Recipe và Kernel** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** BitBake cho phép gọi trực tiếp tên của một recipe cụ thể (hoặc tên ảo `virtual/kernel`, `virtual/bootloader`) và thậm chí chỉ định chạy đúng một task đơn lẻ (`-c <task>`), giúp kiểm thử bản sửa đổi trong vài chục giây thay vì chạy lại `bitbake <full-image>`.
  - **Khi nào dùng:** Khi vừa sửa code một ứng dụng, sửa một driver hoặc đổi cấu hình Kernel trong dự án Yocto.
  - **Bộ câu lệnh thực chiến bắt buộc nằm lòng:**
    ```bash
    # 1. Cấu hình menuconfig cho Kernel ngay trong Yocto và xuất ra file fragment .cfg
    bitbake virtual/kernel -c menuconfig
    bitbake virtual/kernel -c diffconfig    # Tự động sinh file fragment.cfg chứa đúng các dòng vừa đổi!

    # 2. Chỉ biên dịch & xuất lại ảnh Kernel + DTB (ra tmp/deploy/images/<machine>/)
    bitbake virtual/kernel -c compile -f
    bitbake virtual/kernel -c deploy

    # 3. Chỉ build riêng U-Boot hoặc chỉ build riêng 1 package/driver cụ thể
    bitbake virtual/bootloader
    bitbake bluez5
    bitbake my-spi-driver

    # 4. Xóa sạch cache sstate của RIÊNG 1 recipe khi cần build sạch từ đầu recipe đó (TUYỆT ĐỐI không xóa cả thư mục tmp/!)
    bitbake my-spi-driver -c cleansstate

    # 5. Kiểm tra biến môi trường Yocto sau khi gộp mọi layer/bbappend để debug lỗi cấu hình
    bitbake -e virtual/kernel | grep ^SRC_URI=
    bitbake-layers show-appends
    ```
- **Quy trình sửa code & đẩy thẳng lên Board bằng `devtool`** `[Mở rộng bổ sung]`
  - **Bản chất:** Công cụ chính thức của Yocto giúp lập trình viên checkout mã nguồn của bất kỳ recipe nào (kể cả `virtual/kernel` hay `u-boot`) ra thư mục `build/workspace/sources/` bên ngoài `tmp/work/`, biên dịch gia tăng cực nhanh và đẩy trực tiếp file kết quả qua mạng SSH sang board đang chạy.
  - **Lệnh minh họa:**
    ```bash
    devtool modify virtual/kernel           # Trích xuất source kernel ra workspace/sources/
    # -> Mở VS Code sửa driver hoặc .dts ngay trong workspace/sources/<kernel>/
    devtool build virtual/kernel            # Chỉ biên dịch phần file vừa sửa!
    devtool deploy-target virtual/kernel root@192.168.1.50   # Copy thẳng module/image sang board test
    # Sau khi xác nhận chạy đúng, commit git và tự động xuất .patch vào layer dự án:
    devtool finish virtual/kernel ../meta-custom
    ```

---

## Domain 3: Device Driver, Device Tree, GPIO/I2C/SPI Subsystem & Xử Lý Ngắt (Interrupt)

### 3.1. Nền tảng Kernel Module, Build-in vs Module & Character Device Driver
- **Tích hợp Driver dạng `Build-in (=y)` vs `Loadable Kernel Module (=m)`** `[Meeting Note]` `[Playlist - Buổi 14]` `[Mở rộng bổ sung]`
  - **Bản chất:** Hai phương thức liên kết mã máy của driver với Linux Kernel thông qua hệ thống `Kconfig` (`tristate`).
  - **Cơ chế hoạt động & Khi nào chọn:**
    - **Build-in (`CONFIG_DRV=y`):** Mã driver được liên kết tĩnh thẳng vào trong tệp `Image`/`zImage`, khởi tạo tự động ngay trong quá trình boot thông qua các mức `initcall` (`subsys_initcall`, `module_init`/`device_initcall`). **Dùng cho:** các ngoại vi thiết yếu để mount được RootFS (eMMC/SDHCI, PMIC nguồn, Clock, Pinctrl, UART Console) hoặc các thành phần cố định cần sẵn sàng tức thì lúc khởi động.
    - **Loadable Module (`CONFIG_DRV=m`):** Biên dịch thành tệp rời `.ko` đặt tại `/lib/modules/$(uname -r)/`, chỉ nạp vào RAM khi `udev` phát hiện phần cứng tương ứng (dựa trên chuỗi `modalias` sinh từ `MODULE_DEVICE_TABLE`) hoặc khi gọi `modprobe`/`insmod`. **Dùng cho:** các driver ngoại vi lớn cần nạp firmware từ RootFS sau khi mount (như Wi-Fi SDIO, USB Gadget, SPI/Camera phụ trợ) và cực kỳ thuận tiện trong quá trình phát triển driver (`rmmod` $\rightarrow$ sửa code $\rightarrow$ `insmod` không cần reboot board).
  - **Cấu hình `Kconfig` & `Makefile` khi đưa Driver vào trong cây nguồn Kernel (In-tree):**
    ```kconfig
    # drivers/misc/Kconfig
    config MY_BT_POWER_DRV
        tristate "Custom Bluetooth UART Power & Reset Control Driver"
        depends on OF && GPIOLIB
        help
          Say Y here to build-in, or M to compile as a loadable module (my_bt_pwr.ko).
    ```
    ```makefile
    # drivers/misc/Makefile
    obj-$(CONFIG_MY_BT_POWER_DRV) += my_bt_pwr.o
    ```
- **Vòng đời Character Device Driver (`dev_t`, `cdev`, `class/device`, `file_operations`, `copy_to/from_user`)** `[Meeting Note]` `[Playlist - Buổi 15.1, 15.2]`
  - **Bản chất:** Giao diện chuẩn nhất để expose một thiết bị phần cứng thành file đặc biệt kiểu ký tự (`c`) trong `/dev/`, cho phép ứng dụng User Space đọc/ghi/điều khiển thiết bị mà không đi qua bộ nhớ đệm khối.
  - **Cơ chế hoạt động:** Driver xin cặp số `Major:Minor` bằng `alloc_chrdev_region()`, liên kết cấu trúc `struct cdev` với bảng callback `struct file_operations` (`cdev_init` + `cdev_add`), đồng thời gọi `class_create()` và `device_create()` xuất metadata lên `/sys/class/` phát sự kiện `KOBJ_ADD` để `udevd` tự động tạo `/dev/<name>`. Khi trao đổi dữ liệu trong `.read`/`.write`/`.unlocked_ioctl`, bắt buộc dùng `copy_to_user()` / `copy_from_user()` để kiểm tra quyền truy cập địa chỉ ảo của tiến trình và xử lý Page Fault an toàn.

### 3.2. Tiến Hóa Kiến Trúc Điều Khiển GPIO & Device Tree
- **Ba thế hệ lập trình GPIO trong Kernel: `ioremap()` Legacy → `gpio_*` Integer → `gpiod_*` Descriptor** `[Playlist - Buổi 16, 17, 19]`
  - **Bản chất & Sự khác biệt cốt lõi:**
    1. **Register-level MMIO (`ioremap` — Buổi 16):** Ánh xạ thẳng địa chỉ vật lý của bộ thanh ghi GPIO trên SoC (ví dụ `0x20200000` trên BCM2835) sang địa chỉ ảo Kernel bằng `ioremap()`, đọc/ghi bit trực tiếp trên thanh ghi `GPFSEL`, `GPSET`, `GPCLR`. Giúp hiểu tận gốc phần cứng hoạt động dưới đáy nhưng **vi phạm tính khả chuyển và không an toàn đồng bộ** với Pinctrl/GPIOLIB của hệ thống.
    2. **Legacy Integer `gpiolib` (`<linux/gpio.h>` — Buổi 17):** Dùng mã số nguyên toàn cục (`gpio_request(N, ...)`, `gpio_direction_output()`, `gpio_set_value()`). Tách khỏi thanh ghi cụ thể nhưng vẫn phải hardcode số chân hoặc phụ thuộc vào độ dời base của từng phiên bản Kernel và phải tự đảo mức `0`/`1` nếu mạch kích mức thấp.
    3. **Modern Descriptor-based Consumer (`<linux/gpio/consumer.h>` — Buổi 19, chuẩn bắt buộc hiện nay):** Liên kết trực tiếp với thuộc tính `<name>-gpios` trong Device Tree thông qua `devm_gpiod_get(dev, "<name>", GPIOD_OUT_LOW)`. Thao tác trên mức **Logic Chức Năng** (`1` = Active, `0` = Inactive; tự động quy đổi theo cờ `GPIO_ACTIVE_HIGH` / `GPIO_ACTIVE_LOW` trong DTB) và tự động thu hồi tài nguyên khi gỡ driver.
- **Mô tả Phần cứng với `Device Tree` (`.dtsi`, `.dts`, `.dtb`, `.dtbo`) & `Platform Driver`** `[Meeting Note]` `[Playlist - Buổi 18]`
  - **Bản chất:** Cơ sở dữ liệu dạng cây phân cấp độc lập với mã nguồn C, mô tả địa chỉ thanh ghi (`reg`), đường ngắt (`interrupts`), xung nhịp (`clocks`), nguồn cấp (`*-supply`), cấu hình chân chip (`pinctrl-0`) và chuỗi định danh (`compatible`) cho toàn bộ ngoại vi không thể tự dò tìm trên board.
  - **Cơ chế hoạt động:** Kernel parse file `.dtb` lúc khởi động, sinh ra `platform_device` (cho các ngoại vi gắn trên bus hệ thống MMIO), `i2c_client` (cho các node con của `&i2cX`) hoặc `spi_device` (cho các node con của `&spiX`). Khi một Driver đăng ký vào Bus tương ứng có phần tử trong bảng `of_match_table` trùng khớp chuỗi `compatible` và node có `status = "okay"`, Bus Core tự động cấu hình `pinctrl-0` rồi gọi hàm **`probe()`** của Driver.
  - **Lệnh kiểm tra & biên dịch thực tế:**
    ```bash
    # Kiểm tra cây Device Tree đang hoạt động trực tiếp trên board nhúng
    ls -l /proc/device-tree/soc/spi@7e204000/
    tr -d '\0' < /proc/device-tree/model && echo ""
    # Dịch ngược file .dtb đang chạy thành file text .dts để rà soát lỗi ghi đè giữa .dtsi và .dts
    dtc -I dtb -O dts -o inspected_board.dts /boot/custom-board.dtb
    ```

### 3.3. Phát Triển I2C Client Driver, SPI Protocol Driver & Cơ Chế Ngắt (Interrupt)
- **Kiến trúc Linux I2C Driver (`i2c_adapter` ↔ `i2c_core` ↔ `i2c_driver`)** `[Meeting Note]` `[Playlist - Buổi 20.1–20.5]`
  - **Bản chất:** Tách biệt driver điều khiển khối phần cứng I2C Master của SoC (`struct i2c_adapter`) với driver điều khiển IC ngoại vi Slave (`struct i2c_driver` nhận đối tượng `struct i2c_client *` trong `probe`).
  - **Cơ chế hoạt động:** Driver gọi `i2c_transfer(client->adapter, msgs, num)` (hỗ trợ ghép chuỗi Write Register Address + Repeated Start + Read Data trong 1 giao dịch nguyên tử), các hàm `i2c_smbus_*` hoặc lớp trừu tượng **`regmap` (`devm_regmap_init_i2c`)**.
- **Kiến trúc Linux SPI Protocol Driver (`spi_controller` ↔ `spi_core` ↔ `spi_driver`)** `[Meeting Note]` `[Playlist - Buổi 21.1–21.5]` `[Mở rộng bổ sung]`
  - **Bản chất:** Quản lý giao tiếp nối tiếp đồng bộ Full-Duplex tốc độ cao dựa trên cấu hình chế độ xung nhịp (`SPI_MODE_0..3` tương ứng `CPOL`/`CPHA`), tốc độ `max_speed_hz` và chân chọn chip `CS`.
  - **Cơ chế hoạt động & Lưu ý thực chiến sống còn:**
    1. Gói giao dịch được xây dựng từ một hoặc nhiều `struct spi_transfer` nối vào `struct spi_message`, thực thi đồng bộ qua `spi_sync()` (có thể ngủ) hoặc bất đồng bộ qua `spi_async()`.
    2. **Không có bit ACK phần cứng:** Trong hàm `probe()`, bắt buộc phải đọc thanh ghi định danh `WHO_AM_I` / `CHIP_ID` của chip ngoại vi để xác minh chip thực sự có mặt và dây nối đúng, tránh trường hợp `spi_sync()` vẫn trả về `0` dù đọc toàn `0xFF`/`0x00`.
    3. **Quy tắc Bộ nhớ DMA-safe:** Tuyệt đối **không truyền địa chỉ biến cục bộ trên Stack** vào `spi_transfer.tx_buf` / `rx_buf`; bắt buộc cấp phát bằng `kmalloc()` / `kzalloc()` / `devm_kzalloc()` để bộ điều khiển DMA của SPI hoạt động an toàn không gây lỗi Cache Coherency hay Kernel Oops.
- **Kết nối Khai báo Ngắt Device Tree với Đăng ký & Xử lý Ngắt (`Top Half` vs `Bottom Half` / `Threaded IRQ`) trong Driver** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Cơ chế giúp chip ngoại vi (SPI CAN Controller, cảm biến IMU, chip Touch, Wi-Fi/BT Host-Wake) chủ động báo cho CPU ngay khi có dữ liệu mới qua đường chân `INT` vật lý thay vì bắt CPU đọc hỏi vòng lặp liên tục.
  - **Cơ chế hoạt động 2 nửa (Two-Halves Interrupt Handling):**
    - **Top Half (`Hard IRQ`):** Chạy ngay trong ngữ cảnh ngắt cứng với ngắt cục bộ bị vô hiệu hóa; **tuyệt đối cấm gọi bất kỳ hàm nào có thể ngủ (`sleep`)** như `mutex_lock()`, `msleep()`, `copy_to_user()`, `i2c_transfer()`, `spi_sync()`.
    - **Bottom Half (`Threaded IRQ` / `Workqueue`):** Đối với mọi ngoại vi gắn trên bus **SPI hoặc I2C**, khi chân `INT` kéo xuống báo có dữ liệu, để đọc dữ liệu ra thì driver phải thực hiện giao dịch `spi_sync()` / `i2c_transfer()` (vốn sử dụng mutex và ngủ chờ bus!). Vì vậy, chuẩn mực công nghiệp bắt buộc là dùng **`devm_request_threaded_irq(dev, spi->irq, top_half_isr, thread_fn_isr, IRQF_ONESHOT | IRQF_TRIGGER_FALLING, ...)`** — trong đó `thread_fn_isr` chạy trong một Kernel Thread riêng thuộc Process Context nên gọi `spi_sync()`, khóa `mutex` và gọi `wake_up_interruptible()` đánh thức tiến trình User Space hoàn toàn hợp lệ và an toàn!

---

## Domain 4: Lập Trình Hệ Thống User Space — Process, Thread, Synchronization & 7 Cơ Chế IPC

### 4.1. Quản Lý Tiến Trình (Process) & Đa Luồng (POSIX Thread)
- **Không gian Bộ nhớ Ảo của Process & Vòng đời `fork()` → `exec*()` → `waitpid()` → `exit()`** `[Meeting Note]` `[Playlist - Buổi 3]`
  - **Bản chất:** Mỗi Process là một đơn vị cô lập tài nguyên có `struct task_struct`, `PID` riêng và bảng phân trang MMU riêng chia thành `Text`, `Data`, `BSS`, `Heap`, `mmap`, `Stack`.
  - **Cơ chế hoạt động:** `fork()` nhân bản tiến trình với kỹ thuật **Copy-on-Write (CoW)** (chỉ tách trang RAM vật lý khi có thao tác ghi); `execvp()` nạp file nhị phân ELF mới đè lên không gian nhớ hiện tại; khi con thoát mà cha chưa gọi `waitpid()`, con nằm ở trạng thái **Zombie (`Z`)** giữ slot PID — phải xử lý bằng `SIGCHLD` handler kèm `while (waitpid(-1, NULL, WNOHANG) > 0)`.
- **Đa luồng `pthread` & Bộ công cụ Đồng bộ hóa (`Mutex`, `Condition Variable`, `RWLock`, `Priority Inheritance`)** `[Meeting Note]` `[Playlist - Buổi 4]` `[Mở rộng bổ sung]`
  - **Bản chất:** Các Thread trong cùng một Process chia sẻ chung `Page Table` (`Data`, `BSS`, `Heap`, bảng `fd`) nhưng có `Stack` và ngữ cảnh thanh ghi riêng, giúp chuyển ngữ cảnh cực nhanh (không phải flush TLB) và trao đổi dữ liệu trực tiếp qua bộ nhớ.
  - **Cơ chế hoạt động:**
    - Dùng `pthread_mutex_t` bảo vệ **Critical Section** (có quyền sở hữu *Ownership* và bật được `PTHREAD_PRIO_INHERIT` chống **Priority Inversion** trong hệ thống nhúng thời gian thực).
    - Dùng `pthread_cond_t` cho bài toán **Producer–Consumer**: luồng Consumer gọi `pthread_cond_wait(&cond, &mtx)` đặt bên trong vòng lặp **`while (queue_empty())`** (chống *Spurious Wakeup*) để tự động nhả Mutex và đi ngủ cho đến khi Producer đẩy dữ liệu mới vào rồi gọi `pthread_cond_signal(&cond)`.

### 4.2. Hệ Sinh Thái 7 Cơ Chế Giao Tiếp Liên Tiến Trình (IPC)
- **Nhóm Truyền Luồng Byte: `Anonymous Pipe` (`pipe`) & `Named Pipe / FIFO` (`mkfifo`)** `[Playlist - Buổi 8]`
  - **Bản chất & Cơ chế:** Bộ đệm vòng FIFO một chiều trong RAM của Kernel. `pipe(fd[2])` chỉ dùng giữa các tiến trình Cha–Con kế thừa `fd` sau `fork()` (nhớ đóng ngay đầu `fd` không dùng ở mỗi phía); `mkfifo()` tạo node kiểu `p` trên filesystem cho phép hai tiến trình bất kỳ mở đọc/ghi. Không giữ ranh giới bản tin nên cần đóng khung độ dài hoặc struct cố định.
- **Nhóm Hướng Gói Tin Có Độ Ưu Tiên: `POSIX & System V Message Queue`** `[Playlist - Buổi 9]`
  - **Bản chất & Cơ chế:** Hàng đợi thông điệp trong Kernel bảo toàn nguyên vẹn ranh giới từng bản tin. `POSIX Message Queue` (`mq_open`, `mq_send`, `mq_receive`, hiển thị trên `/dev/mqueue`) tự động xếp thứ tự theo `msg_prio` để tin nhắn khẩn cấp luôn được đọc trước và hỗ trợ timeout (`mq_timedreceive`) cùng báo hiệu bất đồng bộ (`mq_notify`).
- **Nhóm Tốc Độ Cao Zero-Copy & Đồng Bộ Liên Tiến Trình: `Shared Memory` + `Semaphore`** `[Meeting Note]` `[Playlist - Buổi 10, Buổi 11]`
  - **Bản chất & Cơ chế:** `shm_open()` + `ftruncate()` + `mmap(..., MAP_SHARED, ...)` ánh xạ cùng các trang DRAM vật lý (`/dev/shm/*`) vào không gian ảo của nhiều tiến trình, truyền dữ liệu lớn (buffer cảm biến, camera frame, gói test tốc độ cao) với **0 lần copy qua Kernel**. Bắt buộc đồng bộ hóa bằng **POSIX Semaphore** (`sem_open` hoặc `sem_init(&shm->sem, 1, ...)` với `pshared = 1`) theo cặp nguyên tử `sem_wait()` / `sem_post()`.
- **Nhóm Giao Tiếp Song Công & Báo Hiệu Bất Đồng Bộ: `Socket` (`AF_UNIX` / `AF_INET`) & `Signal` (`sigaction`)** `[Playlist - Buổi 5, Buổi 7]`
  - **Bản chất & Cơ chế:** `Socket` cung cấp kênh truyền hai chiều Full-Duplex cho mô hình Client–Server nhiều kết nối cục bộ (`AF_UNIX` đi tắt qua RAM Kernel, hỗ trợ truyền File Descriptor `SCM_RIGHTS`) hoặc qua mạng LAN/Wi-Fi (`AF_INET` TCP/UDP). `Signal` đóng vai trò ngắt mềm thông báo sự kiện bất đồng bộ (`SIGINT`, `SIGTERM`, `SIGCHLD`, `SIGUSR1`), luôn đăng ký qua `sigaction()` và tuân thủ quy tắc *Async-Signal-Safe*.

---

## Domain 5: Giao Tiếp Không Dây (Wi-Fi SDIO, Bluetooth UART, GNSS) & Linux Network Stack

### 5.1. Kiến Trúc Combo Module Vật Lý & Giao Tiếp Driver ↔ Firmware
- **Phân tách Bus phần cứng trên Combo Module Không Dây (`Wi-Fi SDIO` + `Bluetooth UART` + `GPIO` + `GNSS`)** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Trên các hệ thống Automotive Infotainment (CarPlay / Android Auto dùng combo chip Infineon/Cypress CYW43455/CYW89359, NXP IW416/88W8987, Qualcomm QCA6174), Wi-Fi và Bluetooth được đóng gói chung trong một SiP module (dùng chung ăng-ten 2.4GHz/5GHz qua mạch Coexistence phần cứng), nhưng **tách biệt hoàn toàn đường truyền dữ liệu về SoC**:
    1. **Wi-Fi đi qua Bus `SDIO` (4-bit data `SDIO_D0..D3`, `SDIO_CLK`, `SDIO_CMD` — hoặc PCIe):** Đáp ứng băng thông cao (50–400+ Mbps) phục vụ truyền luồng video H.264 chiếu màn hình không dây của Wireless CarPlay / Android Auto.
    2. **Bluetooth đi qua Bus `UART` tốc độ cao (115200 $\rightarrow$ 3 Mbps, có Hardware Flow Control `TX`/`RX`/`RTS`/`CTS`) + `PCM/I2S` (cho thoại rảnh tay HFP):** Phù hợp lưu lượng điều khiển và âm thanh độ trễ thấp, tách tải hoàn toàn khỏi bus SDIO.
    3. **Các chân `GPIO` điều khiển nguồn và đánh thức:** `WL_REG_ON` (cấp nguồn/reset khối Wi-Fi), `BT_REG_ON` (cấp nguồn/reset khối Bluetooth), `WL_HOST_WAKE` & `BT_HOST_WAKE` (ngắt đánh thức SoC khi đang Suspend).
    4. **Module định vị `GNSS` (GPS/GLONASS/Galileo — u-blox / Quectel):** Nằm trên một IC độc lập, đẩy chuỗi bản tin định vị chuẩn **NMEA-0183** hoặc nhị phân UBX định kỳ (1Hz–10Hz) về SoC qua một cổng **UART** (hoặc I2C) riêng biệt, được daemon `gpsd` thu thập ở User Space.
- **Cơ chế Nạp Firmware Binary & Giao tiếp Command/Event giữa Wi-Fi Driver và Chip** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Chip Wi-Fi hiện đại bên trong có một vi xử lý riêng (ARM Cortex-R/M) nhưng thường chỉ có ROM khởi động chứ không có Flash lưu chương trình. Do đó phần mềm điều khiển tầng vật lý/MAC được hãng bán chip biên dịch sẵn thành tệp nhị phân đóng (**Firmware Binary**, ví dụ `/lib/firmware/brcm/brcmfmac43455-sdio.bin` + file hiệu chuẩn RF `.txt`/`.clm_blob`).
  - **Cơ chế hoạt động:**
    1. Khi Kernel dò thấy thiết bị trên bus SDIO (khớp `Vendor ID : Device ID`), hàm `probe()` của Wi-Fi driver (như `brcmfmac`) gọi Kernel Firmware Loader API **`request_firmware(&fw, "brcm/...", dev)`** đọc file binary từ RootFS rồi truyền qua các thanh ghi cửa sổ SDIO Function 1 nạp thẳng vào RAM nội của chip Wi-Fi và khởi chạy CPU của chip.
    2. Với kiến trúc **FullMAC** (phổ biến nhất trên chip nhúng SDIO): phần MLME (quét kênh, đóng gói 802.11 MAC) nằm ngay trong Firmware của chip. Ở User Space, `wpa_supplicant` hoặc `hostapd` gửi yêu cầu cấu hình (SSID, kênh, mật khẩu, chế độ STA/AP) xuống Kernel qua giao thức **`nl80211` (Netlink)** $\rightarrow$ tầng **`cfg80211`** chuyển tiếp cho Wi-Fi Driver $\rightarrow$ Driver đóng gói thành **Vendor Firmware Command** truyền qua kênh điều khiển SDIO xuống chip, và nhận bất đồng bộ các **Firmware Event** (`SCAN_COMPLETE`, `AUTH_IND`, `ASSOC_IND`, `LINK_UP`) đẩy ngược lên User Space.
  - **Lệnh kiểm tra thực tế trên board:**
    ```bash
    dmesg | grep -iE "mmc|sdio|brcmfmac|firmware"
    cat /sys/bus/sdio/devices/*/uevent
    iw list && iw dev wlan0 info
    ```

### 5.2. Linux Network Stack & Bắt Gói Phân Tích Bản Tin Wi-Fi Bằng `Wireshark`
- **Luồng Gói Tin trong Linux Network Stack (`Socket` ↔ `TCP/IP` ↔ `Netdevice sk_buff` ↔ `Driver`)** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Mọi gói tin mạng trong nhân Linux đều được quản lý thống nhất trong cấu trúc siêu hiệu năng **`struct sk_buff` (`skb`)** — cho phép chèn thêm/bóc tách các lớp Header (TCP/UDP $\rightarrow$ IP $\rightarrow$ Ethernet/802.11) chỉ bằng cách dịch chuyển con trỏ `skb->data` và `skb->head` mà không phải copy lại vùng payload!
- **Máy Trạng Thái Kết Nối Wi-Fi IEEE 802.11 & Phân Tích Gói Tin Bằng `tcpdump` / `Wireshark`** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Để kết nối Wi-Fi thành công (WPA2/WPA3-PSK), thiết bị bắt buộc đi qua chuỗi 4 giai đoạn bản tin nghiêm ngặt trên không trung:
    1. **Discovery (`Beacon` & `Probe Request` / `Probe Response`):** Tìm kiếm AP, đối chiếu các *Information Elements (IE)* như băng tần, tốc độ hỗ trợ và **RSN IE** (chuẩn mã hóa CCMP/SAE).
    2. **IEEE 802.11 `Authentication` (Xác thực tầng MAC — Open System hoặc SAE):** Trao đổi khung Management Subtype `0x0b` xác nhận thiết bị hợp lệ ở mức 802.11 trước khi xin gia nhập BSS.
    3. **IEEE 802.11 `Association` (Liên kết vào AP):** Station gửi `Association Request` (`0x00`) mang các tham số năng lực và cấu hình bảo mật đã chọn; AP kiểm tra nếu khớp hoàn toàn mới trả `Association Response` (`0x01`) với **`Status Code = 0 (Successful)`** và cấp mã `AID` (Association ID).
    4. **WPA2/WPA3 `4-Way Handshake` (`EAPOL-Key` Message 1 $\rightarrow$ 2 $\rightarrow$ 3 $\rightarrow$ 4):** Thương lượng khóa phiên `PTK` và `GTK` từ mật khẩu Wi-Fi; nếu sai mật khẩu, kết nối sẽ đứt ở ngay giữa **EAPOL Message 2 và Message 3** kèm bản tin `Deauthentication (Reason Code = 15: 4-Way Handshake Timeout / MIC Failure)` chứ không phải đứt ở bước 802.11 Authentication!
  - **Khi nào dùng:** Bắt buộc sử dụng khi gặp lỗi thiết bị không kết nối được vào AP, rớt mạng ngẫu nhiên trong phiên CarPlay/Android Auto hoặc không tương thích bảo mật giữa các dòng điện thoại.
  - **Lệnh bắt gói chuẩn ở chế độ Monitor Mode:**
    ```bash
    # Tạo giao diện bắt gói chuyên dụng mon0 ở chế độ Monitor và khóa đúng kênh của AP (ví dụ kênh 36 - 5GHz)
    iw phy phy0 interface add mon0 type monitor
    ip link set mon0 up
    iw dev mon0 set channel 36
    # Bắt nguyên vẹn toàn bộ khung 802.11 + Radiotap Header xuất ra file .pcap mở bằng Wireshark trên PC
    tcpdump -i mon0 -s 0 -y IEEE802_11_RADIO -w /tmp/wifi_auth_assoc.pcap
    ```

### 5.3. Kiến Trúc Phân Tầng Linux Bluetooth Stack (`Controller` ↔ `HCI UART` ↔ `Kernel` ↔ `BlueZ`)
- **Phân định Ranh giới Xử lý Dữ liệu Bluetooth Xuyên Suốt Hệ Thống** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Linux áp dụng mô hình **Dual-Chip Split Stack** chuẩn của Bluetooth SIG, chia cắt rõ ràng tại ranh giới giao thức **HCI (Host Controller Interface)**:
    1. **Tầng Phần cứng / Module Bluetooth (`Bluetooth Controller`):** Chạy firmware nội bộ của hãng chip, chịu trách nhiệm toàn bộ tầng Vật lý vô tuyến 2.4GHz (**RF/PHY**), nhảy tần chống nhiễu (**Baseband**), quản lý liên kết vật lý (**Link Manager Protocol - LMP** cho BT Classic và **Link Layer - LL** cho BLE).
    2. **Đường truyền Vật lý & Giao thức Vận chuyển (`UART H4 / H5 + GPIO`):** Dữ liệu đi qua dây UART được đóng gói theo chuẩn **HCI UART Transport** (gắn 1 byte tiền tố phân loại gói: `0x01` = HCI Command, `0x02` = ACL Data, `0x03` = SCO Audio, `0x04` = HCI Event). Trong Linux Kernel, **`serdev` driver (`hci_uart.ko`)** quản lý cổng UART này và dùng `gpiod` bật chân `BT_REG_ON`, nạp patch firmware `.hcd` cho chip.
    3. **Tầng Nhân Linux (`Linux Kernel Bluetooth Subsystem` — `net/bluetooth/`):** Đăng ký giao diện `hci0`, xử lý phân mảnh/ghép gói và đa hợp kênh logic (**`L2CAP`**), giả lập cổng nối tiếp ảo (**`RFCOMM`** — nền tảng trao đổi danh bạ/tin nhắn và khởi tạo phiên CarPlay không dây), kênh âm thanh đồng bộ (**`SCO/eSCO`**), bảo mật ghép đôi BLE (**`SMP`**), và xuất giao diện `AF_BLUETOOTH` Socket + `Bluetooth Management API` lên User Space.
    4. **Tầng Daemon & Dịch vụ User Space (`BlueZ` — `bluetoothd`, `obexd`, `PipeWire/PulseAudio`):** Thực thi các Profile bậc cao (**GAP**, **GATT** cho BLE, **A2DP/AVRCP** phát nhạc, **HFP** đàm thoại rảnh tay, **PBAP** đồng bộ danh bạ) và cung cấp giao diện lập trình chuẩn qua **`D-Bus` (`org.bluez`)** cho ứng dụng dự án gọi tới.
  - **Công cụ kiểm tra & bắt gói trực tiếp luồng HCI trên Linux:**
    ```bash
    hciconfig -a                        # Kiểm tra trạng thái interface hci0, BD_ADDR, gói TX/RX/Error
    btmon -w /tmp/bt_hci_trace.snoop &  # Bắt trực tiếp mọi bản tin HCI Command/Event/ACL đi qua UART (mở được bằng Wireshark!)
    bluetoothctl                        # Tiện ích CLI tương tác với bluetoothd qua D-Bus (scan, pair, trust, connect)
    ```

---

## Domain 6: Linux USB Stack (`Host` vs `Device/Gadget`), Enumeration, Mount & Testing Tools

### 6.1. Phân Biệt Kiến Trúc USB Host vs USB Device (`Gadget`) & Quy Trình Enumeration
- **Đối xứng Kiến trúc `USB Host` vs `USB Device (Gadget)` trên Board Nhúng** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Giao thức USB mang tính phân cấp **Chủ – Tớ tuyệt đối (Strict Master – Slave / Host-Centric)**: mọi giao dịch truyền dữ liệu trên bus đều phải do **USB Host** khởi xướng bằng gói Token (`IN`, `OUT`, `SETUP`); thiết bị ngoại vi (**USB Device**) chỉ được phép phản hồi khi Host hỏi tới. Nhiều SoC nhúng có cổng **Dual-Role / OTG (`dwc2`, `dwc3`, `chipidea`)** chuyển đổi linh hoạt giữa 2 vai trò:
    - **Khi Board đóng vai trò `USB Host` (cắm USB Flash Drive, 4G Modem, Điện thoại chạy Wired Android Auto / CarPlay Host):** Sử dụng **Linux USB Host Stack** gồm *Host Controller Driver (`xhci-hcd` / `ehci-hcd`)* $\rightarrow$ *USB Core* $\rightarrow$ *USB Class Driver* (`usb-storage` sinh ra block device `/dev/sda1`, `cdc_acm` sinh ra `/dev/ttyACM0`, `usbhid` sinh ra `/dev/input/eventX`). Mọi yêu cầu truyền dữ liệu trong driver đều được đóng gói thành cấu trúc **`struct urb` (USB Request Block)** gửi bất đồng bộ xuống USB Core.
    - **Khi Board đóng vai trò `USB Device / Gadget` (cắm cáp nối Board vào máy tính PC để nạp dữ liệu, giả lập ổ đĩa USB hoặc mạng Ethernet qua USB `RNDIS`/`NCM`):** Sử dụng **Linux USB Gadget Framework** gồm *UDC Driver (USB Device Controller)* $\rightarrow$ *Gadget Core (`libcomposite.ko`)* $\rightarrow$ cấu hình động từ User Space qua **`ConfigFS` (`/sys/kernel/config/usb_gadget/`)** để ghép nhiều chức năng (`mass_storage`, `acm`, `ncm`/`ffs`) trên cùng một cổng cáp USB!
- **Quy trình 8 bước `USB Enumeration` từ Vật lý đến Device Node User Space** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Cơ chế hoạt động từng bước khi cắm một thiết bị USB vào cổng Host:**
    1. *Phát hiện kết nối điện học:* Điện trở kéo lên $1.5\,\text{k}\Omega$ trên dây `D+` (Full/High-Speed) hoặc `D-` (Low-Speed) của thiết bị làm thay đổi điện áp tại cổng Hub, phát ngắt báo cho Host Controller.
    2. *Bus Reset:* Host kéo cả `D+` và `D-` xuống mức thấp (`SE0`) trong $\ge 10\,\text{ms}$ đưa thiết bị về trạng thái mặc định lắng nghe ở **Địa chỉ `0`, Endpoint `0` (`EP0`)** (và thương lượng chirp tốc độ High-Speed 480Mbps nếu hỗ trợ).
    3. *Đọc 8–18 byte đầu của `Device Descriptor` (tại Address `0`):* Xác định kích thước gói tối đa `bMaxPacketSize0` và cặp định danh **`idVendor : idProduct` (`VID:PID`)**.
    4. *Cấp phát Địa chỉ Duy nhất (`SET_ADDRESS`):* Host gán một địa chỉ mới từ `1` đến `127` cho thiết bị trên bus.
    5. *Đọc toàn bộ cây Descriptors:* Đọc đầy đủ `Device Descriptor` $\rightarrow$ `Configuration Descriptor` $\rightarrow$ các `Interface Descriptor` (chứa mã lớp **`bInterfaceClass`**, ví dụ `0x08` = Mass Storage, `0x02` = CDC Comm, `0xFF` = Vendor Specific) $\rightarrow$ các `Endpoint Descriptor` (loại truyền *Control / Bulk / Interrupt / Isochronous*, hướng IN/OUT, kích thước gói) và `String Descriptors` (tên hãng, số Serial).
    6. *Kích hoạt cấu hình (`SET_CONFIGURATION`):* Host chọn cấu hình hoạt động và cho phép thiết bị rút dòng điện định mức.
    7. *So khớp & Gắn kết Class Driver (Driver Binding):* `USB Core` đối chiếu `VID:PID` hoặc `bInterfaceClass` với bảng `struct usb_device_id` của các `usb_driver` trong Kernel để gọi hàm **`probe(struct usb_interface *intf, const struct usb_device_id *id)`**.
    8. *Tạo Device Node cho User Space:* Với USB Storage, `usb-storage` chuyển lệnh SCSI sang *SCSI Disk Driver (`sd`)* tạo ra block device `/dev/sda` và phân vùng `/dev/sda1`, đồng thời phát `uevent` lên daemon `udev` trên User Space.
  - **Lệnh kiểm tra trực tiếp quá trình Enumeration:**
    ```bash
    lsusb && lsusb -v -d <VID>:<PID>    # Đọc chi tiết toàn bộ cây Descriptor của thiết bị
    lsusb -t                            # Xem sơ đồ phân cấp cây Bus -> Port -> Speed -> Driver đang bind
    udevadm monitor --kernel --property # Theo dõi trực tiếp uevent bắn từ Kernel lên User Space khi cắm/rút USB
    ```

### 6.2. Quản Lý Mount Filesystem & Tự Viết Công Cụ Kiểm Thử Hệ Thống (System Testing Tools)
- **Quy trình Kiểm tra Nhận diện Block Device & `Mount` / `Umount` Thủ công trên Linux** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Block device `/dev/sda1` chỉ là tập hợp các khối byte thô trên chip nhớ của USB. Để đọc/ghi theo cấu trúc thư mục và tên tệp, Kernel phải gắn kết (**Mount**) hệ thống tập tin trên phân vùng đó (`FAT32`/`vFAT`, `exFAT`, `ext4`) vào một thư mục trống (**Mount Point**) trên cây VFS.
  - **Cơ chế & Lệnh thực hiện chuẩn khi hệ thống không có Automount:**
    ```bash
    lsblk -f                                            # Xác định tên phân vùng (/dev/sda1) và loại filesystem (vfat/ext4)
    mkdir -p /mnt/usb_test                              # Tạo thư mục điểm gắn kết (Mount Point)
    mount -t vfat -o rw,sync,utf8 /dev/sda1 /mnt/usb_test   # Mount thủ công (cờ sync ép ghi thẳng xuống USB)
    mount | grep sda1 && df -h /mnt/usb_test            # Xác nhận đã mount thành công và kiểm tra dung lượng
    sync && umount /mnt/usb_test                        # BẮT BUỘC flush Page Cache và umount trước khi rút USB!
    ```
- **Tự xây dựng System Testing Tool bằng C thay thế các lệnh `ls`, `cat`, `cp`, `dd`** `[Meeting Note]` `[Playlist - Buổi 2]` `[Mở rộng bổ sung]`
  - **Bản chất:** Trong kiểm thử BSP và nghiệm thu Driver công nghiệp, kỹ sư không chỉ gõ tay lệnh `ls`/`cat` của BusyBox mà phải viết công cụ kiểm thử tự động bằng C sử dụng trực tiếp POSIX System Calls.
  - **Lý do kỹ thuật tại sao Tool tự viết vượt trội hơn lệnh Shell thông thường:**
    1. Kiểm soát chính xác các cờ mở file cấp thấp (`O_DIRECT` bỏ qua RAM Page Cache để đo tốc độ thật của USB Controller/Driver; `O_SYNC` / `fsync()` kiểm tra độ tin cậy khi ghi xuống Flash).
    2. Chủ động truyền các mã `ioctl()` đặc thù xuống custom driver mà lệnh `cat`/`echo` không thể làm được.
    3. Tự động hóa vòng lặp Stress Test hàng nghìn chu kỳ: sinh buffer dữ liệu có mẫu ngẫu nhiên xác định (PRNG seed / CRC32), ghi xuống thiết bị, xóa cache hệ thống (`/proc/sys/vm/drop_caches`), đọc ngược lại từng byte để phát hiện tức thời lỗi hỏng dữ liệu (*bit corruption*), đo thông lượng MB/s và xuất báo cáo `PASS/FAIL`.

---

## Domain 7: Bảo Mật Hệ Thống Nhúng & Chuỗi Tín Nhiệm `Secure Boot`

### 7.1. Nguyên Lý Mật Mã Khóa Công Khai & Chuỗi Tín Nhiệm (`Chain of Trust`)
- **Kiến trúc `Chain of Trust` từ `Hardware Root of Trust` đến `RootFS`** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Bản chất:** Cơ chế bảo mật khởi động đảm bảo thiết bị nhúng **chỉ thực thi các bản firmware/bootloader/kernel chính hãng đã được ký số hợp lệ**, ngăn chặn triệt để kẻ tấn công chép đè bootloader/kernel độc hại vào chip Flash eMMC/SD để chiếm quyền điều khiển ECU/thiết bị.
  - **Nguyên tắc vận hành bất biến ("Mắt xích trước xác thực mắt xích kế tiếp TRƯỚC KHI trao quyền CPU"):**
    1. **Mỏ neo phần cứng (`Hardware Root of Trust - RoT`):** Nằm ở **BootROM** (mã máy in chết trong silicon SoC khi sản xuất, không ai sửa được) kết hợp vùng nhớ đốt một lần **`OTP / eFuse`** lưu mã băm `SHA-256` của **Root Public Key** (gọi là `SRK Hash` trên NXP i.MX HAB/AHAB hoặc `ROTPK` trên ARM TF-A).
    2. **Xác thực Stage 2 (`SPL` / `TF-A BL2`):** BootROM nạp ảnh SPL (đính kèm Public Key + Chữ ký số RSA/ECDSA) vào SRAM. Đầu tiên BootROM băm Public Key đính kèm đối chiếu với mã băm lưu trong `eFuse` (chứng minh khóa công khai là thật); sau đó dùng Public Key đó giải mã chữ ký số và so sánh với mã băm `SHA-256` tính trực tiếp trên thân ảnh SPL. Nếu sai lệch dù **1 bit**, BootROM từ chối chạy và khóa máy!
    3. **Xác thực Stage 3 (`TF-A BL31` + `OP-TEE BL32` + `U-Boot BL33`):** `SPL`/`BL2` tiếp tục dùng khóa đã xác thực để kiểm tra chữ ký của gói ảnh chứa `BL31` và `U-Boot Proper` trước khi nhảy vào DRAM.
    4. **Xác thực Stage 4 (`U-Boot Verified Boot` với `FIT Image`):** Trong Device Tree điều khiển của chính U-Boot (`u-boot.dtb` — vốn đã được bảo vệ bởi chữ ký ở bước 3) có nhúng sẵn nút khóa công khai `/signature/key-prod`. Khi chạy lệnh `bootm`, U-Boot kiểm tra chữ ký số RSA-2048/4096 của tệp **`fitImage` (`.itb`)** bảo vệ đồng thời cả 3 thành phần: **Linux Kernel + Board DTB + Initramfs**, đồng thời khóa luôn dòng lệnh U-Boot (`bootdelay = -2`) không cho người ngoài sửa biến `bootargs`!
    5. **Xác thực Stage 5 (`dm-verity` cho Read-Only RootFS):** Sau khi Kernel khởi chạy, module Device-Mapper **`dm-verity`** dùng `Root Hash` (nằm trong `initramfs`/cmdline đã ký) để kiểm tra cây băm **Merkle Hash Tree** trên từng khối 4KB của phân vùng RootFS mỗi khi đọc từ Flash vào RAM, kéo dài chuỗi tín nhiệm lên tới tận các ứng dụng User Space!
- **Quản lý Khóa Bảo mật (`PKI / HSM`) & Phân cấp Môi trường Dự án** `[Meeting Note]` `[Mở rộng bổ sung]`
  - **Cơ chế thực tế tại doanh nghiệp:** Khóa bí mật (**Private Key**) không bao giờ nằm trên laptop của lập trình viên mà được cất giữ trong thiết bị phần cứng chống trích xuất **HSM (Hardware Security Module)** trên Signing Server của hãng/khách hàng. Trong quá trình R&D hàng ngày, các board mạch để ở chế độ **Open / Unfused** (hoặc ký bằng bộ *Development Test Keys*) để kỹ sư tự do nạp thử U-Boot/Kernel; chỉ trên dây chuyền sản xuất hàng loạt (MP), hãng mới đốt `eFuse` khóa chặt sang bộ khóa Production (`Closed Device`) và vô hiệu hóa cổng debug JTAG.

---

# PHẦN 5: Tài Liệu Phân Tích Kỹ Thuật Chuyên Sâu Theo Từng Chuyên Đề (Deep-Dive Reference)

Phần này đi sâu giải quyết dứt điểm **7 chuyên đề kỹ thuật trọng tâm** nơi nhóm kỹ sư bộc lộ lỗ hổng trong `mettingnote.md` (đặc biệt là những phần YouTube Playlist chưa bao phủ), cung cấp đầy đủ sơ đồ kiến trúc, quy trình lệnh, Device Tree và khung mã nguồn chuẩn công nghiệp.

---

## Chuyên Đề 1: Chuỗi Khởi Động Đa Tầng, Tùy Biến U-Boot & Quy Trình Biên Dịch Kernel Độc Lập

### 1.1. Sơ Đồ Kiến Trúc Khởi Động Điển Hình Trên SoC ARMv8-A (Automotive / Industrial)

```mermaid
sequenceDiagram
    autonumber
    participant ROM as BootROM (Silicon)<br/>[EL3 - Internal ROM]
    participant SPL as U-Boot SPL / TF-A BL2<br/>[EL3 - Internal SRAM]
    participant ATF as TF-A BL31 & OP-TEE BL32<br/>[EL3 / S-EL1 - Secure DRAM]
    participant UB as U-Boot Proper (BL33)<br/>[EL2/EL1 - Non-Secure DRAM]
    participant KRN as Linux Kernel & VFS<br/>[EL1 - Non-Secure DRAM]
    participant US as systemd / User Apps<br/>[EL0 - User Space]

    ROM->>ROM: Power-On Reset -> Đọc chân BOOT_MODE / OTP eFuse
    ROM->>SPL: Tải SPL từ eMMC/SD/QSPI vào OCRAM (64-256KB) & Nhảy thực thi
    SPL->>SPL: Khởi tạo PLL Clocks, UART sớm & Nạp DDR PHY Firmware hiệu chuẩn DRAM ngoài
    SPL->>ATF: Tải gói FIT (BL31 + OP-TEE + U-Boot Proper + u-boot.dtb) vào DRAM
    ATF->>ATF: BL31 cài đặt EL3 Runtime Services (PSCI), OP-TEE khởi tạo Secure World
    ATF->>UB: Hạ đặc quyền sang Non-Secure World, trao quyền cho U-Boot Proper
    UB->>UB: Khởi tạo Driver Model (MMC, Net, USB), đọc bootcmd & bootargs
    UB->>KRN: Tải fitImage / (Image + board.dtb) vào DRAM -> Tắt D-Cache/MMU -> booti/bootm
    KRN->>KRN: Giải nén, bật MMU, parse DTB, khởi tạo Subsystems & gọi probe() các Drivers
    KRN->>US: Mount RootFS qua VFS -> execve("/sbin/init") -> Khởi chạy PID 1
```

### 1.2. Thực Chiến Sửa Đổi & Thêm Module Vào U-Boot (Lấp lỗ hổng của Dai)

Trong U-Boot hiện đại, mọi ngoại vi đều tuân theo **U-Boot Driver Model (`DM`)** và cấu hình qua Device Tree giống hệt Linux. Ví dụ quy trình thêm một lệnh kiểm tra trạng thái phần cứng và điều khiển chân GPIO Reset ngay tại dấu nhắc U-Boot trước khi nạp Kernel:

```c
/* File: cmd/hw_diag.c — Thêm lệnh custom 'hwdiag' vào U-Boot */
#include <command.h>
#include <asm/gpio.h>
#include <dm.h>
#include <linux/delay.h>

static int do_hwdiag(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
    struct gpio_desc bt_rst;
    int ret;

    printf("[U-Boot Diag] Probing Bluetooth Reset GPIO before OS boot...\n");
    /* Yêu cầu chân GPIO theo tên thiết bị trong U-Boot Device Tree */
    ret = gpio_hog_lookup_name("bt-reset-hog", &bt_rst);
    if (ret) {
        printf("[U-Boot Diag] Info: bt-reset-hog not defined, skipping pulse (err=%d)\n", ret);
        return CMD_RET_SUCCESS;
    }

    dm_gpio_set_value(&bt_rst, 1);  /* Assert Reset */
    mdelay(20);
    dm_gpio_set_value(&bt_rst, 0);  /* De-assert Reset */
    printf("[U-Boot Diag] Pulse completed successfully!\n");
    return CMD_RET_SUCCESS;
}

U_BOOT_CMD(
    hwdiag, 2, 0, do_hwdiag,
    "Perform early hardware & wireless module reset diagnostics",
    "- pulse reset lines and verify board readiness"
);
```

** Tích hợp vào hệ thống build của U-Boot:**
1. Thêm `config CMD_HWDIAG` (`bool "Enable early hardware diagnostics command"`, `default y`) vào `cmd/Kconfig`.
2. Thêm `obj-$(CONFIG_CMD_HWDIAG) += hw_diag.o` vào `cmd/Makefile`.
3. Biên dịch độc lập U-Boot chỉ mất ~20 giây:
   ```bash
   export ARCH=arm
   export CROSS_COMPILE=arm-poky-linux-gnueabi-
   make rpi_0_w_defconfig
   make menuconfig        # Kiểm tra Command line interface ---> [*] Enable early hardware diagnostics
   make -j$(nproc)        # Xuất ra u-boot.bin
   ```

### 1.3. Quy Trình Biên Dịch Linux Kernel & Device Tree Độc Lập Tăng Tốc Kiểm Thử Gấp 30 Lần (Lấp lỗ hổng của Minh)

Thay vì gọi `bitbake <full-image>` tốn hàng chục phút đến hàng giờ, kỹ sư chuyên nghiệp trích xuất **Yocto Extensible/Standard SDK** một lần duy nhất rồi thực hiện vòng lặp biên dịch Kernel độc lập bên ngoài:

```bash
# Bước 1 (Chỉ làm 1 lần): Xuất bộ Cross-Toolchain chuẩn từ dự án Yocto và cài vào /opt/poky-sdk
bitbake core-image-base -c populate_sdk
./tmp/deploy/sdk/poky-glibc-x86_64-core-image-base-armv6-raspberrypi0-wifi-toolchain-*.sh

# Bước 2 (Mỗi phiên làm việc): Nạp biến môi trường ARCH, CROSS_COMPILE, CC, LD tự động từ SDK
source /opt/poky-sdk/environment-setup-armv6-poky-linux-gnueabi

# Bước 3: Tách thư mục chứa kết quả build (O=build_out) giữ cho cây mã nguồn Kernel luôn sạch sẽ
cd ~/workspace/linux-kernel-src
mkdir -p ../kernel_build_out
make O=../kernel_build_out bcmrpi_defconfig
make O=../kernel_build_out menuconfig

# Bước 4: Lưu lại cấu hình tinh gọn (defconfig chuẩn) để đưa vào Git/Yocto sau khi thử nghiệm xong
make O=../kernel_build_out savedefconfig
cp ../kernel_build_out/defconfig ./custom_board_defconfig

# Bước 5: Biên dịch cực nhanh riêng phần vừa sửa và đẩy qua mạng SSH sang board nhúng
make O=../kernel_build_out zImage dtbs modules -j$(nproc)
scp ../kernel_build_out/arch/arm/boot/zImage root@192.168.1.50:/boot/
scp ../kernel_build_out/arch/arm/boot/dts/broadcom/bcm2708-rpi-zero-w.dtb root@192.168.1.50:/boot/
```

---

## Chuyên Đề 2: Làm Chủ Yocto Project — Kiến Trúc Cấu Hình Phân Tầng & Chiến Thuật Build Độc Lập

### 2.1. Sơ Đồ Luồng Kết Hợp Cấu Hình & Tách Biệt Trách Nhiệm Trong Yocto

```mermaid
flowchart TB
    subgraph L1["Tầng 1: Môi Trường Máy Trạm Build (Không đưa vào BSP chuẩn)"]
        BL["build/conf/bblayers.conf<br/>Khai báo đường dẫn các Layer meta-*"]
        LC["build/conf/local.conf<br/>Chọn MACHINE, DISTRO, số luồng CPU,<br/>DL_DIR, SSTATE_DIR dùng chung"]
    end

    subgraph L2["Tầng 2: Metadata Sản Phẩm (Quản lý chặt trên Git)"]
        MC["meta-mybsp/conf/machine/myboard.conf<br/>Kiến trúc SoC, KERNEL_DEVICETREE,<br/>UBOOT_MACHINE, MACHINE_FEATURES"]
        DC["meta-mydistro/conf/distro/myauto.conf<br/>Init=systemd, DISTRO_FEATURES<br/>(wifi, bluetooth, alsa, usbgadget)"]
        IM["meta-mydistro/recipes-core/images/auto-image.bb<br/>Danh sách IMAGE_INSTALL tất cả các gói<br/>đưa vào RootFS chính thức"]
    end

    subgraph L3["Tầng 3: Tùy Chỉnh Gói & Kernel Không Đụng Code Gốc"]
        KA["meta-mybsp/recipes-kernel/linux/linux-raspberrypi_%.bbappend<br/>Áp thêm file .patch, fragment enable-spi.cfg<br/>và file custom-board.dts"]
        DRV["meta-mybsp/recipes-kernel/my-spi-drv/my-spi-drv_1.0.bb<br/>inherit module -> Đóng gói driver .ko rời"]
        APP["meta-mydistro/recipes-apps/usb-tester/usb-tester_1.0.bb<br/>Đóng gói tool C kiểm thử hệ thống"]
    end

    L1 --> BB["BITBAKE ENGINE"]
    L2 --> BB
    L3 --> BB
    BB --> OUT["Chỉ chạy lại ĐÚNG task có mã checksum đầu vào thay đổi<br/>nhờ Shared State Cache (sstate-cache)"]
```

### 2.2. Mẫu `.bbappend` Bổ Sung Kernel Configuration Fragment (`.cfg`) & Custom Driver Recipe Chuẩn

Thay vì ghi đè toàn bộ file `defconfig` dài 5.000 dòng dễ gây xung đột khi nâng cấp Kernel, Yocto cung cấp cơ chế **Configuration Fragment (`.cfg`)**:

```bitbake
# File: meta-custom/recipes-kernel/linux/linux-raspberrypi_%.bbappend
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI += " \
    file://enable-spi-irq-and-usb.cfg \
    file://0001-arm-dts-add-custom-spi-sensor-node.patch \
"
```

```ini
# File: meta-custom/recipes-kernel/linux/files/enable-spi-irq-and-usb.cfg
CONFIG_SPI=y
CONFIG_SPI_BCM2835=y
CONFIG_USB_SUPPORT=y
CONFIG_USB_STORAGE=m
CONFIG_MAC80211=m
```

---

## Chuyên Đề 3: Quy Trình Phát Triển Linux SPI Client Driver Toàn Trình (Từ Phần Cứng + Interrupt → Device Tree → VFS User Space)

Chuyên đề này giải quyết trực diện **Follow-up task của Kho và Hieu**: thoát khỏi cách làm chỉ bật `spidev` có sẵn, tự tay xây dựng trọn vẹn một **SPI Protocol/Client Driver** có đầy đủ:
1. Khai báo node thiết bị kèm chân **Interrupt** và **Reset GPIO** trong Device Tree.
2. Đăng ký `struct spi_driver` khớp bảng `of_device_id`.
3. Hàm `probe()` kiểm tra `CHIP_ID` phần cứng, cấp phát bộ nhớ DMA-safe, cấu hình chân Reset và đăng ký **Threaded IRQ** (`devm_request_threaded_irq`).
4. Khi có ngắt phần cứng báo dữ liệu sẵn sàng, luồng ngắt đọc thanh ghi qua `spi_sync()` lưu vào bộ đệm Kernel và đánh thức tiến trình User Space đang chờ trên `wait_queue` thông qua Character Device `/dev/custom_spi_dev`.

### 3.1. Sơ Đồ Luồng Hoạt Động Toàn Trình (Hardware IRQ → SPI Driver → VFS → User Space)

```mermaid
sequenceDiagram
    participant HW as Chip Ngoại Vi SPI<br/>(CS0 + Chân INT + Chân RST)
    participant DT as Device Tree (.dtb)
    participant DRV as Custom SPI Driver (.ko)<br/>[probe / ISR / fops]
    participant APP as Ứng Dụng User Space<br/>[/dev/custom_spi_dev]

    DT->>DRV: Khớp compatible = "itv,custom-spi-sensor"<br/>Kích hoạt my_spi_probe(struct spi_device *spi)
    DRV->>HW: Lắc chân RST (gpiod_set_value) & đọc thanh ghi WHO_AM_I qua spi_sync()
    DRV->>DRV: Cấp phát cdev + device_create("/dev/custom_spi_dev")<br/>Đăng ký devm_request_threaded_irq(spi->irq)

    APP->>DRV: read(fd, user_buf, len)
    Note over DRV: Chưa có mẫu mới (data_ready == false)<br/>Đưa tiến trình ngủ trên wait_event_interruptible()

    HW-->>DRV: Kéo chân INT xuống mức Thấp (Falling Edge IRQ!)
    Note over DRV: Top Half trả IRQ_WAKE_THREAD -> Đánh thức Kernel IRQ Thread
    DRV->>HW: Trong IRQ Thread (được phép ngủ): Gọi spi_sync() đọc 16 byte dữ liệu mới
    DRV->>DRV: Lưu vào dma_rx_buf, bật data_ready = true & gọi wake_up_interruptible()
    DRV-->>APP: Thức dậy, copy_to_user(user_buf, ...) & trả về số byte đọc được!
```

### 3.2. Khai Báo Device Tree Cho Ngoại Vi SPI Có Chân Ngắt (`.dts` / `.dtso`)

```dts
/* Bổ sung vào file Device Tree của Board (ví dụ trên Raspberry Pi Zero W / ARM SoC) */
&spi0 {
    pinctrl-names = "default";
    pinctrl-0 = <&spi0_pins &spi0_cs_pins>;
    status = "okay";

    /* Vô hiệu hóa driver spidev có sẵn trên kênh Chip Select 0 để tránh tranh chấp chân CS0 */
    spidev0: spidev@0 {
        status = "disabled";
    };

    /* Khai báo thiết bị SPI tùy chỉnh của dự án tại CS0 (reg = <0>) */
    custom_sensor: custom-spi-sensor@0 {
        compatible = "itv,custom-spi-sensor";
        reg = <0>;                                  /* Dùng chân Chip Select 0 (CE0) */
        spi-max-frequency = <8000000>;              /* Tốc độ xung SCLK tối đa 8 MHz */
        /* Mặc định không khai báo spi-cpol / spi-cpha tương ứng SPI Mode 0 (CPOL=0, CPHA=0) */

        /* Khai báo chân GPIO điều khiển Reset phần cứng (Kích hoạt ở mức Thấp) */
        reset-gpios = <&gpio 25 GPIO_ACTIVE_LOW>;

        /* Khai báo đường Ngắt ngoài nối vào chân GPIO 24, bắt sườn xuống (Falling Edge) */
        interrupt-parent = <&gpio>;
        interrupts = <24 IRQ_TYPE_EDGE_FALLING>;
    };
};
```

### 3.3. Khung Mã Nguồn C Hoàn Chỉnh Của SPI Client Driver (`custom_spi_drv.c`)

```c
// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/init.h>
#include <linux/spi/spi.h>
#include <linux/gpio/consumer.h>
#include <linux/interrupt.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <linux/delay.h>
#include <linux/ioctl.h>

#define DRV_NAME                "custom_spi_dev"
#define REG_WHO_AM_I            0x0F
#define EXPECTED_CHIP_ID        0x68
#define REG_DATA_START          0x28
#define PAYLOAD_LEN             16
#define SPI_READ_FLAG           0x80    /* Bit 7 = 1 báo lệnh Đọc thanh ghi theo chuẩn phổ biến */

/* Định nghĩa mã lệnh ioctl chuẩn cho phép User Space điều khiển thiết bị */
#define SPI_SENSOR_IOC_MAGIC    'S'
#define SPI_SENSOR_IOC_RESET    _IO(SPI_SENSOR_IOC_MAGIC, 1)
#define SPI_SENSOR_IOC_SET_RATE _IOW(SPI_SENSOR_IOC_MAGIC, 2, uint32_t)

struct custom_spi_priv {
    struct spi_device       *spi;
    struct gpio_desc        *reset_gpio;
    dev_t                   dev_num;
    struct cdev             cdev;
    struct class            *dev_class;
    struct device           *char_dev;

    struct mutex            lock;
    wait_queue_head_t       read_wq;
    bool                    data_ready;

    /* QUAN TRỌNG: Buffer dùng cho spi_transfer phải nằm trong vùng kmalloc (DMA-safe),
     * đặt ở cuối struct và căn chỉnh cacheline để an toàn tuyệt đối với SPI DMA! */
    uint8_t                 tx_dma_buf[PAYLOAD_LEN + 1] ____cacheline_aligned;
    uint8_t                 rx_dma_buf[PAYLOAD_LEN + 1] ____cacheline_aligned;
    uint8_t                 latest_sample[PAYLOAD_LEN];
};

/* Hàm phụ trợ đọc thanh ghi qua SPI (Chỉ gọi trong Process Context / Threaded IRQ) */
static int custom_spi_read_regs(struct custom_spi_priv *priv, uint8_t reg, uint8_t *out, size_t len)
{
    int ret;
    struct spi_transfer xfer = {
        .tx_buf = priv->tx_dma_buf,
        .rx_buf = priv->rx_dma_buf,
        .len    = len + 1,
    };
    struct spi_message msg;

    if (len > PAYLOAD_LEN)
        return -EINVAL;

    memset(priv->tx_dma_buf, 0, len + 1);
    priv->tx_dma_buf[0] = reg | SPI_READ_FLAG;  /* Byte đầu gửi địa chỉ thanh ghi, các byte sau là dummy 0x00 */

    spi_message_init(&msg);
    spi_message_add_tail(&xfer, &msg);

    ret = spi_sync(priv->spi, &msg);
    if (ret == 0)
        memcpy(out, &priv->rx_dma_buf[1], len); /* Bỏ qua byte đầu tiên thu về lúc đang dịch địa chỉ */

    return ret;
}

/* TOP HALF: Chạy trong Hard IRQ Context — chỉ xác nhận và đánh thức Kernel Thread */
static irqreturn_t custom_spi_irq_top(int irq, void *dev_id)
{
    return IRQ_WAKE_THREAD;
}

/* BOTTOM HALF (Threaded IRQ): Chạy trong Process Context — được phép gọi spi_sync() & mutex_lock() */
static irqreturn_t custom_spi_irq_thread(int irq, void *dev_id)
{
    struct custom_spi_priv *priv = dev_id;
    int ret;

    mutex_lock(&priv->lock);
    ret = custom_spi_read_regs(priv, REG_DATA_START, priv->latest_sample, PAYLOAD_LEN);
    if (ret == 0) {
        priv->data_ready = true;
        wake_up_interruptible(&priv->read_wq);  /* Đánh thức ứng dụng đang chờ ở read() hoặc poll() */
    } else {
        dev_err(&priv->spi->dev, "Failed to read SPI data in IRQ thread: %d\n", ret);
    }
    mutex_unlock(&priv->lock);

    return IRQ_HANDLED;
}

/* ================= CÁC HÀM GIAO TIẾP VFS (FILE OPERATIONS) ================= */
static int custom_spi_open(struct inode *inode, struct file *filp)
{
    struct custom_spi_priv *priv = container_of(inode->i_cdev, struct custom_spi_priv, cdev);
    filp->private_data = priv;
    return 0;
}

static ssize_t custom_spi_read(struct file *filp, char __user *ubuf, size_t count, loff_t *f_pos)
{
    struct custom_spi_priv *priv = filp->private_data;
    size_t to_copy;
    int ret;

    if (filp->f_flags & O_NONBLOCK) {
        if (!priv->data_ready)
            return -EAGAIN;
    } else {
        /* Ngủ chờ sự kiện ngắt phần cứng mà không tiêu tốn 1% CPU nào */
        ret = wait_event_interruptible(priv->read_wq, priv->data_ready);
        if (ret)
            return -ERESTARTSYS;
    }

    mutex_lock(&priv->lock);
    to_copy = min_t(size_t, count, PAYLOAD_LEN);
    if (copy_to_user(ubuf, priv->latest_sample, to_copy)) {
        mutex_unlock(&priv->lock);
        return -EFAULT;
    }
    priv->data_ready = false;
    mutex_unlock(&priv->lock);

    return to_copy;
}

static ssize_t custom_spi_write(struct file *filp, const char __user *ubuf, size_t count, loff_t *f_pos)
{
    struct custom_spi_priv *priv = filp->private_data;
    size_t tx_len = min_t(size_t, count, PAYLOAD_LEN);
    int ret;

    mutex_lock(&priv->lock);
    if (copy_from_user(priv->tx_dma_buf, ubuf, tx_len)) {
        mutex_unlock(&priv->lock);
        return -EFAULT;
    }
    ret = spi_write(priv->spi, priv->tx_dma_buf, tx_len);
    mutex_unlock(&priv->lock);

    return (ret < 0) ? ret : tx_len;
}

static long custom_spi_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    struct custom_spi_priv *priv = filp->private_data;
    uint32_t new_speed;

    switch (cmd) {
    case SPI_SENSOR_IOC_RESET:
        mutex_lock(&priv->lock);
        gpiod_set_value_cansleep(priv->reset_gpio, 1);  /* Kích hoạt Reset */
        msleep(10);
        gpiod_set_value_cansleep(priv->reset_gpio, 0);  /* Nhả Reset */
        msleep(20);
        priv->data_ready = false;
        mutex_unlock(&priv->lock);
        return 0;

    case SPI_SENSOR_IOC_SET_RATE:
        if (copy_from_user(&new_speed, (uint32_t __user *)arg, sizeof(new_speed)))
            return -EFAULT;
        priv->spi->max_speed_hz = new_speed;
        return spi_setup(priv->spi);

    default:
        return -ENOTTY;
    }
}

static __poll_t custom_spi_poll(struct file *filp, poll_table *wait)
{
    struct custom_spi_priv *priv = filp->private_data;
    poll_wait(filp, &priv->read_wq, wait);
    return priv->data_ready ? (EPOLLIN | EPOLLRDNORM) : 0;
}

static const struct file_operations custom_spi_fops = {
    .owner          = THIS_MODULE,
    .open           = custom_spi_open,
    .read           = custom_spi_read,
    .write          = custom_spi_write,
    .unlocked_ioctl = custom_spi_ioctl,
    .poll           = custom_spi_poll,
};

/* ================= VÒNG ĐỜI KHỞI TẠO & GỠ BỎ SPI DRIVER ================= */
static int custom_spi_probe(struct spi_device *spi)
{
    struct custom_spi_priv *priv;
    uint8_t chip_id = 0;
    int ret;

    dev_info(&spi->dev, "Probing custom SPI device (CS=%u, max_hz=%u, irq=%d)\n",
             spi_get_chipselect(spi, 0), spi->max_speed_hz, spi->irq);

    /* 1. Cấp phát bộ nhớ quản lý bằng devm_kzalloc (đảm bảo DMA-safe & tự giải phóng khi lỗi) */
    priv = devm_kzalloc(&spi->dev, sizeof(*priv), GFP_KERNEL);
    if (!priv)
        return -ENOMEM;

    priv->spi = spi;
    mutex_init(&priv->lock);
    init_waitqueue_head(&priv->read_wq);
    spi_set_drvdata(spi, priv);

    /* 2. Thiết lập thông số giao thức SPI */
    spi->mode = SPI_MODE_0;
    spi->bits_per_word = 8;
    ret = spi_setup(spi);
    if (ret < 0)
        return dev_err_probe(&spi->dev, ret, "Failed to setup SPI bus\n");

    /* 3. Lấy chân Reset GPIO từ Device Tree và thực hiện chuỗi Power-on Reset phần cứng */
    priv->reset_gpio = devm_gpiod_get(&spi->dev, "reset", GPIOD_OUT_HIGH);
    if (IS_ERR(priv->reset_gpio))
        return dev_err_probe(&spi->dev, PTR_ERR(priv->reset_gpio), "Failed to acquire reset-gpios\n");

    msleep(10);
    gpiod_set_value_cansleep(priv->reset_gpio, 0);  /* Đưa thiết bị sang trạng thái hoạt động */
    msleep(20);

    /* 4. Bắt buộc xác minh sự hiện diện vật lý của chip (vì SPI không có bit ACK phần cứng!) */
    ret = custom_spi_read_regs(priv, REG_WHO_AM_I, &chip_id, 1);
    if (ret < 0 || chip_id == 0x00 || chip_id == 0xFF) {
        dev_warn(&spi->dev, "Unexpected WHO_AM_I=0x%02x (check wiring/power)\n", chip_id);
        /* Trong sản phẩm thật: nếu chip_id != EXPECTED_CHIP_ID thì return -ENODEV; */
    }

    /* 5. Đăng ký Character Device Node (/dev/custom_spi_dev) lên VFS */
    ret = alloc_chrdev_region(&priv->dev_num, 0, 1, DRV_NAME);
    if (ret < 0)
        return ret;

    cdev_init(&priv->cdev, &custom_spi_fops);
    ret = cdev_add(&priv->cdev, priv->dev_num, 1);
    if (ret < 0)
        goto err_unreg_chrdev;

    priv->dev_class = class_create(DRV_NAME);
    if (IS_ERR(priv->dev_class)) {
        ret = PTR_ERR(priv->dev_class);
        goto err_del_cdev;
    }

    priv->char_dev = device_create(priv->dev_class, &spi->dev, priv->dev_num, NULL, DRV_NAME);
    if (IS_ERR(priv->char_dev)) {
        ret = PTR_ERR(priv->char_dev);
        goto err_destroy_class;
    }

    /* 6. Kết nối đường Ngắt từ Device Tree vào Threaded IRQ của Driver */
    if (spi->irq > 0) {
        ret = devm_request_threaded_irq(&spi->dev, spi->irq,
                                        custom_spi_irq_top, custom_spi_irq_thread,
                                        IRQF_ONESHOT | IRQF_TRIGGER_FALLING,
                                        DRV_NAME, priv);
        if (ret) {
            dev_err(&spi->dev, "Failed to request IRQ %d: %d\n", spi->irq, ret);
            goto err_destroy_dev;
        }
    }

    dev_info(&spi->dev, "Successfully registered /dev/%s (Major=%d, IRQ=%d)\n",
             DRV_NAME, MAJOR(priv->dev_num), spi->irq);
    return 0;

err_destroy_dev:
    device_destroy(priv->dev_class, priv->dev_num);
err_destroy_class:
    class_destroy(priv->dev_class);
err_del_cdev:
    cdev_del(&priv->cdev);
err_unreg_chrdev:
    unregister_chrdev_region(priv->dev_num, 1);
    return ret;
}

static void custom_spi_remove(struct spi_device *spi)
{
    struct custom_spi_priv *priv = spi_get_drvdata(spi);

    device_destroy(priv->dev_class, priv->dev_num);
    class_destroy(priv->dev_class);
    cdev_del(&priv->cdev);
    unregister_chrdev_region(priv->dev_num, 1);
    dev_info(&spi->dev, "Removed /dev/%s cleanly\n", DRV_NAME);
}

static const struct of_device_id custom_spi_of_match[] = {
    { .compatible = "itv,custom-spi-sensor" },
    { /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, custom_spi_of_match);

static struct spi_driver custom_spi_driver = {
    .driver = {
        .name           = DRV_NAME,
        .of_match_table = custom_spi_of_match,
    },
    .probe  = custom_spi_probe,
    .remove = custom_spi_remove,
};
module_spi_driver(custom_spi_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Embedded Linux Technical Mentor");
MODULE_DESCRIPTION("Full-featured SPI Protocol Driver with Threaded IRQ & Character Device");
```

---

## Chuyên Đề 4: Kiến Trúc Combo Module Wi-Fi (`SDIO`) / Bluetooth (`UART`) / `GNSS`, Ranh Giới Bluetooth Stack & Phân Tích Gói Tin Wi-Fi Bằng `Wireshark`

Chuyên đề này giải quyết trọn vẹn các câu hỏi audit của Mentor Kho dành cho **Minh** (dự án CarPlay / Android Auto: giao tiếp Firmware Wi-Fi qua SDIO, bắt gói 802.11 bằng Wireshark) và **Dai** (phân định ranh giới dữ liệu Bluetooth Stack).

### 4.1. Sơ Đồ Kiến Trúc Tổng Thể: Phân Tách Phần Cứng & Ranh Giới Phần Mềm (Wi-Fi / BT / GNSS)

```mermaid
flowchart TB
    subgraph APP_LAYER["1. TẦNG ỨNG DỤNG DỰ ÁN (USER SPACE APPLICATIONS)"]
        CP["CarPlay / Android Auto Manager<br/>- Khởi tạo ghép đôi qua Bluetooth<br/>- Chuyển sang luồng Video/Audio qua Wi-Fi 5GHz TCP/UDP Socket"]
        NAV["Navigation / Telematics App<br/>- Đọc tọa độ từ gpsd"]
    end

    subgraph US_STACK["2. TẦNG DAEMON & DỊCH VỤ HỆ THỐNG (USER SPACE DAEMONS)"]
        WPA["wpa_supplicant (STA) / hostapd (AP)<br/>Xử lý WPA2/WPA3 4-Way Handshake (EAPOL)"]
        BZ["BlueZ Daemon (bluetoothd / obexd) + PipeWire<br/>Quản lý GAP, GATT, A2DP, HFP, PBAP qua D-Bus API"]
        GPSD["gpsd Daemon<br/>Giải mã chuỗi NMEA-0183 / UBX"]
    end

    subgraph KRN_STACK["3. TẦNG NHÂN LINUX (LINUX KERNEL SUBSYSTEMS & DRIVERS)"]
        subgraph NET_SUB["Linux Wi-Fi & Network Stack"]
            TCP["TCP/IP Stack (sk_buff)"]
            CFG["cfg80211 / nl80211 (+ mac80211 nếu SoftMAC)"]
            WDRV["Vendor Wi-Fi SDIO Driver (brcmfmac / moal)<br/>Nạp Firmware .bin & Gửi Control Cmds / Data"]
            SDIO_CORE["MMC / SDIO Bus Driver"]
        end

        subgraph BT_SUB["Linux Bluetooth Subsystem"]
            BTSOCK["AF_BLUETOOTH Socket (RFCOMM, L2CAP, SCO)"]
            BTCORE["Bluetooth Core (HCI Core, L2CAP, SMP)"]
            SERDEV["HCI UART Driver (hci_uart: H4/H5) + serdev<br/>Điều khiển GPIO BT_REG_ON & nạp patch .hcd"]
            TTY["TTY / UART Controller Driver"]
        end

        GNSS_TTY["UART Driver (/dev/ttyS2)"]
    end

    subgraph HW_MOD["4. TẦNG PHẦN CỨNG TRÊN BOARD (COMBO MODULE & GNSS IC)"]
        subgraph COMBO["Combo Wireless SiP Module (Ví dụ: Infineon CYW89359 / NXP 88W8987)"]
            WFW["Wi-Fi ARM Core & FullMAC Firmware<br/>802.11 Baseband / MAC / Radio 2.4 & 5GHz"]
            BTFW["Bluetooth Controller Firmware<br/>Link Manager (LMP) / BLE Link Layer / RF"]
        end
        GNSS_IC["Chip Định Vị GNSS Độc Lập<br/>(u-blox / Quectel)"]
    end

    CP --> TCP & BZ
    NAV --> GPSD
    WPA -->|"Netlink nl80211"| CFG
    TCP --> WDRV
    CFG --> WDRV --> SDIO_CORE -->|"Bus SDIO 4-bit (50-200MHz)<br/>+ GPIO WL_REG_ON / WL_HOST_WAKE"| WFW

    BZ -->|"Mgmt Socket & HCI"| BTCORE
    CP -.->|"RFCOMM Socket"| BTSOCK --> BTCORE
    BTCORE --> SERDEV --> TTY -->|"Bus UART (3Mbps TX/RX/RTS/CTS)<br/>+ GPIO BT_REG_ON / BT_HOST_WAKE"| BTFW

    GPSD --> GNSS_TTY -->|"Bus UART riêng (9600/115200 bps)<br/>Bản tin NMEA $GPGGA, $GPRMC"| GNSS_IC
```

### 4.2. Mẫu Khai Báo Device Tree Chuẩn Cho Combo Module (`SDIO Wi-Fi` + `UART Bluetooth serdev`)

```dts
/* 1. Chuỗi cấp nguồn cho khối Wi-Fi (kéo chân WL_REG_ON lên cao và cấp xung Clock 32.768kHz) */
wifi_pwrseq: wifi-pwrseq {
    compatible = "mmc-pwrseq-simple";
    reset-gpios = <&gpio1 10 GPIO_ACTIVE_LOW>;  /* Chân WL_REG_ON */
    post-power-on-delay-ms = <50>;
};

/* 2. Bus SDIO kết nối với phần Wi-Fi của Combo Module */
&usdhc1 {
    pinctrl-names = "default";
    pinctrl-0 = <&pinctrl_usdhc1_sdio>;
    bus-width = <4>;                            /* SDIO 4-bit mode */
    non-removable;                              /* Hàn chết trên PCB, không cần quét chân cắm thẻ */
    mmc-pwrseq = <&wifi_pwrseq>;
    status = "okay";

    #address-cells = <1>;
    #size-cells = <0>;
    brcmf: wifi@1 {
        reg = <1>;                              /* SDIO Function 1 */
        compatible = "brcm,bcm4329-fmac";
        interrupt-parent = <&gpio1>;
        interrupts = <11 IRQ_TYPE_LEVEL_HIGH>;  /* Chân WL_HOST_WAKE đánh thức SoC */
        interrupt-names = "host-wake";
    };
};

/* 3. Bus UART kết nối với phần Bluetooth của Combo Module qua Linux serdev subsystem */
&uart3 {
    pinctrl-names = "default";
    pinctrl-0 = <&pinctrl_uart3_hwflow>;
    uart-has-rtscts;                            /* Bắt buộc có RTS/CTS ở tốc độ 2-3 Mbps! */
    status = "okay";

    bluetooth {
        compatible = "brcm,bcm43438-bt";        /* Tự động gọi driver hci_uart (serdev) mà không cần chạy hciattach thủ công! */
        max-speed = <3000000>;
        shutdown-gpios = <&gpio1 12 GPIO_ACTIVE_HIGH>;      /* Chân BT_REG_ON */
        device-wakeup-gpios = <&gpio1 13 GPIO_ACTIVE_HIGH>; /* SoC đánh thức chip BT */
        host-wakeup-gpios = <&gpio1 14 GPIO_ACTIVE_HIGH>;   /* Chip BT đánh thức SoC */
    };
};
```

### 4.3. Phân Tích Gói Tin Kết Nối Wi-Fi IEEE 802.11 Bằng `Wireshark` (Lấp lỗ hổng cốt lõi của Minh)

Khi kết nối Wi-Fi thất bại mà chỉ đọc log tầng cao (`CTRL-EVENT-DISCONNECTED`), kỹ sư không thể biết do yếu sóng mất ACK, do AP từ chối năng lực HT/VHT/PMF ở bước **Association**, hay do sai khóa ở bước **4-Way Handshake**. Sơ đồ dưới đây mô tả chính xác từng gói tin phải xuất hiện trên `Wireshark`:

```mermaid
sequenceDiagram
    autonumber
    participant STA as Board Nhúng (Wi-Fi Station)
    participant AP as Access Point / Điện Thoại (CarPlay Peer)

    Note over STA,AP: GIAI ĐOẠN 1: QUÉT KÊNH (SCANNING / DISCOVERY)
    STA->>AP: Probe Request [wlan.fc.type_subtype == 0x04] (SSID, Supported Rates)
    AP-->>STA: Probe Response [0x05] / Beacon [0x08] (Channel, Capabilities, RSN IE: WPA2-CCMP)

    Note over STA,AP: GIAI ĐOẠN 2: XÁC THỰC TẦNG MAC (IEEE 802.11 AUTHENTICATION)
    STA->>AP: Authentication Request [0x0b] (Auth Seq = 1, Open System / SAE Commit)
    AP-->>STA: Authentication Response [0x0b] (Auth Seq = 2, Status Code = 0: Successful)

    Note over STA,AP: GIAI ĐOẠN 3: LIÊN KẾT VÀO MẠNG (IEEE 802.11 ASSOCIATION)
    STA->>AP: Association Request [0x00] (SSID, Chosen Cipher Suite RSN IE, HT/VHT Caps)
    AP-->>STA: Association Response [0x01] (Status Code = 0: Successful, AID = 0x0001)

    Note over STA,AP: GIAI ĐOẠN 4: BẮT TAY BẢO MẬT 4 BƯỚC (WPA2/WPA3 4-WAY HANDSHAKE)
    AP->>STA: EAPOL-Key Message 1 of 4 [eapol] (AP gửi ANonce)
    STA->>AP: EAPOL-Key Message 2 of 4 [eapol] (STA tính PTK từ PMK/Password, gửi SNonce + MIC)
    Note right of AP: Nếu STA nhập SAI MẬT KHẨU:<br/>AP kiểm tra MIC của Msg 2 thất bại -> Không gửi Msg 3,<br/>bắn Deauthentication (Reason = 15 hoặc 2)!
    AP->>STA: EAPOL-Key Message 3 of 4 [eapol] (Xác nhận cài PTK + gửi khóa nhóm GTK đã mã hóa)
    STA->>AP: EAPOL-Key Message 4 of 4 [eapol] (Xác nhận hoàn tất -> Mở cổng truyền gói IP/DHCP!)
```

#### Bộ Bộ Lọc Hiển Thị (`Wireshark Display Filters`) & Bảng Giải Mã Lỗi Kết Nối Thực Chiến

```text
# 1. Chỉ lọc các bản tin Xác thực (Authentication), Liên kết (Association), Hủy kết nối (Deauth/Disassoc) và Bắt tay khóa (EAPOL) của đúng địa chỉ MAC board đang debug:
(wlan.addr == aa:bb:cc:dd:ee:ff) && (wlan.fc.type_subtype in {0x00 0x01 0x0a 0x0b 0x0c} || eapol)

# 2. Lọc nhanh mọi bản tin bị từ chối hoặc ngắt kết nối (Status Code != 0 hoặc có Reason Code):
wlan.fixed.status_code != 0 || wlan.fixed.reason_code
```

| Dấu hiệu quan sát trên `Wireshark` | Mã `Status` / `Reason Code` | Nguyên nhân gốc rễ (Root Cause) & Cách khắc phục |
| :--- | :---: | :--- |
| Board gửi `Authentication Req` liên tục nhưng không có `Authentication Resp` (và không có `ACK`) | Không có gói phản hồi | Lệch kênh truyền, công suất phát/ăng-ten lỗi, sai file hiệu chuẩn RF (`nvram.txt` / `.clm_blob`), hoặc bị chặn MAC Filtering trên AP. |
| Nhận `Authentication Resp` báo lỗi khi nối mạng WPA3 | `Status = 1` / `Status = 126` | Firmware chip Wi-Fi hoặc phiên bản `wpa_supplicant` chưa hỗ trợ đầy đủ thuật toán **SAE (H2E)** của WPA3. |
| `Authentication` thành công (`Status=0`), nhưng `Association Resp` bị từ chối | `Status = 30` / `31` (*Assoc rejected temporarily / PMF policy*) | Lỗi kinh điển về **PMF (`802.11w` Protected Management Frames)**: AP bắt buộc bật `ieee80211w=2` (Required) nhưng cấu hình `wpa_supplicant.conf` của board đang tắt `pmf=0` (hoặc ngược lại). |
| `Association Resp` bị từ chối do sai tập chuẩn bảo mật | `Status = 40` / `41` / `43` (*Invalid IE / Group / Pairwise Cipher*) | `wpa_supplicant` gửi `RSN IE` chọn TKIP trong khi AP chỉ chấp nhận CCMP (AES), hoặc cấu trúc IE do firmware tạo ra bị hỏng. |
| `Association` thành công (`Status=0`), thấy `EAPOL Msg 1` & `Msg 2`, sau vài giây AP bắn `Deauthentication` | **`Reason = 15`** (*4-Way Handshake Timeout*) hoặc **`Reason = 14`** (*MIC Failure*) | **Sai mật khẩu Wi-Fi (PSK)**, hoặc lỗi đồng bộ nạp khóa xuống chip (`CMD_ADD_KEY` giữa `cfg80211` và firmware SDIO bị trễ/rớt gói). |
| Đang truyền CarPlay mượt thì đứt ngang với gói `Disassociation` / `Deauthentication` | **`Reason = 4`** (*Disassociated due to inactivity*) hoặc **`Reason = 7`** (*Class 3 frame from nonassociated STA*) | Chế độ tiết kiệm điện của Wi-Fi (`Power Save Mode`) làm chip ngủ sâu không trả lời kịp gói thăm dò của AP $\rightarrow$ khắc phục bằng `iw dev wlan0 set power_save off`! |

---

## Chuyên Đề 5: Giải Bài Toán Kiểm Thử UART Full-Duplex Với Mô Hình Producer–Consumer & Đồng Bộ Hóa

Chuyên đề này giải quyết trực tiếp bài toán thực chiến mà Mentor Kho đặt ra cho **Hieu** trong buổi Audit: xây dựng chương trình kiểm thử cổng nối tiếp **UART ở chế độ Song công toàn phần (Full-Duplex)** — vừa liên tục bơm gói dữ liệu đi (`TX`), vừa đồng thời thu gói dữ liệu phản hồi về (`RX`) không bị nghẽn, kết hợp kiểm tra đối chiếu tính toàn vẹn dữ liệu giữa dữ liệu phát và dữ liệu nhận.

### 5.1. Kiến Trúc Đa Luồng Producer–Consumer Kết Hợp Cổng UART (`termios`)

```mermaid
flowchart LR
    subgraph APP["CHƯƠNG TRÌNH KIỂM THỬ UART FULL-DUPLEX (User Space Process)"]
        TX_TH["Thread 1: TX Producer<br/>- Sinh gói tin có Seq# + Payload + CRC32<br/>- Đẩy bản sao kỳ vọng vào Ring Buffer<br/>- Ghi không chặn ra fd UART"]
        SH_Q["Thread-Safe Ring Buffer<br/>(hoặc POSIX Shared Memory)<br/>Bảo vệ bằng Mutex + CondVar"]
        RX_TH["Thread 2: RX Receiver<br/>- Chờ sự kiện poll(POLLIN) trên fd UART<br/>- Ghép byte thành khung tin hoàn chỉnh"]
        VER["Module Verifier (Consumer)<br/>- Rút gói kỳ vọng từ Ring Buffer<br/>- Đối chiếu từng byte & CRC32 với gói RX<br/>- Thống kê TX/RX/Drop/Corrupt"]

        TX_TH -->|"1. Push Expected Frame"| SH_Q
        SH_Q -->|"3. Pop Expected Frame"| VER
        RX_TH -->|"2. Reassembled RX Frame"| VER
    end

    UART_HW["Device Node /dev/ttyAMA0 (hoặc /dev/ttyUSB0)<br/>Cấu hình Raw Mode Full-Duplex 115200/921600 8N1"]
    PEER["Thiết Bị Đối Diện / Dây Loopback TX<->RX<br/>(Hoặc Daemon Echo Phản Hồi Trên Board)"]

    TX_TH ==>|"write(uart_fd)"| UART_HW
    UART_HW ==>|"read(uart_fd)"| RX_TH
    UART_HW <==>|"Truyền & Nhận Đồng Thời Trên 2 Dây TX / RX"| PEER
```

### 5.2. Khung Mã Nguồn C Chuẩn Thực Chiến (`uart_fullduplex_test.c`)

```c
/* Biên dịch: gcc -Wall -Wextra -O2 -pthread uart_fullduplex_test.c -o uart_fullduplex_test */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <poll.h>
#include <pthread.h>
#include <arpa/inet.h>

#define FRAME_MAGIC         0xA55A
#define DATA_SIZE           64
#define QUEUE_CAPACITY      32
#define TOTAL_TEST_FRAMES   1000

#pragma pack(push, 1)
struct uart_frame {
    uint16_t magic;                 /* Header đồng bộ khung tin: 0xA55A */
    uint32_t seq_id;                /* Số thứ tự gói tin tăng dần */
    uint8_t  payload[DATA_SIZE];    /* Dữ liệu kiểm thử */
    uint32_t checksum;              /* Tổng kiểm tra phát hiện bit lỗi trên đường truyền */
};
#pragma pack(pop)

/* Hàng đợi vòng dùng chung giữa Producer (TX) và Consumer/Verifier (RX) */
struct frame_ring_queue {
    struct uart_frame items[QUEUE_CAPACITY];
    int head, tail, count;
    pthread_mutex_t mtx;
    pthread_cond_t  not_empty;
    pthread_cond_t  not_full;
};

struct test_ctx {
    int uart_fd;
    volatile bool stop_flag;
    uint32_t pass_cnt;
    uint32_t fail_cnt;
    struct frame_ring_queue expected_q;
};

static uint32_t calc_checksum(const uint8_t *buf, size_t len)
{
    uint32_t hash = 2166136261u;    /* Thuật toán băm nhanh FNV-1a 32-bit */
    for (size_t i = 0; i < len; i++) {
        hash ^= buf[i];
        hash *= 16777619u;
    }
    return hash;
}

/* Cấu hình cổng UART ở chế độ Raw Binary 8N1 (Tắt sạch Echo, Canonical line buffering & XON/XOFF) */
static int setup_uart_raw(const char *dev_path, speed_t baud)
{
    int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (fd < 0) {
        perror("open UART failed");
        return -1;
    }

    struct termios tty;
    if (tcgetattr(fd, &tty) != 0) {
        perror("tcgetattr failed");
        close(fd);
        return -1;
    }

    cfmakeraw(&tty);                        /* Đưa về chế độ truyền nhị phân thô chuẩn */
    cfsetispeed(&tty, baud);
    cfsetospeed(&tty, baud);

    tty.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    tty.c_cflag |= (CS8 | CLOCAL | CREAD);  /* 8 data bits, No parity, 1 stop bit, bật bộ thu */

    tcflush(fd, TCIOFLUSH);
    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
        perror("tcsetattr failed");
        close(fd);
        return -1;
    }
    return fd;
}

/* Đọc đủ chính xác N byte từ luồng byte UART thông qua poll() có timeout */
static int read_exact_timeout(int fd, uint8_t *buf, size_t target_len, int timeout_ms)
{
    size_t got = 0;
    struct pollfd pfd = { .fd = fd, .events = POLLIN };

    while (got < target_len) {
        int ret = poll(&pfd, 1, timeout_ms);
        if (ret <= 0)
            return -1;  /* Hết thời gian chờ hoặc lỗi */

        ssize_t n = read(fd, buf + got, target_len - got);
        if (n > 0)
            got += (size_t)n;
        else if (n < 0 && errno != EAGAIN && errno != EINTR)
            return -1;
    }
    return 0;
}

/* THREAD 1 (PRODUCER): Liên tục tạo gói, lưu bản đối chiếu vào Queue và phát ra dây TX */
static void *tx_producer_thread(void *arg)
{
    struct test_ctx *ctx = arg;

    for (uint32_t seq = 1; seq <= TOTAL_TEST_FRAMES && !ctx->stop_flag; seq++) {
        struct uart_frame pkt;
        pkt.magic  = htons(FRAME_MAGIC);
        pkt.seq_id = htonl(seq);
        for (int i = 0; i < DATA_SIZE; i++)
            pkt.payload[i] = (uint8_t)((seq + i * 7) & 0xFF);
        pkt.checksum = htonl(calc_checksum((const uint8_t *)&pkt, offsetof(struct uart_frame, checksum)));

        /* Đẩy vào hàng đợi kỳ vọng (Chờ nếu Consumer chưa xử lý kịp làm đầy Queue) */
        pthread_mutex_lock(&ctx->expected_q.mtx);
        while (ctx->expected_q.count == QUEUE_CAPACITY && !ctx->stop_flag)
            pthread_cond_wait(&ctx->expected_q.not_full, &ctx->expected_q.mtx);

        ctx->expected_q.items[ctx->expected_q.tail] = pkt;
        ctx->expected_q.tail = (ctx->expected_q.tail + 1) % QUEUE_CAPACITY;
        ctx->expected_q.count++;
        pthread_cond_signal(&ctx->expected_q.not_empty);
        pthread_mutex_unlock(&ctx->expected_q.mtx);

        /* Ghi toàn bộ khung tin ra đường TX của UART */
        size_t sent = 0;
        const uint8_t *raw = (const uint8_t *)&pkt;
        while (sent < sizeof(pkt)) {
            struct pollfd pfd = { .fd = ctx->uart_fd, .events = POLLOUT };
            if (poll(&pfd, 1, 1000) > 0) {
                ssize_t n = write(ctx->uart_fd, raw + sent, sizeof(pkt) - sent);
                if (n > 0) sent += (size_t)n;
            }
        }
    }
    return NULL;
}

/* THREAD 2 (CONSUMER & VERIFIER): Đồng thời thu trên dây RX và so sánh với gói gốc trong Queue */
static void *rx_consumer_verifier_thread(void *arg)
{
    struct test_ctx *ctx = arg;

    for (uint32_t i = 0; i < TOTAL_TEST_FRAMES && !ctx->stop_flag; i++) {
        struct uart_frame rx_pkt, exp_pkt;

        if (read_exact_timeout(ctx->uart_fd, (uint8_t *)&rx_pkt, sizeof(rx_pkt), 2000) < 0) {
            fprintf(stderr, "[RX ERROR] Timeout waiting for frame #%u!\n", i + 1);
            ctx->fail_cnt++;
            ctx->stop_flag = true;
            pthread_cond_broadcast(&ctx->expected_q.not_full);
            break;
        }

        /* Lấy gói tin gốc tương ứng ra khỏi hàng đợi (Chờ trong vòng lặp while chuẩn POSIX) */
        pthread_mutex_lock(&ctx->expected_q.mtx);
        while (ctx->expected_q.count == 0 && !ctx->stop_flag)
            pthread_cond_wait(&ctx->expected_q.not_empty, &ctx->expected_q.mtx);

        exp_pkt = ctx->expected_q.items[ctx->expected_q.head];
        ctx->expected_q.head = (ctx->expected_q.head + 1) % QUEUE_CAPACITY;
        ctx->expected_q.count--;
        pthread_cond_signal(&ctx->expected_q.not_full);
        pthread_mutex_unlock(&ctx->expected_q.mtx);

        /* Đối chiếu toàn vẹn bit-by-bit (bao gồm cả Magic, Sequence ID, Payload và Checksum) */
        if (memcmp(&rx_pkt, &exp_pkt, sizeof(rx_pkt)) == 0) {
            ctx->pass_cnt++;
        } else {
            fprintf(stderr, "[DATA MISMATCH] Seq expected=%u, got=%u\n",
                    ntohl(exp_pkt.seq_id), ntohl(rx_pkt.seq_id));
            ctx->fail_cnt++;
        }
    }
    return NULL;
}

int main(int argc, char *argv[])
{
    const char *dev = (argc > 1) ? argv[1] : "/dev/ttyUSB0";
    struct test_ctx ctx = {0};

    ctx.uart_fd = setup_uart_raw(dev, B115200);
    if (ctx.uart_fd < 0)
        return EXIT_FAILURE;

    pthread_mutex_init(&ctx.expected_q.mtx, NULL);
    pthread_cond_init(&ctx.expected_q.not_empty, NULL);
    pthread_cond_init(&ctx.expected_q.not_full, NULL);

    pthread_t tx_tid, rx_tid;
    printf("[UART Full-Duplex Test] Starting %d frames simultaneously on %s...\n", TOTAL_TEST_FRAMES, dev);
    pthread_create(&tx_tid, NULL, tx_producer_thread, &ctx);
    pthread_create(&rx_tid, NULL, rx_consumer_verifier_thread, &ctx);

    pthread_join(tx_tid, NULL);
    pthread_join(rx_tid, NULL);

    printf("\n=== TEST SUMMARY: PASS=%u | FAIL=%u | RESULT=%s ===\n",
           ctx.pass_cnt, ctx.fail_cnt, (ctx.fail_cnt == 0 && ctx.pass_cnt == TOTAL_TEST_FRAMES) ? "PASS" : "FAIL");

    close(ctx.uart_fd);
    return (ctx.fail_cnt == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
```

---

## Chuyên Đề 6: Kiến Trúc USB Host vs Device (`Gadget`), Enumeration, Mount & Tự Viết System Testing Tool

Chuyên đề này giải quyết hai Follow-up tasks trực tiếp của **Hieu**: làm chủ hai chiều kiến trúc USB (Host Enumeration/Mount và Device Gadget) đồng thời tự xây dựng công cụ kiểm thử hệ thống bằng C không phụ thuộc vào lệnh `ls`/`cat` có sẵn.

### 6.1. Sơ Đồ Đối Chiếu Kiến Trúc Linux USB Host Stack vs USB Gadget Stack

```mermaid
flowchart TB
    subgraph HOST_SIDE["CHẾ ĐỘ 1: BOARD LÀM USB HOST (Cắm USB Flash / Chuột / Điện Thoại)"]
        H_APP["User Space Tool (usb_fs_diag)<br/>mount /dev/sda1 /mnt/usb -> open/read/write/readdir"]
        H_VFS["VFS & Block Layer (ext4 / FAT32 + SCSI Disk sd)"]
        H_CLS["USB Class Driver (struct usb_driver)<br/>usb-storage.ko / cdc_acm.ko (probe, disconnect)"]
        H_CORE["USB Core (Quản lý Enumeration 8 bước & Đóng gói struct urb)"]
        H_HCD["Host Controller Driver (xhci-hcd / ehci-hcd / dwc2)"]
        H_APP --> H_VFS --> H_CLS --> H_CORE --> H_HCD
    end

    subgraph DEV_SIDE["CHẾ ĐỘ 2: BOARD LÀM USB DEVICE / GADGET (Cắm Board vào PC)"]
        D_CFG["ConfigFS User Space (/sys/kernel/config/usb_gadget/g1)<br/>Gán VID/PID, Serial & Liên kết các Function"]
        D_FUNC["Composite Gadget Functions (libcomposite.ko)<br/>f_mass_storage (Ổ đĩa) + f_acm (Serial) + f_ncm (Ethernet)"]
        D_UDC["UDC Core & SoC USB Device Controller Driver (dwc2 / dwc3 / ci_hdrc)"]
        D_CFG --> D_FUNC --> D_UDC
    end

    OTG["Cổng Vật Lý USB OTG / Dual-Role Controller Trên SoC<br/>(Chuyển vai trò theo chân ID / CC Pin hoặc thuộc tính dr_mode trong Device Tree)"]
    H_HCD === OTG
    D_UDC === OTG
```

### 6.2. Kịch Bản Cấu Hình Board Nhúng Thành Thiết Bị USB Storage Gadget Qua `ConfigFS`

Hiểu đoạn script dưới đây giúp Hieu nắm trọn bản chất cách Board tự khai báo **Descriptors** để khi cắm vào PC, máy tính thực hiện **Enumeration** và nhận diện Board như một ổ đĩa USB thật:

```bash
#!/bin/sh
# Tạo file ảnh giả lập ổ đĩa 64MB định dạng FAT32 ngay trên board nhúng
dd if=/dev/zero of=/tmp/backing_storage.img bs=1M count=64
mkfs.vfat /tmp/backing_storage.img

# Mount configfs và khởi tạo cấu trúc USB Device Descriptor (EP0 sẽ trả về thông tin này khi Host hỏi!)
mount -t configfs none /sys/kernel/config 2>/dev/null
cd /sys/kernel/config/usb_gadget
mkdir -p g_test && cd g_test

echo 0x1d6b > idVendor          # Linux Foundation Vendor ID
echo 0x0104 > idProduct         # Multifunction Composite Gadget
mkdir -p strings/0x409
echo "ITV-SN-2026001"           > strings/0x409/serialnumber
echo "ITV Embedded Lab"         > strings/0x409/manufacturer
echo "Board USB Storage Target" > strings/0x409/product

# Tạo Configuration 1 và gắn Function Mass Storage trỏ vào file ảnh
mkdir -p configs/c.1/strings/0x409
echo "Config 1: Mass Storage"   > configs/c.1/strings/0x409/configuration
echo 250                        > configs/c.1/MaxPower

mkdir -p functions/mass_storage.usb0
echo /tmp/backing_storage.img   > functions/mass_storage.usb0/lun.0/file
echo 1                          > functions/mass_storage.usb0/lun.0/removable
ln -s functions/mass_storage.usb0 configs/c.1/

# Kích hoạt phần cứng USB Device Controller (UDC) bắt đầu kéo chân D+ báo hiệu cho Host enumerate!
ls /sys/class/udc | head -n 1 > UDC
```

### 6.3. Khung Mã Nguồn C Công Cụ Kiểm Thử Hệ Thống (`usb_fs_diag.c` — Thay Thế `ls -la`, `cat` & Kiểm Tra Toàn Vẹn I/O)

Công cụ này sử dụng **100% POSIX/Linux System Calls thuần** (`opendir`, `readdir`, `lstat`, `open`, `write`, `fsync`, `lseek`, `read`, `unlink`) mà không gọi bất kỳ lệnh shell ngoài nào:

```c
/* Biên dịch: arm-poky-linux-gnueabi-gcc -Wall -Wextra -O2 usb_fs_diag.c -o usb_fs_diag */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>

/* 1. Chức năng liệt kê chi tiết thư mục tương đương 'ls -la' bằng opendir/readdir/lstat */
static int cmd_list_dir(const char *dir_path)
{
    DIR *dp = opendir(dir_path);
    if (!dp) {
        fprintf(stderr, "[ERROR] opendir('%s') failed: %s\n", dir_path, strerror(errno));
        return -1;
    }

    printf("%-4s %-10s %-12s %-20s %s\n", "TYPE", "INODE", "SIZE(Bytes)", "MODIFIED_TIME", "NAME");
    printf("--------------------------------------------------------------------------\n");

    struct dirent *entry;
    char full_path[1024];
    struct stat st;

    while ((entry = readdir(dp)) != NULL) {
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
        if (lstat(full_path, &st) < 0)
            continue;

        char ftype = S_ISDIR(st.st_mode) ? 'd' : S_ISREG(st.st_mode) ? '-' :
                     S_ISLNK(st.st_mode) ? 'l' : S_ISBLK(st.st_mode) ? 'b' :
                     S_ISCHR(st.st_mode) ? 'c' : '?';

        char tbuf[32];
        struct tm tm_info;
        localtime_r(&st.st_mtime, &tm_info);
        strftime(tbuf, sizeof(tbuf), "%Y-%m-%d %H:%M:%S", &tm_info);

        printf("[%c]  %-10lu %-12lld %-20s %s\n",
               ftype, (unsigned long)st.st_ino, (long long)st.st_size, tbuf, entry->d_name);
    }

    closedir(dp);
    return 0;
}

/* 2. Chức năng đọc và xuất nội dung file/device thô tương đương 'cat' bằng open/read/write */
static int cmd_read_dump(const char *file_path)
{
    int fd = open(file_path, O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "[ERROR] open('%s') failed: %s\n", file_path, strerror(errno));
        return -1;
    }

    uint8_t buf[4096];
    ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        if (write(STDOUT_FILENO, buf, (size_t)n) < 0)
            break;
    }
    if (n < 0)
        perror("[ERROR] read failed");

    close(fd);
    return (n < 0) ? -1 : 0;
}

/* 3. Chức năng kiểm thử Ghi -> Ép xuống phần cứng USB (fsync) -> Đọc ngược & So sánh từng byte */
static int cmd_verify_io(const char *mount_dir, size_t size_kb)
{
    char test_file[1024];
    snprintf(test_file, sizeof(test_file), "%s/usb_io_verify.bin", mount_dir);

    const size_t chunk_sz = 4096;
    uint8_t *tx_buf = malloc(chunk_sz);
    uint8_t *rx_buf = malloc(chunk_sz);
    if (!tx_buf || !rx_buf)
        return -1;

    int fd = open(test_file, O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(stderr, "[ERROR] Cannot create test file '%s': %s\n", test_file, strerror(errno));
        free(tx_buf); free(rx_buf);
        return -1;
    }

    size_t blocks = (size_kb * 1024) / chunk_sz;
    struct timespec t_start, t_end;
    clock_gettime(CLOCK_MONOTONIC, &t_start);

    /* Bước A: Ghi mẫu dữ liệu biến thiên theo chỉ số block và ép đẩy khỏi RAM Page Cache xuống USB */
    for (size_t b = 0; b < blocks; b++) {
        for (size_t i = 0; i < chunk_sz; i++)
            tx_buf[i] = (uint8_t)((b * 31 + i * 17 + 0x5A) & 0xFF);

        if (write(fd, tx_buf, chunk_sz) != (ssize_t)chunk_sz) {
            perror("[FAIL] Short write on USB storage");
            close(fd); free(tx_buf); free(rx_buf);
            return -1;
        }
    }
    if (fsync(fd) < 0)
        perror("[WARN] fsync failed");

    clock_gettime(CLOCK_MONOTONIC, &t_end);
    double elapsed = (t_end.tv_sec - t_start.tv_sec) + (t_end.tv_nsec - t_start.tv_nsec) / 1e9;
    printf("[WRITE OK] %zu KB synced to physical USB media in %.3f s (%.2f MB/s)\n",
           size_kb, elapsed, (size_kb / 1024.0) / (elapsed > 0 ? elapsed : 1e-6));

    /* Bước B: Đưa con trỏ file về 0 và đọc kiểm tra lại từng byte một */
    lseek(fd, 0, SEEK_SET);
    for (size_t b = 0; b < blocks; b++) {
        for (size_t i = 0; i < chunk_sz; i++)
            tx_buf[i] = (uint8_t)((b * 31 + i * 17 + 0x5A) & 0xFF);

        if (read(fd, rx_buf, chunk_sz) != (ssize_t)chunk_sz || memcmp(tx_buf, rx_buf, chunk_sz) != 0) {
            fprintf(stderr, "[FAIL] Data corruption detected at block #%zu!\n", b);
            close(fd); free(tx_buf); free(rx_buf);
            return -1;
        }
    }

    printf("[VERIFY PASS] 100%% bit-exact integrity confirmed across %zu blocks!\n", blocks);
    close(fd);
    unlink(test_file);
    free(tx_buf); free(rx_buf);
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc < 3) {
        fprintf(stderr, "Usage:\n"
                        "  %s list   <directory_path>        (Replace 'ls -la')\n"
                        "  %s cat    <file_or_dev_path>      (Replace 'cat')\n"
                        "  %s verify <usb_mount_dir> [KB]    (Write/fsync/Readback test)\n",
                argv[0], argv[0], argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "list") == 0)
        return cmd_list_dir(argv[2]) == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    if (strcmp(argv[1], "cat") == 0)
        return cmd_read_dump(argv[2]) == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    if (strcmp(argv[1], "verify") == 0) {
        size_t kb = (argc >= 4) ? (size_t)strtoul(argv[3], NULL, 10) : 1024;
        return cmd_verify_io(argv[2], kb) == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    fprintf(stderr, "Unknown subcommand: %s\n", argv[1]);
    return EXIT_FAILURE;
}
```

---

## Chuyên Đề 7: Bảo Mật Hệ Thống Nhúng & Chuỗi Tín Nhiệm `Secure Boot` Xuyên Suốt

Chuyên đề này hệ thống hóa kiến trúc xác thực mật mã từ gốc silicon cho đến Root Filesystem nhằm giải quyết dứt điểm khoảng trống lý thuyết của **Dai** và **Hieu**.

### 7.1. Sơ Đồ Kiến Trúc Chuỗi Tín Nhiệm (`End-to-End Chain of Trust`)

```mermaid
flowchart TB
    subgraph BUILD_ENV["MÔI TRƯỜNG KÝ ẢNH BẢO MẬT (OFFLINE HSM / SIGNING SERVER)"]
        PRIV_ROOT["Root Private Key (RSA-4096 / ECDSA)<br/>[Giữ bí mật tuyệt đối trong HSM]"]
        PRIV_FIT["Kernel FIT Signing Private Key (dev.key)<br/>[Ký cấu hình Kernel + DTB + Initramfs]"]
    end

    subgraph TARGET_HW["THIẾT BỊ NHÚNG THỰC TẾ (CLOSED / PRODUCTION SECURE BOARD)"]
        OTP["1. OTP / eFuse (Đốt 1 lần trong Silicon)<br/>Lưu SHA-256 Hash của Root Public Key (SRK/ROTPK)"]
        ROM["2. SoC BootROM (Bất biến)<br/>Kiểm tra Public Key bằng eFuse -> Xác thực chữ ký SPL"]
        SPL["3. Signed SPL + TF-A BL31 + U-Boot Proper<br/>Chứa u-boot.dtb nhúng sẵn FIT Public Key (/signature/key-dev)"]
        FIT["4. Signed FIT Image (fitImage.itb)<br/>Gói chung: Linux Image + board.dtb + initramfs<br/>Kèm chữ ký RSA trên node 'configurations'"]
        VERITY["5. Read-Only SquashFS/Ext4 RootFS + dm-verity<br/>Cây băm Merkle Hash Tree xác thực từng block 4KB lúc chạy"]
    end

    PRIV_ROOT -.->|"Ký ảnh Bootloader (CST / hab4)"| SPL
    PRIV_ROOT -.->|"Trích xuất Hash khóa công khai đốt tại nhà máy"| OTP
    PRIV_FIT -.->|"mkimage -F -k keys/ ký fitImage & chèn Public Key vào u-boot.dtb"| FIT

    OTP ==>|"Neo tín nhiệm gốc"| ROM
    ROM ==>|"1. Verify OK -> Run"| SPL
    SPL ==>|"2. U-Boot Verified Boot (bootm) Verify OK -> Run"| FIT
    FIT ==>|"3. Verify Root Hash -> Mount"| VERITY
```

### 7.2. Tại Sao Phải Ký Trên Node `configurations` Của FIT Image Chứ Không Chỉ Ký Riêng Từng `images`?

Một lỗi bảo mật kinh điển khi cấu hình U-Boot Verified Boot là chỉ ký từng thành phần rời (`kernel-1`, `fdt-1`). Khi đó, kẻ tấn công có thể lấy một bản `fdt-debug.dtb` cũ (cũng từng được hãng ký hợp lệ nhưng mở sẵn cổng debug/UART) ghép với `kernel-1` mới (**Mix-and-Match Attack**).  
Do đó, chuẩn công nghiệp bắt buộc phải ký trên khối **`configurations`** (khối liên kết cố định bộ ba `kernel + fdt + ramdisk` đi cùng nhau) và đánh dấu thuộc tính `required = "conf";` bên trong `u-boot.dtb`!

### 7.3. Cấu Trúc File Mô Tả `fit_kernel.its` & Quy Trình Lệnh Ký Thực Tế

```dts
/* File: fit_kernel.its — Mô tả gói FIT Image có chữ ký RSA-2048 + SHA-256 */
/dts-v1/;

/ {
    description = "Signed FIT Image for Embedded Linux Verified Boot";
    #address-cells = <1>;

    images {
        kernel-1 {
            description = "Linux Kernel Image";
            data = /incbin/("Image");
            type = "kernel";
            arch = "arm64";
            os = "linux";
            compression = "none";
            load = <0x40480000>;
            entry = <0x40480000>;
            hash-1 { algo = "sha256"; };
        };
        fdt-1 {
            description = "Board Device Tree Blob";
            data = /incbin/("custom-board.dtb");
            type = "flat_dt";
            arch = "arm64";
            compression = "none";
            hash-1 { algo = "sha256"; };
        };
    };

    configurations {
        default = "conf-prod";
        conf-prod {
            description = "Production Verified Boot Configuration";
            kernel = "kernel-1";
            fdt = "fdt-1";
            hash-1 { algo = "sha256"; };
            signature-1 {
                algo = "sha256,rsa2048";
                key-name-hint = "prod_key";             /* Trỏ tới keys/prod_key.key & keys/prod_key.crt */
                sign-images = "fdt", "kernel";          /* Ký khóa chặt tổ hợp Kernel + FDT này! */
            };
        };
    };
};
```

```bash
# 1. Sinh cặp khóa RSA-2048 và chứng chỉ X.509 dùng để ký ảnh
mkdir -p keys
openssl genpkey -algorithm RSA -out keys/prod_key.key -pkeyopt rsa_keygen_bits:2048
openssl req -batch -new -x509 -key keys/prod_key.key -out keys/prod_key.crt

# 2. Đóng gói, tính SHA-256, ký số tạo ra fitImage.itb VÀ đồng thời ghi luôn Public Key (kèm cờ required="conf") vào u-boot.dtb!
mkimage -f fit_kernel.its -K u-boot.dtb -k keys -r fitImage.itb

# 3. Biên dịch lại U-Boot nhúng u-boot.dtb đã chứa Public Key vào bên trong u-boot.bin (với CONFIG_FIT_SIGNATURE=y)
make EXT_DTB=u-boot.dtb -j$(nproc)
```

---

# PHẦN 6: Lộ Trình Thực Hành Thực Chiến (Hands-on Labs) Bám Sát Follow-up Tasks

Toàn bộ 7 Follow-up tasks ghi nhận cuối buổi Audit trong `mettingnote.md` (cùng 1 Lab bổ trợ xử lý triệt để điểm yếu build full Yocto image & U-Boot/Secure Boot của cả nhóm) được chuyển hóa thành **8 Bài Lab Thực Chiến** dưới đây. Mỗi bài Lab đều có tiêu chí nghiệm thu định lượng rõ ràng để Mentor kiểm tra kết quả.

---

## Lab 01: Phát Triển End-to-End Custom Device Driver (Áp Dụng Cho Module Điều Khiển Nguồn/Reset Bluetooth)
- **Phụ trách chính:** **Kho** (thiết kế khung bài tập chuẩn) & **Dai** (triển khai trực tiếp trên board).
- **Đối chiếu Follow-up Task:** *"Bổ Sung Thực Hành Device Driver: Cập nhật nội dung hoặc bài tập để bao quát đầy đủ quy trình phát triển device driver từ phần cứng, hàm khởi tạo và đăng ký đến kiểm thử, đồng thời áp dụng vào ví dụ driver Bluetooth hoặc tương đương."*

### 1. Mục tiêu
Xây dựng từ con số 0 một **Platform Character Driver (`bt_pwr_ctrl.ko`)** quản lý hai chân GPIO vật lý của module Bluetooth (`BT_REG_ON` cấp nguồn/reset và `BT_HOST_WAKE` nhận ngắt đánh thức), xuất giao diện `/dev/bt_pwr0` lên User Space để ứng dụng bật/tắt nguồn, kích xung hardware reset qua `ioctl()` và nhận sự kiện wake-up qua `poll()`.

### 2. Kiến thức áp dụng
- Khai báo Custom Node trong Device Tree (`.dts`) với `compatible`, `reg-on-gpios`, `host-wake-gpios`, `interrupts` (`[Playlist - Buổi 18, 19]`).
- Đăng ký `struct platform_driver` (`probe`, `remove`, `of_device_id`), quản lý GPIO Descriptor `devm_gpiod_get()`, đăng ký ngắt `devm_request_threaded_irq()` và VFS Character Device (`alloc_chrdev_region`, `cdev_add`, `class_create`, `device_create`, `file_operations`) (`[Playlist - Buổi 15]`, `[Mở rộng bổ sung]`).

### 3. Các bước thực hiện chi tiết
1. **Cập nhật Device Tree của board:**
   - Thêm node `bt_ctrl` ở cấp root `/` trong `.dts`: khai báo `compatible = "itv,bt-pwr-ctrl";`, `reg-on-gpios = <&gpio 17 GPIO_ACTIVE_HIGH>;` (nối ra LED/chân EN của module BT) và `interrupts = <27 IRQ_TYPE_EDGE_RISING>;` (nối nút nhấn hoặc chân `HOST_WAKE`).
   - Biên dịch riêng file `.dtb` (`make dtbs`), nạp sang phân vùng boot của board và kiểm tra sự xuất hiện của `/proc/device-tree/bt_ctrl/compatible`.
2. **Viết Kernel Module `bt_pwr_ctrl.c`:**
   - Hiện thực `bt_pwr_probe(struct platform_device *pdev)`: xin `reg_on` GPIO bằng `devm_gpiod_get()`, lấy số ngắt `platform_get_irq(pdev, 0)`, đăng ký ISR đếm số lần module đánh thức host và đánh thức `wait_queue`.
   - Hiện thực `struct file_operations`:
     - `.write`: nhận `'1'` hoặc `'0'` từ `copy_from_user()` để bật/tắt nguồn module (`gpiod_set_value`).
     - `.read`: trả về chuỗi trạng thái nguồn hiện tại + bộ đếm số lần nhận ngắt `HOST_WAKE` qua `copy_to_user()`.
     - `.unlocked_ioctl`: hỗ trợ mã lệnh `BT_IOC_HW_RESET` thực hiện kéo chân `BT_REG_ON` xuống `0` trong `50ms` rồi kéo lên `1`.
   - Hiện thực `bt_pwr_remove()` giải phóng sạch `device_destroy`, `class_destroy`, `cdev_del`, `unregister_chrdev_region`.
3. **Viết ứng dụng kiểm thử C `bt_ctrl_test.c` ở User Space:**
   - Mở `/dev/bt_pwr0`, gọi `ioctl(fd, BT_IOC_HW_RESET)`, dùng `poll()` chờ sự kiện ngắt `HOST_WAKE` và in thời gian phản hồi.

### 4. Tiêu chí kiểm chứng kết quả (Acceptance Criteria)
- [ ] `insmod bt_pwr_ctrl.ko` kích hoạt ngay hàm `probe()` (xác nhận trên `dmesg`), tự động xuất hiện `/dev/bt_pwr0` và IRQ nằm trong `/proc/interrupts`.
- [ ] Đo bằng đồng hồ/Logic Analyzer tại chân GPIO thấy xung Reset thấp kéo dài đúng `~50ms` khi chạy lệnh `ioctl`.
- [ ] Gỡ module bằng `rmmod bt_pwr_ctrl` rồi nạp lại 10 lần liên tiếp không phát sinh bất kỳ Kernel Warning, Oops hay rò rỉ tài nguyên nào.

---

## Lab 02: Bắt Gói & Phân Tích Chuyên Sâu Bản Tin Kết Nối Wi-Fi 802.11 Bằng `Wireshark`
- **Phụ trách chính:** **Minh**
- **Đối chiếu Follow-up Task:** *"Thực Hành Phân Tích Giao Thức Wi-Fi: Thực hiện phân tích và bắt gói các bản tin Wi-Fi, đặc biệt các bước associate và authentication, để xác định nguyên nhân lỗi kết nối thay vì chỉ kiểm tra kết quả kết nối cuối cùng."*

### 1. Mục tiêu
Thiết lập trạm thu gói tin không dây ở chế độ **Monitor Mode**, bắt trọn vẹn luồng gói tin IEEE 802.11 của board dự án trong **3 kịch bản thực tế** (Kết nối thành công chuẩn; Lỗi sai mật khẩu PSK; Lỗi lệch cấu hình bảo mật PMF `802.11w` / Cipher) và lập báo cáo phân tích từng gói bằng `Wireshark`.

### 2. Kiến thức áp dụng
- Công cụ quản lý không dây `iw`, `wpa_supplicant` / `wpa_cli`, `tcpdump` với header `IEEE802_11_RADIO` (`[Mở rộng bổ sung - Chuyên đề 4]`).
- Cấu trúc khung tin Management 802.11 (`Probe`, `Authentication 0x0b`, `Association Req/Resp 0x00/0x01`, `Deauthentication 0x0c`), khung `EAPOL` 4-Way Handshake và bảng mã `Status Code` / `Reason Code`.

### 3. Các bước thực hiện chi tiết
1. **Chuẩn bị giao diện Sniffer (trên Linux Laptop có USB Wi-Fi hỗ trợ Monitor hoặc trên board thứ 2):**
   ```bash
   sudo airmon-ng check kill   # Hoặc tắt NetworkManager trên card bắt gói để tránh nhảy kênh
   sudo iw phy phy1 interface add mon0 type monitor
   sudo ip link set mon0 up
   sudo iw dev mon0 set channel 6 HT20   # Đặt cố định đúng kênh mà Access Point đang phát!
   ```
2. **Thực hiện 3 ca bắt gói độc lập bằng `tcpdump`:**
   - **Ca 1 (Baseline chuẩn):** Chạy `sudo tcpdump -i mon0 -s 0 -y IEEE802_11_RADIO -w case1_normal.pcap`, sau đó trên board dự án cho kết nối vào AP bằng `wpa_cli` và lấy IP DHCP.
   - **Ca 2 (Cố tình cấu hình sai mật khẩu trong `wpa_supplicant.conf`):** Bắt ra file `case2_wrong_psk.pcap`.
   - **Ca 3 (Bật bắt buộc `ieee80211w=2` Protected Management Frames trên AP nhưng đặt `ieee80211w=0` trên board):** Bắt ra file `case3_pmf_mismatch.pcap`.
3. **Phân tích trên `Wireshark`:**
   - Áp filter `wlan.addr == <MAC_CUA_BOARD> && (wlan.fc.type == 0 || eapol)`.
   - Mở rộng cây *IEEE 802.11 wireless LAN* $\rightarrow$ *Fixed parameters* và *Tagged parameters (RSN Information)* của từng gói tin để chụp ảnh minh chứng.

### 4. Tiêu chí kiểm chứng kết quả (Acceptance Criteria)
- [ ] **File `case1_normal.pcap`:** Chỉ ra đầy đủ 8 mốc gói tin theo đúng thứ tự thời gian kèm số Sequence: `Probe Req` $\rightarrow$ `Probe Resp` $\rightarrow$ `Auth Req (Seq 1)` $\rightarrow$ `Auth Resp (Seq 2, Status=0)` $\rightarrow$ `Assoc Req` $\rightarrow$ `Assoc Resp (Status=0, AID)` $\rightarrow$ `EAPOL Msg 1, 2, 3, 4`.
- [ ] **File `case2_wrong_psk.pcap`:** Chứng minh được bằng gói tin rằng cả hai bước `802.11 Authentication` và `802.11 Association` **đều báo `Status = 0 (Success)`**, và lỗi chỉ xảy ra sau `EAPOL Message 2` với gói `Deauthentication` mang `Reason Code = 15` (hoặc `2`).
- [ ] **File `case3_pmf_mismatch.pcap`:** Chỉ ra chính xác gói `Association Response` trả về `Status Code != 0` (từ chối ngay tại bước Association mà chưa hề bước sang EAPOL).

---

## Lab 03: Giải Phẫu & Tài Liệu Hóa Ranh Giới Xử Lý Dữ Liệu Trên Linux Bluetooth Stack
- **Phụ trách chính:** **Dai**
- **Đối chiếu Follow-up Task:** *"Làm Rõ Bluetooth Stack: Xác định và ghi nhận phần xử lý dữ liệu Bluetooth trong dự án, bao gồm ranh giới giữa module Bluetooth, Bluetooth stack của Linux và tầng ứng dụng."*

### 1. Mục tiêu
Khảo sát trực tiếp hệ thống đang chạy trong dự án để vẽ sơ đồ kiến trúc chính xác đến từng tên file firmware, driver `.ko`, tiến trình daemon và kênh IPC, đồng thời dùng công cụ bắt gói nội bộ (`btmon` & `dbus-monitor`) chứng minh dữ liệu biến đổi như thế nào khi đi qua từng ranh giới.

### 2. Kiến thức áp dụng
- Kiến trúc phân tách Bluetooth Controller $\leftrightarrow$ HCI UART (`serdev` / `hci_uart`) $\leftrightarrow$ Kernel Bluetooth Core (`L2CAP`, `RFCOMM`, `SCO`) $\leftrightarrow$ User Space `BlueZ` (`bluetoothd` + `D-Bus`) (`[Mở rộng bổ sung - Chuyên đề 4]`).

### 3. Các bước thực hiện chi tiết
1. **Thu thập thông tin thực tế ở cả 3 tầng ngay trên board dự án:**
   ```bash
   # 1. Xác định cổng UART, chân GPIO và driver ở tầng Kernel / Device Tree
   dmesg | grep -iE "bluetooth|hci|btbcm|serdev|tty"
   lsmod | grep -E "bluetooth|hci_uart|rfcomm|bnep|btbcm"
   cat /proc/device-tree/*/bluetooth/compatible 2>/dev/null

   # 2. Kiểm tra thông tin Controller & phiên bản Firmware LMP nạp dưới module
   hciconfig -a
   btmgmt info

   # 3. Xác định các Daemon chạy ở User Space và giao diện D-Bus cung cấp cho App
   ps aux | grep -E "bluetoothd|obexd|pulseaudio|pipewire|hciattach"
   busctl tree org.bluez
   ```
2. **Bắt đồng thời dấu vết ở 2 ranh giới khi thực hiện quét, ghép đôi (Pair) và truyền dữ liệu với điện thoại:**
   - Mở Terminal 1 (Ranh giới **Kernel ↔ Module UART**): `btmon -w /tmp/hci_boundary.snoop`
   - Mở Terminal 2 (Ranh giới **Application ↔ BlueZ Stack**): `dbus-monitor --system "sender='org.bluez'" > /tmp/dbus_boundary.log`
   - Thực hiện kết nối từ ứng dụng dự án (hoặc `bluetoothctl`).
3. **Biên soạn tài liệu kiến trúc Bluetooth của dự án (1 trang sơ đồ + bảng phân định trách nhiệm).**

### 4. Tiêu chí kiểm chứng kết quả (Acceptance Criteria)
- [ ] Xuất được bảng phân ranh giới rõ ràng 4 lớp của dự án: (1) Chip/Firmware xử lý gì; (2) Driver UART/Kernel module nào đang chạy; (3) Daemon User Space nào quản lý profile; (4) Code ứng dụng của team gọi API gì (D-Bus / Socket `AF_BLUETOOTH`).
- [ ] Mở file `hci_boundary.snoop` trên `Wireshark` chỉ ra được rõ các gói `HCI Command` (`0x01`), `HCI Event` (`0x04`) và `ACL Data` (`0x02` bọc `L2CAP`/`RFCOMM`) đi qua cổng UART.

---

## Lab 04: Tự Xây Dựng Công Cụ Kiểm Thử Hệ Thống C (`usb_fs_diag`) Bằng POSIX System Calls
- **Phụ trách chính:** **Hieu**
- **Đối chiếu Follow-up Task:** *"Thực Hành Công Cụ Kiểm Thử Linux: Xây dựng hoặc bổ sung một công cụ Linux có chức năng tương tự các lệnh đọc và liệt kê file để kiểm thử trực tiếp driver hoặc thiết bị USB trong dự án."*

### 1. Mục tiêu
Viết hoàn chỉnh, biên dịch chéo (Cross-compile) và đóng gói thành một Yocto recipe riêng công cụ dòng lệnh bằng C (`usb_fs_diag`) có khả năng liệt kê thông tin chi tiết thư mục/device node (như `ls -la`), xuất dữ liệu file/device (như `cat`), và chạy chu trình ghi–đồng bộ phần cứng–đọc đối chiếu toàn vẹn dữ liệu (`verify`) không phụ thuộc vào bất kỳ lệnh shell hay thư viện đóng nào của khách hàng.

### 2. Kiến thức áp dụng
- Tổ chức dự án C với `Makefile` đa kiến trúc (`[Playlist - Buổi 1]`).
- Các System Calls trực tiếp trên VFS: `open()`, `read()`, `write()`, `lseek()`, `fsync()`, `close()`, `lstat()`, `opendir()`, `readdir()`, `closedir()` (`[Playlist - Buổi 2]`, `[Mở rộng bổ sung - Chuyên đề 6]`).
- Viết recipe `.bb` đơn giản để build riêng công cụ bằng `bitbake usb-fs-diag`.

### 3. Các bước thực hiện chi tiết
1. Hiện thực đầy đủ mã nguồn `usb_fs_diag.c` (dựa trên khung chuẩn tại **Mục 6.3 - Phần 5**), bổ sung thêm cờ dòng lệnh `-n <loops>` cho phép chạy lặp `N` chu kỳ kiểm thử bền bỉ (*Endurance Test*) và in thống kê tốc độ Ghi/Đọc trung bình (MB/s).
2. Viết `Makefile` hỗ trợ `CC ?= gcc` để vừa test trước trên máy Ubuntu, vừa cross-compile sang board đích bằng SDK Toolchain.
3. Dùng `strace ./usb_fs_diag list /dev` và `strace ./usb_fs_diag verify /mnt/usb_test 4096` để quan sát trực tiếp các System Calls thực thi bên dưới nhân Linux.
4. *(Nâng cao Yocto)* Tạo recipe `recipes-devtools/usb-fs-diag/usb-fs-diag_1.0.bb` và chạy **chỉ riêng lệnh `bitbake usb-fs-diag`** (tuyệt đối không build lại cả image!) rồi copy gói/binary sang board chạy thử.

### 4. Tiêu chí kiểm chứng kết quả (Acceptance Criteria)
- [ ] Mã nguồn biên dịch sạch với cờ `-Wall -Wextra -Werror` không có bất kỳ cảnh báo nào; tuyệt đối không dùng hàm `system()` hay `popen()` gọi lệnh shell có sẵn.
- [ ] Lệnh `./usb_fs_diag list /dev` hiển thị chính xác ký tự phân loại file (`c`, `b`, `d`, `l`, `-`), số Inode và kích thước.
- [ ] Lệnh `./usb_fs_diag verify /mnt/usb_test 10240` ghi đủ 10MB, gọi `fsync()`, đọc ngược lại kiểm chứng khớp 100% từng byte và báo tốc độ truyền thực tế của thiết bị.

---

## Lab 05: Hoàn Thiện Quy Trình Kiểm Thử Thực Chiến USB Driver (Host Enumeration, Mount & Gadget)
- **Phụ trách chính:** **Hieu**
- **Đối chiếu Follow-up Task:** *"Hoàn Thiện Kiểm Thử USB Driver: Bổ sung quy trình kiểm thử USB driver bằng thiết bị USB thực tế và công cụ kiểm tra ở tầng file system, thay vì chỉ bật driver có sẵn qua cấu hình."*

### 1. Mục tiêu
Thực hiện trọn vẹn kịch bản kiểm thử hai chiều cho ngoại vi USB trên board dự án (cả vai trò **USB Host** với ổ đĩa USB Flash thực tế lẫn vai trò **USB Device/Gadget** nối với máy tính), thu thập log Enumeration ở từng tầng và dùng chính công cụ `usb_fs_diag` vừa viết ở Lab 04 để nghiệm thu tầng File System.

### 2. Kiến thức áp dụng
- Quy trình 8 bước USB Enumeration, phân tích `Device/Configuration/Interface/Endpoint Descriptors`, theo dõi sự kiện Kernel `uevent`, mount/umount filesystem thủ công, xóa Page Cache (`/proc/sys/vm/drop_caches`) và cấu hình USB Gadget qua `ConfigFS` (`[Mở rộng bổ sung - Chuyên đề 6]`).

### 3. Các bước thực hiện chi tiết
1. **Kiểm thử quá trình nhận diện vật lý & Enumeration:**
   - Trước khi cắm USB, bật chạy ngầm `dmesg -w` và `udevadm monitor --kernel --property`.
   - Cắm thiết bị USB thực tế vào board: ghi nhận tốc độ thương lượng (`12Mbps Full-Speed` / `480Mbps High-Speed` / `5000Mbps SuperSpeed`), địa chỉ bus mới được cấp, cặp `idVendor:idProduct` và tên Kernel Driver đã bind (`lsusb -t` và `lsusb -v`).
2. **Kiểm thử Quản lý Mount Thủ công & Xóa bộ đệm RAM khi đọc/ghi:**
   - Nếu hệ thống tự mount thì `umount` ra trước để thực hành kiểm soát thủ công hoàn toàn:
     ```bash
     mkdir -p /mnt/usb_manual
     mount -t vfat -o rw,noatime /dev/sda1 /mnt/usb_manual
     ```
   - Chạy `./usb_fs_diag list /mnt/usb_manual`.
   - Ghi một tệp dữ liệu kiểm thử xuống `/mnt/usb_manual`, gọi `sync`, sau đó chạy `echo 3 > /proc/sys/vm/drop_caches` (xóa sạch bản lưu trong RAM của Linux để bắt buộc lần đọc tiếp theo phải đi xuyên qua VFS $\rightarrow$ `usb-storage` driver $\rightarrow$ cáp USB vật lý!) rồi dùng `./usb_fs_diag cat` / `verify` kiểm tra lại dữ liệu.
3. **Kiểm thử kịch bản lỗi rút nóng đột ngột (Surprise Removal Handling) & Chế độ USB Device:**
   - Quan sát phản ứng của Kernel Driver và mã lỗi trả về (`-EIO` / `-ENODEV`) trong công cụ `usb_fs_diag` khi rút thiết bị đột ngột và cắm lại (đảm bảo Kernel không bị Panic/treo cổng USB).
   - Nếu cổng dự án chạy chế độ **USB Device**, dùng `lsusb -v` và `usb_fs_diag` từ phía máy tính Linux Host để kiểm thử chiều ngược lại vào thẳng USB Gadget của board.

### 4. Tiêu chí kiểm chứng kết quả (Acceptance Criteria)
- [ ] Có biên bản kiểm thử ghi rõ đầy đủ thông số Enumeration thực tế của thiết bị (Bus, Device Address, VID:PID, Interface Class, Bulk IN/OUT Endpoint Address & MaxPacketSize).
- [ ] Thực hiện thành công toàn bộ chu trình `mount` $\rightarrow$ `drop_caches` $\rightarrow$ chạy `usb_fs_diag verify` 50 vòng liên tiếp báo `PASS 100%` $\rightarrow$ `umount` an toàn.

---

## Lab 06: Hiện Thực Hóa SPI Protocol Driver Hoàn Chỉnh Có Xử Lý Ngắt (`probe`, `spi_sync`, `Threaded IRQ`)
- **Phụ trách chính:** **Hieu**
- **Đối chiếu Follow-up Task:** *"Làm Rõ Cơ Chế SPI Driver: Xác định các hàm cần triển khai cho SPI driver, gồm hàm đăng ký, hàm probe và xử lý ngắt, nhằm bảo đảm driver không chỉ khai báo device tree để bật driver có sẵn."*

### 1. Mục tiêu
Tự tay viết, biên dịch thành module `.ko` và kiểm thử trên phần cứng thực tế một **SPI Protocol Driver riêng** (không dùng `spidev` có sẵn!), triển khai đầy đủ vòng đời đăng ký `spi_driver`, hàm `probe()`, giao dịch `spi_sync()` với bộ nhớ DMA-safe và cơ chế bắt ngắt ngoài qua `devm_request_threaded_irq()`.

### 2. Kiến thức áp dụng
- Toàn bộ nội dung `Buổi 18 (Device Tree)` + `Buổi 21.1–21.5 (SPI Driver)` trong Playlist kết hợp kiến trúc `Threaded IRQ` + `Wait Queue` trong **Chuyên đề 3 - Phần 5**.

### 3. Các bước thực hiện chi tiết
1. **Chuẩn bị phần cứng trên board (Raspberry Pi Zero W hoặc board dự án):**
   - Cách A (Nếu có chip SPI như MCP2515 / IMU / OLED SPI): Đấu nối `SCLK`, `MOSI`, `MISO`, `CS0`, chân `RST` và chân `INT` (nếu dùng OLED không có chân INT thì nối thêm 1 nút nhấn hoặc chân GPIO phát xung giả lập tín hiệu Data-Ready IRQ từ ngoại vi vào chân GPIO ngắt đã khai báo trong Device Tree!).
   - Cách B (Nếu chưa có module rời): Nối dây jumper **SPI Loopback (`MOSI` nối thẳng sang `MISO`)** và nối 1 chân GPIO kích ngắt để kiểm chứng thực tế dữ liệu truyền–nhận của `spi_sync()` ngay trên bus vật lý!
2. **Sửa Device Tree:** Vô hiệu hóa `spidev@0` (`status = "disabled";`), thêm node `custom-spi-sensor@0` với `compatible = "itv,custom-spi-sensor";`, khai báo `interrupt-parent` và `interrupts`.
3. **Triển khai Driver `custom_spi_drv.c` (theo khung chuẩn tại Mục 3.3 - Phần 5):**
   - Cài đặt `module_spi_driver()`, hàm `custom_spi_probe()`, `custom_spi_remove()`, `custom_spi_irq_top()`, `custom_spi_irq_thread()` và `custom_spi_fops`.
4. **Kiểm thử thực tế:**
   - Nạp `insmod custom_spi_drv.ko`, chạy ứng dụng User Space gọi `read(fd, ...)` (quan sát tiến trình ngủ chờ sự kiện với `0% CPU`).
   - Kích hoạt tín hiệu trên chân `INT` $\rightarrow$ quan sát trong `cat /proc/interrupts` số đếm ngắt tăng lên, hàm `custom_spi_irq_thread` gọi `spi_sync()` thu dữ liệu và trả ngay kết quả lên ứng dụng User Space!

### 4. Tiêu chí kiểm chứng kết quả (Acceptance Criteria)
- [ ] Giải thích rõ ràng trước Mentor vai trò từng hàm trong code của mình và lý do **tại sao bắt buộc gọi `spi_sync()` trong `Threaded IRQ` mà không được gọi trong `Top-Half Hard IRQ`**.
- [ ] `cat /proc/interrupts` hiển thị tên `custom_spi_dev` với bộ đếm ngắt tăng chính xác theo sự kiện phần cứng, dữ liệu đọc qua `/dev/custom_spi_dev` chính xác tuyệt đối.

---

## Lab 07: Kiểm Thử Truyền Nhận UART Full-Duplex Với Process / Thread, Shared Memory & IPC
- **Phụ trách chính:** **Hieu** (cùng **Minh** thực hành song song để lấp khoảng trống lập trình User Space Process/IPC).
- **Đối chiếu Follow-up Task:** *"Ôn Tập Process Và IPC: Củng cố kiến thức và thực hành về khác biệt giữa process và thread, vùng nhớ dùng chung và các cơ chế IPC trong Linux bằng một bài kiểm thử truyền nhận dữ liệu."*

### 1. Mục tiêu
Triển khai bài toán kiểm thử **UART Full-Duplex** của Mentor Kho theo **2 kiến trúc đối chứng** (Kiến trúc Đa luồng `Multi-threading` và Kiến trúc Đa tiến trình `Multi-processing + POSIX Shared Memory + Semaphore`) để nắm vững sự khác biệt thực tế về bộ nhớ, đồng bộ hóa và hiệu năng.

### 2. Kiến thức áp dụng
- Toàn bộ chuỗi bài giảng `Buổi 3 (Process)`, `Buổi 4 (Thread)`, `Buổi 8–11 (Pipe, MsgQueue, Shared Memory, Semaphore)` trong Playlist + lập trình `termios` Raw UART tại **Chuyên đề 5 - Phần 5**.

### 3. Các bước thực hiện chi tiết
1. **Thiết lập kết nối phần cứng UART Full-Duplex:**
   - Cách 1 (2 thiết bị — chuẩn như mô tả của Mentor Kho): Nối chéo cáp USB-to-UART từ **PC Test** (`TX` $\rightarrow$ `RX`, `RX` $\rightarrow$ `TX`, `GND` $\leftrightarrow$ `GND`) sang cổng UART phụ của **Board nhúng**. Trên Board chạy một tiến trình Responder nhận khung tin, đảo bit/cập nhật phản hồi và gửi trả lại ngay lập tức; trên PC chạy chương trình Kiểm thử Full-Duplex vừa bơm gói mới liên tục vừa thu gói phản hồi về đối chiếu.
   - Cách 2 (Loopback tự thân kiểm thử nhanh): Nối trực tiếp chân `TX` vào chân `RX` trên cùng cổng UART để dữ liệu phát ra lập tức quay về bộ thu đồng thời 100%.
2. **Phiên bản 1 — Đa luồng (`uart_test_threads`):** Chạy chương trình mẫu tại **Mục 5.2 - Phần 5** sử dụng 2 luồng `pthread` chia sẻ trực tiếp `struct frame_ring_queue` trong RAM của cùng 1 Process, đồng bộ bằng `pthread_mutex_t` và `pthread_cond_t`.
3. **Phiên bản 2 — Đa tiến trình (`uart_test_ipc`):**
   - Dùng `fork()` tách thành 2 Process độc lập (**Process A: TX Sender** và **Process B: RX Receiver & Verifier**).
   - Tạo vùng nhớ dùng chung bằng `shm_open("/uart_test_shm", ...)` + `mmap(MAP_SHARED)` chứa Ring Buffer các khung tin kỳ vọng, đồng bộ truy cập giữa 2 Process bằng **POSIX Semaphores** (`sem_empty`, `sem_full`, `sem_mutex` khởi tạo với `pshared = 1`).
4. **Đo kiểm Stress Test:** Đẩy tốc độ baudrate lên `921600 bps`, truyền liên tục `10.000` gói tin (mỗi gói 64–256 bytes) song công.

### 4. Tiêu chí kiểm chứng kết quả (Acceptance Criteria)
- [ ] Cả hai phiên bản (Multi-thread và Multi-process Shared Memory) đều truyền và đối chiếu thành công `10.000 / 10.000` gói tin ở chế độ song công (`FAIL = 0`, `Timeout = 0`).
- [ ] Không để sót tiến trình **Zombie** khi kết thúc và dọn dẹp sạch sẽ file trên `/dev/shm` khi nhận tín hiệu `Ctrl+C` (`SIGINT`).
- [ ] So sánh và giải thích được trên code thực tế vì sao ở bản Thread chỉ cần truyền con trỏ cục bộ của Process, còn ở bản Process bắt buộc phải ánh xạ qua `mmap(MAP_SHARED)`.

---

## Lab 08 (Lab Bổ Trợ Nâng Cao Cho Cả Nhóm): Build Độc Lập Kernel/Recipe Trên Yocto & Thực Hành U-Boot Verified Boot
- **Phụ trách:** **Minh**, **Dai**, **Hieu**
- **Mục đích:** Xóa bỏ hoàn toàn thói quen build lại toàn bộ Yocto image (Minh, Dai) và trực tiếp trải nghiệm cơ chế ký/xác thực chữ ký số từ U-Boot lên Kernel (Dai, Hieu).

### 1. Mục tiêu
1. Thực hiện sửa cấu hình Linux Kernel + sửa code 1 recipe trong Yocto và cập nhật lên board trong **dưới 3 phút** bằng lệnh BitBake đơn lẻ & `devtool`.
2. Tạo cặp khóa RSA-2048, đóng gói và ký một **Signed FIT Image (`fitImage.itb`)**, sau đó cố tình sửa 1 byte trong ảnh Kernel để chứng minh U-Boot Verified Boot phát hiện và chặn đứng quá trình boot giả mạo.

### 2. Kiến thức áp dụng
- Quy trình `bitbake virtual/kernel`, `devtool` (**Chuyên đề 2**) và quy trình `openssl` + `mkimage` FIT Signature (**Chuyên đề 7**).

### 3. Các bước thực hiện chi tiết
1. **Phần A — Tối ưu vòng lặp Yocto:**
   - Chạy `bitbake virtual/kernel -c menuconfig`, bật thêm 1 module chẩn đoán (ví dụ `CONFIG_IKCONFIG=m`), chạy `bitbake virtual/kernel -c diffconfig` lấy file fragment `.cfg`.
   - Biên dịch riêng Kernel bằng `bitbake virtual/kernel -c compile -f && bitbake virtual/kernel -c deploy` (đo thời gian thực hiện so với build cả image).
   - Dùng `devtool modify usb-fs-diag`, sửa 1 dòng in phiên bản trong code C, chạy `devtool build usb-fs-diag` và `devtool deploy-target usb-fs-diag root@<board-ip>`.
2. **Phần B — Thực hành chuỗi xác thực chữ ký FIT Image (có thể chạy trên U-Boot Sandbox ngay trên Ubuntu hoặc U-Boot QEMU ARM mà không sợ làm hỏng board dự án!):**
   - Biên dịch U-Boot cấu hình `sandbox_defconfig` (hoặc `qemu_arm64_defconfig`) với `CONFIG_FIT=y` và `CONFIG_FIT_SIGNATURE=y`.
   - Sinh cặp khóa `keys/prod_key.key` & `.crt` bằng `openssl`, tạo file `fit_kernel.its` và ký ảnh bằng lệnh `mkimage -f fit_kernel.its -K u-boot.dtb -k keys -r fitImage.itb`.
   - Kiểm tra trường hợp hợp lệ bằng công cụ kiểm chứng chính thức của U-Boot: `./tools/fit_check_sign -f fitImage.itb -k u-boot.dtb` $\rightarrow$ quan sát thông báo `Verified OK!`.
   - Dùng lệnh `printf '\xff' | dd of=fitImage.itb bs=1 seek=1024 count=1 conv=notrunc` (giả lập kẻ tấn công sửa đúng 1 byte trong vùng dữ liệu Kernel trên Flash) rồi chạy lại `fit_check_sign` / `bootm` $\rightarrow$ quan sát U-Boot báo lỗi **`Bad Data Hash` / `RSA Signature Verification Failed`** và từ chối khởi chạy!

### 4. Tiêu chí kiểm chứng kết quả (Acceptance Criteria)
- [ ] Thực hiện thành thạo việc cập nhật riêng Kernel/DTB/App trên Yocto trong dưới 3 phút mà không gọi `bitbake <image-name>`.
- [ ] Demo trực tiếp kết quả `Verified OK` khi chữ ký hợp lệ và `Verification Failed` khi ảnh `fitImage.itb` bị can thiệp 1 byte, qua đó giải thích trôi chảy toàn bộ **Chain of Trust** từ `BootROM + OTP/eFuse` đến `Kernel`.

---

## 📋 Bảng Ma Trận Kiểm Tra & Nghiệm Thu Sau Đào Tạo (Mentor Post-Audit Sign-Off)

| STT | Hạng mục nghiệm thu kỹ thuật | Kỹ sư chịu trách nhiệm | Bài Lab đối chiếu | Hình thức Mentor kiểm tra nghiệm thu |
| :-: | :--- | :---: | :-: | :--- |
| **1** | Tự viết hoàn chỉnh Platform/Char Driver điều khiển phần cứng (GPIO + IRQ + `ioctl` + `poll`) từ Device Tree lên User Space | **Kho & Dai** | **Lab 01** | Kiểm tra code `.c`/`.dts`, nạp nóng `.ko`, đo xung thực tế và vấn đáp luồng `VFS -> cdev -> fops`. |
| **2** | Bắt gói Monitor Mode và chỉ ra chính xác lỗi ở bước `Auth`, `Assoc` hay `4-Way Handshake` trên `Wireshark` | **Minh** | **Lab 02** | Mở trực tiếp 3 file `.pcap` trên `Wireshark`, yêu cầu giải thích ý nghĩa từng `Status/Reason Code`. |
| **3** | Sơ đồ hóa và chứng minh bằng log `btmon` / `D-Bus` ranh giới xử lý dữ liệu Bluetooth trong dự án | **Dai** | **Lab 03** | Rà soát tài liệu kiến trúc Bluetooth dự án và đối chiếu trên file trace `hci_boundary.snoop`. |
| **4** | Tự xây dựng công cụ C `usb_fs_diag` bằng System Calls thay thế `ls`, `cat` và kiểm tra toàn vẹn đọc/ghi | **Hieu** | **Lab 04** | Chạy `strace` kiểm tra System Calls, review code xử lý lỗi và tốc độ đo sau khi `fsync`. |
| **5** | Quy trình kiểm thử USB Enumeration 8 bước, xử lý `mount` thủ công, xóa Page Cache và kiểm thử rút nóng | **Hieu** | **Lab 05** | Thực hành cắm thiết bị USB trước mặt Mentor, giải thích output `lsusb -v/-t` và chạy Stress Test. |
| **6** | Hiện thực SPI Protocol Driver riêng có `probe()`, kiểm tra `CHIP_ID`, bộ nhớ DMA-safe và `Threaded IRQ` | **Hieu** | **Lab 06** | Kiểm tra `custom_spi_drv.c`, xác nhận không dùng biến Stack cho DMA và test ngắt thực tế trên `/proc/interrupts`. |
| **7** | Giải bài toán kiểm thử UART Full-Duplex 10.000 gói bằng cả Multi-threading và Multi-process Shared Memory + Semaphore | **Hieu & Minh** | **Lab 07** | Chạy truyền song công ở `921600 bps`, kiểm tra `0% packet loss`, không còn Zombie hay rác `/dev/shm`. |
| **8** | Làm chủ build độc lập Kernel/Recipe với BitBake/`devtool` và demo xác thực chữ ký số U-Boot FIT Image | **Dai, Minh, Hieu** | **Lab 08** | Thực hành sửa nhỏ Kernel deploy trong `< 3 phút` và demo chặn đứng ảnh `fitImage.itb` bị sửa 1 byte. |
