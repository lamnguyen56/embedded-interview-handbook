# BỘ CÂU HỎI PHỎNG VẤN THEO TỪNG MODULE TRONG CV (TỪ CƠ BẢN ĐẾN CHUYÊN SÂU)

- **Ứng viên:** Nguyễn Thừa Lâm
- **Vị trí mục tiêu:** Automotive Embedded Software Engineer (Embedded Linux & Bare-metal/RTOS)
- **Phương pháp thiết kế:** Chia tách độc lập **13 Module/Chủ đề kỹ thuật đúng theo CV** (đối chiếu sát kiến trúc thực tế của dự án Dolphin+ TCC8030, Renault IVI, DongAh, STM32F411 & Raspberry Pi 3B+). Trong **mỗi Module**, bộ câu hỏi đi theo hình tháp **4 cấp độ tăng dần**:
  1. **`[Cơ bản]`** — Vai trò kiến trúc, nguyên lý nền tảng & vị trí của module trong hệ thống.
  2. **`[Trung bình]`** — Luồng hoạt động chi tiết, thanh ghi/API, cấu trúc dữ liệu & giao thức thực tế.
  3. **`[Nâng cao]`** — Xử lý bất đồng bộ, máy trạng thái (State Machine), đồng bộ đa luồng/đa nhân & giám sát lỗi.
  4. **`[Chuyên sâu]`** — Xử lý sự cố khó (Troubleshooting), tình huống biên (mất nguồn, nhiễu, race condition) & đánh đổi thiết kế (Trade-offs).

---

## Bảng tổng hợp 13 Module (52 Câu hỏi)

| Mã | Tên Module / Công nghệ trong CV | Cơ bản | Trung bình | Nâng cao | Chuyên sâu | Tổng |
|:---:|---|:---:|:---:|:---:|:---:|:---:|
| **M01** | Kiến trúc Multi-core SoC Dolphin+ TCC8030, Display Flow (`VIOC`/`LVDS`) & System Management (`SM`) | 1 | 1 | 1 | 1 | **4** |
| **M02** | FPD-Link III Driver (`DS90UB947-Q1` / `DS90UB948-Q1`) & I2C Bus Architecture | 1 | 1 | 1 | 1 | **4** |
| **M03** | Touch Panel Driver (`ATMXT449TD-A`) & Multi-core Touch Framework (`CA7` ↔ `CA53`) | 1 | 1 | 1 | 1 | **4** |
| **M04** | Camera Subsystem (`V4L2`, `DMABUF` Zero-Copy & Freeze Detection) | 1 | 1 | 1 | 1 | **4** |
| **M05** | USB Software Update (`SwUpdateUSB`), A/B Dual-Bank & Bootloader Rollback | 1 | 1 | 1 | 1 | **4** |
| **M06** | Hệ thống Chẩn đoán Tập trung `DLT` (`dlt-daemon`) & Multi-core `Flightlog` | 1 | 1 | 1 | 1 | **4** |
| **M07** | Multi-core Failsafe / Watchdog & Bảo toàn Crash Log (`SRAM CA7` / `PMU CR5`) | 1 | 1 | 1 | 1 | **4** |
| **M08** | System Failure Monitoring (`SFM`), Giao tiếp Liên nhân (`IPC/IDC`) & Ghi lỗi `EEPROM` | 1 | 1 | 1 | 1 | **4** |
| **M09** | Embedded Linux, Yocto Project, Kernel Drivers & System Profiling | 1 | 1 | 1 | 1 | **4** |
| **M10** | C/C++ Nhúng, `WindowManager` (IVI), Multithreading/IPC, CMake & `MISRA C/C++` | 1 | 1 | 1 | 1 | **4** |
| **M11** | Mạng Giao tiếp Ô tô: `CAN_HS`, `CAN FD`, `LIN` (`Vector CANoe` & `PicoScope`) | 1 | 1 | 1 | 1 | **4** |
| **M12** | Lập trình Thanh ghi Bare-metal `STM32F411` (DMA/IRQ/UART/ADC) & Custom Flash Bootloader | 1 | 1 | 1 | 1 | **4** |
| **M13** | Quy trình `V-Model`, `A-SPICE` (`SWE.1`–`SWE.6`), `Functional Safety` & Debug (`GDB` / `GHS Probe`) | 1 | 1 | 1 | 1 | **4** |
| | **Tổng cộng** | **13** | **13** | **13** | **13** | **52** |

---

## MODULE 01: Kiến trúc Multi-core SoC Dolphin+ TCC8030, Display Flow & System Management (SM)

### M01-Q1 `[Cơ bản]`
Trên SoC đa nhân không đồng nhất **Dolphin+ TCC8030** (gồm `Cortex-A53`, `Cortex-A7` và `Cortex-R5`), kiến trúc dự án Digital Cluster phân chia nhiệm vụ và môi trường chạy (Embedded Linux vs Bare-metal) cho từng nhân như thế nào? Tại sao nhân `Cortex-R5` luôn được thiết kế khởi động đầu tiên để quản lý nguồn và tín hiệu `ACC` / `Wake-up`?
- **Key points:**
  - Phân vai theo đặc tính vi kiến trúc: `Cortex-R5` (Bare-metal, real-time tất định, khởi động vài ms) nắm giữ System Management (`SM`), CAN, SFM, Watchdog, FBL và điều khiển nguồn/reset cho các nhân khác; `Cortex-A7` (Bare-metal sub-core) đảm trách `G2D` đồ họa khởi động sớm, `VIOC`/`LVDS`, `IOBUS I2C`, `FPD-Link III` và `Touch Driver`; `Cortex-A53` chạy Embedded Linux gánh `3D GPU` (`ClusterGUI`), `V4L2 Camera`, `MP4`, `DLT` và `SwUpdateUSB`.
  - `CR5` nằm trong miền nguồn khởi động sớm, nhận trực tiếp tín hiệu đánh thức (`IGN`/`CAN Wake-up`) và chủ động điều khiển chân GPIO `ACC` ngay ở đầu hàm `main` sau boot để cấp nguồn có kiểm soát cho màn hình/ngoại vi trước khi `CA7` và `CA53` hoàn tất khởi tạo.
  - Đảm bảo tính cô lập miền an toàn (**Domain Isolation**): nếu Linux trên `CA53` gặp sự cố hoặc reboot, `CR5` và `CA7` vẫn duy trì kết nối xe và hiển thị lớp an toàn cơ bản.

### M01-Q2 `[Trung bình]`
Hãy giải thích luồng dữ liệu hiển thị (**Display Pipeline**) trên Dolphin+ TCC8030 thông qua khối phần cứng **`VIOC` (Video Input/Output Controller)** và cổng **`LVDS`**. Việc cấu hình bộ trộn lớp `WMIX` với thứ tự ưu tiên lớp phủ (`OVP = 0x12`: `CA7 G2D` trên cùng → `CA53 3D GPU` ở giữa → `V4L2 Video` dưới đáy) mang lại lợi ích thực tế gì khi xe vừa bật khóa điện và khi tài xế gài số lùi xem Camera?
- **Key points:**
  - Khối `VIOC` sử dụng các kênh đọc DMA (`RDMA`) lấy dữ liệu đồng thời từ 3 nguồn bộ nhớ hệ thống (`CA7 G2D`, `CA53 3D GPU`, `V4L2`), đưa qua bộ trộn `WMIX` để xuất định dạng `RGB888` cùng xung đồng bộ (`PCLK`, `HSync`, `VSync`, `DE`) ra bộ điều khiển `LVDS` (chuẩn OpenLDI/VESA).
  - Đặt `CA7 G2D` ở lớp trên cùng giúp hiển thị tức thì các icon/cảnh báo khởi động sớm (Early Tell-tales/Opening draw) trong khi Linux và 3D GPU trên `CA53` vẫn đang boot.
  - Đặt `CA53 3D GPU` nằm trên `V4L2` cho phép khi vào số lùi, ứng dụng `ClusterGUI` chỉ cần làm trong suốt (alpha transparency / punch-through) vùng khung hình camera để lộ lớp video `V4L2` bên dưới mà vẫn vẽ đè được các nút bấm cảm ứng/vạch dẫn hướng sắc nét lên trên mặt video mà không cần CPU trộn pixel bằng phần mềm.

### M01-Q3 `[Nâng cao]`
Trong quá trình chuyển đổi trạng thái hệ thống (**Startup, Normal Run, Shutdown, Reset**), module **System Management (`SM`)** điều phối luồng thực thi giữa môi trường Bare-metal (`CR5`/`CA7`) và Linux (`CA53`) qua những kênh giao tiếp và ràng buộc thời gian (timing budget) nào?
- **Key points:**
  - Khi **Wake-up**: `CR5` bật `ACC` → `CA7` phải hoàn tất khởi tạo `VIOC + LVDS` trong giới hạn timing nghiêm ngặt (ví dụ `<= 150 ms`) trước khi khởi tạo chuỗi I2C cho FPD-Link III Ser/Des và bật đèn nền TFT, tránh hiện tượng chớp/rác màn hình; song song đó `CA53` boot Linux và đồng bộ trạng thái `E_SYS_STAT` (`INIT` → `STARTUP` → `OPENING_DRAW` → `RUN`).
  - Khi **Shutdown / Reset**: `CR5` phát hiện `IGN OFF` trong vòng lặp `10ms` hoặc nhận yêu cầu reset hệ thống → gửi thông báo qua **IDC** lên `SystemManagement App` trên `CA53` → `CA53` phát tiếp qua các POSIX Message Queue (`/msg_Sys_to_CameraApp`, `/msg_Sys_to_TouchFrw`, ...) để các service dừng stream, đóng thiết bị, flush log/dữ liệu sạch sẽ rồi gửi cờ xác nhận (`A53TransCondition`) về `CR5` trước khi cắt nguồn/reset toàn chip.

### M01-Q4 `[Chuyên sâu]`
Phân tích tình huống **Race Condition cấp hệ thống** khi tài xế tắt rồi bật lại chìa khóa cực nhanh (**Fast `IGN OFF` → `IGN ON` toggle**) hoặc sụt áp đề máy (**Cranking**) đúng vào lúc `CR5` vừa gửi lệnh `E_SYS_STAT_SHUTDOWN` khiến Linux trên `CA53` đang dở dang quá trình đóng service/unmount. Nếu thiết kế không chặt, lỗi gì sẽ xảy ra và bạn thiết kế máy trạng thái trên `SM` như thế nào để khắc phục triệt để?
- **Key points:**
  - Nguy cơ **Split-Brain / State Desynchronization**: nếu `CR5` thấy `IGN ON` mới mà quay thẳng về trạng thái `RUN` trong khi Linux trên `CA53` đã đi qua điểm không thể quay lui của quá trình tắt (đã hủy IPC queues/dừng daemon), `CR5` tưởng `CA53` còn sống nhưng màn hình chính thực tế sẽ treo đen cho tới khi tháo cọc bình ắc-quy.
  - Thiết kế State Machine chống đua lệnh trên `CR5`: coi trạng thái `SHUTTING_DOWN` là **pha cam kết không thể hủy ngang (non-abortable transition)** — nếu xuất hiện `IGN ON` mới giữa pha này, `CR5` chỉ chốt cờ `pending_wakeup = TRUE` và tiếp tục đợi `CA53` hoàn tất tắt (hoặc hết hard-timeout bảo vệ).
  - Ngay sau khi `CA53` kết thúc pha tắt an toàn, `CR5` thực hiện một xung **Clean Hardware Reset / Power-Cycle** cho miền `CA53`/`CA7` rồi lập tức bắt đầu lại chu trình `WAKE-UP` sạch từ đầu nhờ cờ `pending_wakeup`.

---

## MODULE 02: FPD-Link III Driver (DS90UB947-Q1 / DS90UB948-Q1) & Kiến trúc Bus I2C

### M02-Q1 `[Cơ bản]`
Trong dự án Digital Cluster trên Dolphin+ TCC8030, tại sao phải sử dụng cặp chip **Serializer `DS90UB947-Q1`** và **Deserializer `DS90UB948-Q1`** thay vì đi dây LVDS trực tiếp tới màn hình? Hãy giải thích cơ chế **Bidirectional Control Channel (Back-channel I2C Pass-through)** và lý do dự án phải xây dựng thêm `IOBUS I2C Driver` trên nhân `Cortex-A7` (dựa trên nguyên mẫu API của `MICOM I2C` trên `CR5`)?
- **Key points:**
  - Tín hiệu song song LVDS (4 cặp data + 1 cặp clock ở `PCLK ~58.7 MHz`) dễ suy hao, lệch pha (skew) và nhiễm nhiễu EMI khi đi cáp dài trên xe; cặp Ser/Des gom toàn bộ video **OpenLDI/LVDS**, âm thanh **I2S** và tín hiệu điều khiển vào 1–2 đường truyền vi sai tốc độ cao **FPD-Link III** (cáp đồng trục Coax hoặc xoắn đôi STP) chống nhiễu vượt trội.
  - **Bidirectional Control Channel** ghép kênh đường điều khiển I2C/GPIO tốc độ thấp đi ngược/xuôi ngay trên cùng sợi cáp FPD-Link III; thông qua cấu hình `I2C Pass-Through` và `Slave ID / Slave Alias`, nhân `CA7` có thể cấu hình trực tiếp cả `DS90UB948-Q1` lẫn `Touch Controller` nằm ở phía màn hình xa.
  - Trên TCC8030, khối I2C thuộc miền `MICOM` do `CR5` quản lý khác biệt về vùng thanh ghi và bộ điều khiển ngắt với khối I2C thuộc miền `IOBUS` nối ra Serializer; việc xây dựng `IOBUS I2C Driver` + cấu hình GIC interrupt trên `CA7` nhưng giữ nguyên prototype API của `CR5` giúp tái sử dụng thiết kế kiến trúc và đặt toàn bộ chuỗi điều khiển màn hình nằm gọn trên nhân `CA7`.

### M02-Q2 `[Trung bình]`
Hãy trình bày trình tự khởi tạo phần cứng và các nhóm thanh ghi cốt lõi bạn đã cấu hình trên **`DS90UB947-Q1` (Serializer)** và **`DS90UB948-Q1` (Deserializer)** để khớp hoàn toàn với tín hiệu đầu ra của khối `VIOC` & `LVDS`? Nếu cấu hình sai chuẩn ánh xạ bit màu (OpenLDI/VESA vs SPWG/JEIDA), hiện tượng trên màn hình thực tế sẽ trông như thế nào?
- **Key points:**
  - Tuân thủ **Power-up Sequencing**: đảm bảo nguồn ổn định mới kéo chân `PDB` (Power-Down Bar) lên mức cao, thực hiện Digital Reset (`0x01` `RESET0`/`RESET1`), kiểm tra địa chỉ `0x00` (I2C Device ID) và chọn cổng truy cập `0x1E` / `0x34` (Port Select).
  - Các thanh ghi khớp thông số truyền hình ảnh: chế độ cáp Coax hay Twisted-pair (`0x5B[7]` trên 947 / `0x23[3]`, `0x37` trên 948), chế độ Single-link hay Dual-link (`0x5B[1]` `FORCE_DUAL` / `0x34[4:3]` `FPD3_INPUT_MODE`, `0x49[1:0]` `FPD3_OUT_MODE`), độ sâu màu 24-bit `RGB888` hay 18-bit (`0x12[2]` / `0x22[2]`), chế độ tự động nhận Pixel Clock (`0x03[1]` `PCLK Auto`) và bật `OUTPUT_ENABLE` (`0x02[7]`).
  - Thanh ghi `0x4F[7:6]` (`OLDI_MAPSEL` & `OLDI_IN_MODE`): nếu khối `VIOC`/`LVDS` của SoC xuất chuẩn **VESA** (cặp bit MSB nằm ở cặp lane thứ 4) nhưng Ser/Des hoặc màn hình giải mã theo **SPWG/JEIDA** (MSB trộn ở các lane thấp), màn hình vẫn lên đúng bố cục và đồng bộ khung hình nhưng bị **sai lệch dải màu nghiêm trọng (color banding / solarization)** ở các vùng chuyển màu mịn.

### M02-Q3 `[Nâng cao]`
Tại sao trong thiết kế driver cho `DS90UB947-Q1` và `DS90UB948-Q1` trên nhân `CA7`, giai đoạn `INITIAL` / `DEINITIAL` lại dùng **Synchronous I2C (blocking)**, nhưng khi sang trạng thái `RUN` (trong tác vụ chu kỳ `10ms`) bắt buộc phải chuyển sang **Asynchronous I2C State Machine**? Hãy mô tả luồng phối hợp của 4 API (`Main_PreProcess`, `TransferComplete`, `IsFinishTransfer`, `Main_PostProcess`) và các mã lỗi chẩn đoán gửi về **SFM**.
- **Key points:**
  - Trên cùng một kênh I2C của màn hình có nhiều IC Slave cùng chia sẻ (Ser, Des, Touch IC...); nếu dùng Synchronous I2C (chờ polling tới khi truyền xong nhiều khung lệnh hoặc bị kẹt retry) ngay trong hàm chạy định kỳ sẽ làm **lố deadline của tác vụ `10ms` (`10ms task overrun`)**, khiến việc đọc cảm ứng và các tác vụ thời gian thực khác bị trễ dây chuyền.
  - Luồng **Async I2C State Machine**: tới khe thời gian được cấp (mỗi `100ms`), bộ điều phối gọi `Main_PreProcess` phát khung I2C đầu tiên rồi thoát ngay để CPU làm việc khác; mỗi khi ngắt I2C trên GIC báo xong 1 khung, callback `TransferComplete(event)` tự đẩy tiếp khung kế tiếp trong bảng `main_10ms_mgt`; ở các nhịp `10ms`, `IsFinishTransfer()` trả `E_PROCESSING` (đang bận), `E_FAILURE` (quá số lần retry NACK/Abort) hoặc `E_SUCCESS` để gọi `Main_PostProcess` phân tích kết quả.
  - Tại `Main_PostProcess`, driver kiểm tra thanh ghi trạng thái của **947** (`0x0C[0]` `LINK_DETECT` → `E_SYS_FPD3SER_CABLE_ERR`, `0x0C[2]` `PCLK_DETECT` → `E_SYS_FPD3SER_PCLK_ERR`, `0x0C[1]` / BIST CRC → `E_SYS_FPD3_SER_DES_CRC`, `0x5A` `FPD3_LINK_RDY`) và **948** (`0x1C` Deserializer `LOCK` → `E_SYS_FPD3DES_NOT_LCK`, `E_SYS_FPD3DES_SER_IN_ERR`, `E_SYS_I2S_FIFO_ORUN`/`URUN`), đối chiếu `previous_failure_st` vs `current_failure_st` để bật/xóa cờ lỗi chính xác trên **SFM**.

### M02-Q4 `[Chuyên sâu]`
Giả sử xe chạy qua vùng nhiễu điện từ (EMI) mạnh hoặc giắc cáp FPD-Link III bị rung lỏng thoáng qua làm rớt tín hiệu `LOCK` giữa `DS90UB947-Q1` và `DS90UB948-Q1`. Khi đó, một lệnh đọc I2C gửi xuyên qua back-channel tới Deserializer hoặc Touch IC sẽ gây hiện tượng gì trên đường `SCL` của SoC? Bạn thiết kế cơ chế cô lập lỗi và phục hồi đường truyền (**Link Recovery**) như thế nào để một sự cố cáp không làm treo chết toàn bộ bus I2C trên nhân `CA7`?
- **Key points:**
  - Khi thực hiện giao dịch I2C từ xa qua FPD-Link III back-channel, Serializer `DS90UB947-Q1` giữ chân `SCL` ở mức thấp (**I2C Clock Stretching**) trong lúc đợi phản hồi từ phía Deserializer; nếu đường cáp mất `LOCK`, đường `SCL` sẽ bị giữ chặt cho tới khi hết hạn bộ đếm **BCC Watchdog Timer** nội bộ của 947, sau đó mới trả `NACK`/Abort.
  - Biện pháp chống nghẽn bus & cô lập lỗi: (1) cấu hình thanh ghi BCC Watchdog Timer của `DS90UB947-Q1` ở mức timeout ngắn tối ưu (vài ms, nhỏ hơn chu kỳ `10ms` task); (2) giới hạn `max_retry` nghiêm ngặt trong async transfer manager; (3) áp dụng **Link-State Gatekeeping** — kiểm tra trạng thái `LINK_DETECT`/`LOCK` trên Serializer cục bộ *trước* khi xếp lịch giao dịch I2C sang địa chỉ từ xa (nếu mất link thì bỏ qua khe đọc Deserializer/Touch từ xa và ghi nhận lỗi cáp ngay để nhường CPU/bus cho các thiết bị cục bộ).
  - Khi phát hiện đường truyền có `LOCK` trở lại (`previous_failure == ON` → `current_failure == OFF`): driver tự động kích hoạt chuỗi **Re-initialization / Refresh cấu hình** cho Deserializer và ngoại vi phía màn hình để đảm bảo màn hình phục hồi hiển thị sạch sẽ phòng trường hợp đầu xa vừa bị sụt nguồn cục bộ.

---

## MODULE 03: Touch Panel Driver (ATMXT449TD-A) & Multi-core Touch Framework (CA7 ↔ CA53)

### M03-Q1 `[Cơ bản]`
Hãy mô tả kiến trúc tổng thể của hệ thống cảm ứng (Touch Subsystem) trên nền tảng Dolphin+ TCC8030: dữ liệu chạm đi từ chip điều khiển cảm ứng **`ATMXT449TD-A`** (màn hình `800x480`) qua những tầng phần mềm và nhân xử lý nào để đến được ứng dụng giao diện `GUI` trên Linux? Giao thức **Object-based Protocol** của dòng chip maXTouch khác với các IC I2C thanh ghi cố định thông thường ở điểm nào?
- **Key points:**
  - Hành trình liên nhân 4 chặng: IC `ATMXT449TD-A` (kết nối qua I2C + chân báo ngắt `CHG`) → **`ATMXT449TD` Touch Driver** (chạy Bare-metal trên `CA7`) → **`A7TouchPanelFramework`** (`CA7`) → truyền liên nhân qua **IDC (`E_FUNC_ID_TOUCH`)** → **`A53TouchPanelFramework`** (Linux service trên `CA53`) → phân phối qua **POSIX Message Queue** tới các tiến trình `Client GUI App`.
  - Khác với IC thường có địa chỉ thanh ghi cứng bất biến, họ chip **Atmel/Microchip maXTouch** tổ chức toàn bộ chức năng thành các **Objects** (`T5`, `T6`, `T7`, `T24`, `T27`, `T44`, `T100`...) có địa chỉ bắt đầu, kích thước và dải `Report ID` thay đổi động tùy phiên bản firmware của IC.
  - Do đó, ở bước khởi tạo (`INITIAL`), driver bắt buộc phải đọc `ID Information` và duyệt **Object Table** trước tiên để ánh xạ động địa chỉ thực tế (`T5_address`, `T44_address`, `T100_reportid_min/max`, ...) vào RAM trước khi cấu hình hay đọc sự kiện.

### M03-Q2 `[Trung bình]`
Khi người dùng chạm hoặc thực hiện thao tác vuốt/thu phóng trên màn hình, trình tự đọc và giải mã bản tin không chặn (Asynchronous I2C) trong **`ATMXT449TD` Driver** trên nhân `CA7` diễn ra như thế nào giữa chân ngắt `CHG` và các Object **`T44`**, **`T5`**, **`T100`**, **`T24`**, **`T27`**?
- **Key points:**
  - Khi có sự kiện chạm thay đổi, IC kéo chân `CHG` xuống mức thấp (bắt qua GPIO interrupt hoặc đọc thanh ghi trạng thái ngắt chuyển tiếp từ FPD-Link III Serializer) để bật cờ báo có sự kiện chờ đọc trong chu kỳ `10ms`.
  - Chuỗi đọc **Async I2C theo phiên**: bước 1 đọc Object **`T44` (Message Count)** để biết chính xác hiện có bao nhiêu bản tin đang xếp hàng trong IC; bước 2 lặp đọc từng bản tin qua địa chỉ Object **`T5` (Message Processor)** cho tới khi hết số lượng hoặc chân `CHG` nhả về mức cao.
  - Với mỗi bản tin đọc từ `T5`, driver kiểm tra byte `Report ID`: nếu nằm trong dải **`T100`** thì giải mã tọa độ `(x, y)` đa điểm chạm (hỗ trợ tối đa **16 điểm chạm đồng thời**); nếu thuộc **`T24`** thì giải mã cử chỉ 1 ngón (**One-Touch Gesture**: tap, double-tap, drag, flick, press, long-press, throw); nếu thuộc **`T27`** thì giải mã cử chỉ 2 ngón (**Two-Touch Gesture**: pinch, stretch, rotate kèm góc xoay & khoảng cách tâm), rồi gọi hàm callback đẩy lên `A7TouchPanelFramework`.

### M03-Q3 `[Nâng cao]`
Trên nhân Linux `CA53`, dịch vụ **`A53TouchPanelFramework`** được thiết kế như một Server phân phối sự kiện cho nhiều ứng dụng GUI Client. Hãy giải thích cơ chế đăng ký động qua **Message Queue theo `PID`**, thuật toán lọc sự kiện theo **vùng tọa độ `(x, y, w, h)` & độ ưu tiên (`priority`)**, và máy trạng thái quản lý truyền tin đáng tin cậy (`pending_events`, sequence, timeout/retry).
- **Key points:**
  - Lúc khởi động, `A53TouchPanelFramework` mở queue nhận lệnh chung `/msg_Client_to_TouchFramework` (và `/msg_Sys_to_TouchFrw` nhận lệnh tắt từ SM); mỗi ứng dụng GUI khi bật lên tự tạo queue riêng `/msg_TouchFramework_to_<PID>` và gửi bản tin `TOUCH_IPC_REGISTER` kèm `PID` của mình để Server mở kênh phản hồi riêng cho từng tiến trình.
  - Client gửi `TOUCH_IPC_SUBSCRIBE` đăng ký vùng chữ nhật quan tâm `(x, y, w, h)`, loại sự kiện (`T100` multi-touch, `T24` one-touch, `T27` two-touch) và **mức độ ưu tiên (`priority`, với `0` là cao nhất)**; khi nhận `TOUCH_IDC_EVENT` từ `CA7`, Server đối chiếu tọa độ điểm chạm và chỉ định tuyến sự kiện tới Client đăng ký vùng khớp có **mức ưu tiên cao nhất** (ví dụ popup cảnh báo đè lên màn hình chính sẽ chặn không cho sự kiện chạm lọt xuống nút bên dưới).
  - Để đảm bảo tin cậy trên cả kênh IDC (`CA7` ↔ `CA53`) lẫn IPC (`Framework` ↔ `Client`): mỗi bản tin đều gắn số thứ tự tăng dần `seq`, đưa vào hàng đợi `pending_events[100]` quản lý qua 4 trạng thái (`IDLE` → `WAIT_TRANSMIT` → `TRANSMIT` → `WAIT_RESPONSE`) với cơ chế **timeout `100ms` và tối đa `5 lần retry`**; nếu vẫn thất bại sẽ ghi nhận lỗi `E_SFM_A53_ERR_TOUCH_IPC_TIMEOUT` hoặc `E_SFM_A53_ERR_TOUCH_IDC_TIMEOUT` vào SFM.

### M03-Q4 `[Chuyên sâu]`
Phân tích 3 kịch bản lỗi thực chiến rất hay xảy ra với hệ thống cảm ứng trên ô tô và giải pháp xử lý của bạn trong kiến trúc trên:
1. Chân ngắt `CHG` của chip maXTouch bị kẹt ở mức thấp (`stuck LOW`) làm cảm ứng "đóng băng" hoàn toàn sau một giao dịch I2C bị lỗi giữa chừng.
2. Một tiến trình GUI Client trên Linux bị crash (`SIGSEGV`) đột ngột khi đang giữ quyền ưu tiên cảm ứng `priority = 0` mà chưa kịp gửi `TOUCH_IPC_UNREGISTER`.
3. Người lái đeo găng tay hoặc vô tình tì lòng bàn tay lên mép màn hình gây nhảy cảm ứng loạn xạ.
- **Key points:**
  - **Xử lý kẹt chân `CHG` (Active-Low Latch-up)**: đặc tính của chip maXTouch là giữ chặt `CHG = LOW` chừng nào vẫn còn bản tin chưa đọc hết trong `T5`; nếu driver chỉ bắt ngắt sườn xuống (**Falling-Edge Trigger**) và một lần đọc I2C bị lỗi `NACK`/Abort, `CHG` không bao giờ nảy lên để tạo sườn xuống mới → giải pháp: trong chu kỳ `10ms`, kết hợp kiểm tra mức logic thực tế của chân `CHG` / đọc lại `T44` để rút cạn (drain) toàn bộ hàng đợi `T5` sau khi phục hồi lỗi I2C.
  - **Thu hồi Client "ma" (Dead Client Cleanup)**: nếu Client giữ `priority = 0` bị crash mà không unregister, mọi thao tác chạm ở vùng đó sẽ bị gửi vào queue của PID đã chết, gây timeout `100ms × 5 retries` làm tê liệt UI bên dưới → giải pháp: khi hết retry hoặc kiểm tra `kill(pid, 0) == -1 && errno == ESRCH`, `A53TouchPanelFramework` phải tự động đóng queue `/msg_TouchFramework_to_<PID>`, xóa slot khỏi bảng `client_info` và trả quyền nhận cảm ứng về cho lớp UI bên dưới.
  - **Chống nhiễu môi trường xe**: tinh chỉnh cấu hình các Object phần cứng ngay từ pha `INITIAL` của `ATMXT449TD` gồm **`T78` (Glove Detection)** để tự động thích ứng ngưỡng điện dung khi đeo găng, **`T42` (Touch Suppression)** và **`T40` (Grip Suppression)** để loại bỏ diện tích chạm quá lớn của lòng bàn tay/vệt nước, cùng ngưỡng `TCHTHR` / `MOVHYST` trong `T100`.

---

## MODULE 04: Camera Subsystem (V4L2, DMABUF Zero-Copy & Freeze Detection)

### M04-Q1 `[Cơ bản]`
Trong dự án Digital Cluster, ứng dụng **`Camera Input App` (`CAMV4L2`)** trên nhân `CA53` sử dụng framework **V4L2** như thế nào để thu nhận hình ảnh từ các cổng `/dev/video0..3`? Hãy mô tả trình tự các lời gọi `ioctl` chuẩn của V4L2 và giải thích tại sao dự án lại chọn định dạng **`V4L2_PIX_FMT_YUYV`** kết hợp phương thức bộ nhớ **DMA Buffer (`DMABUF`)**?
- **Key points:**
  - Chuỗi khởi tạo và thu hình V4L2: `open("/dev/videoX")` → `VIDIOC_QUERYCAP` (kiểm tra năng lực capture/streaming) → `VIDIOC_S_FMT` (cấu hình độ phân giải ví dụ `640x480`, định dạng `V4L2_PIX_FMT_YUYV`, 2 bytes/pixel) & `VIDIOC_S_PARM` (`30 fps`) → `VIDIOC_REQBUFS` / `VIDIOC_EXPBUF` (cấp phát và xuất file descriptor cho các vùng đệm DMA) → `VIDIOC_QBUF` → `VIDIOC_STREAMON` → vòng lặp `DQBUF` / hiển thị / `QBUF`.
  - Chọn `YUYV` (ánh xạ trực tiếp sang `DRM_FORMAT_YUYV` của bộ hiển thị/GPU) giúp tương thích thẳng với đầu ra ISP/decoder của camera ô tô mà không tốn CPU chuyển đổi không gian màu YUV sang RGB bằng phần mềm.
  - Chọn **`DMABUF`** cho phép truyền trực tiếp vùng nhớ vật lý liên tục từ phần cứng thu hình sang phần cứng đồ họa/hiển thị giữa hai tiến trình riêng biệt mà **không phát sinh bất kỳ lệnh `memcpy` khung hình nào (Zero-Copy)**.

### M04-Q2 `[Trung bình]`
Trong kiến trúc tách biệt hai tiến trình trên Linux — **`Camera Input App`** (nắm thiết bị V4L2) và **`ClusterGUI` / `graphics-framework`** (sử dụng engine đồ họa CRI/Glen/OpenGLES để vẽ lên màn hình) — làm thế nào tiến trình đồ họa truy cập được vùng nhớ DMA do tiến trình Camera cấp phát? Tại sao hệ thống phải dùng **song song cả Unix Domain Socket (`/tmp/camera_stream_sock`) lẫn POSIX Message Queue (`/msg_Cluster_to_CameraApp`, `/msg_CameraApp_to_Cluster`)**, và giới hạn của graphics engine ảnh hưởng thế nào tới vòng đời `OPEN`/`START`/`STOP`/`CLOSE`?
- **Key points:**
  - Con trỏ địa chỉ ảo (`void*`) chỉ có ý nghĩa trong không gian địa chỉ riêng của một tiến trình, và số nguyên File Descriptor (`dma_fd`) cũng là chỉ mục cục bộ của bảng fd từng process; POSIX Message Queue chỉ truyền được mảng byte dữ liệu thô, **không thể nhân bản tham chiếu File Descriptor ở tầng Kernel** sang tiến trình khác.
  - Do đó, lúc khởi tạo, `Camera Input App` bắt buộc dùng **Unix Domain Socket (`/tmp/camera_stream_sock`)** với bản tin phụ trợ `sendmsg()` + **`SCM_RIGHTS`** (kèm `struct iovec` chứa chỉ số camera) để Kernel ánh xạ hợp lệ danh sách `dmabuf_fd[]` sang không gian tiến trình `ClusterGUI`; sau đó trong lúc streaming 30fps, hai bên chỉ trao đổi chỉ số `buffer_index` (`0..N-1`) và các lệnh điều khiển siêu nhẹ qua **Message Queue**.
  - Do giới hạn của engine đồ họa (`Glen` không hỗ trợ hủy và đăng ký lại bảng DMA buffer nhiều lần trong một phiên chạy), thao tác **`OPEN` + truyền `dmabuf_fd` chỉ thực hiện đúng 1 lần khi khởi tạo**, khi người dùng thoát khỏi màn hình Camera chỉ gọi lệnh **`STOP`** (dừng luồng streaming nhưng giữ nguyên tài nguyên DMA buffer), và lệnh **`CLOSE`** chỉ được gọi duy nhất khi hệ thống Shutdown.

### M04-Q3 `[Nâng cao]`
Hãy phân tích máy trạng thái quản lý vùng đệm (**Buffer State Machine**: `UNUSED` → `QUEUEING` → `CAPTURED` → `PROVIDED`) trong `Camera Input App`, vai trò của **`vsync_sem`** và **`sync_mutex`**, cũng như hậu quả nghiêm trọng nếu hàng đợi Message Queue bị đầy làm **rớt (drop) một bản tin `CAMERA_SEND_BUFFER_INDEX`** trong lúc đang streaming!
- **Key points:**
  - Luồng luân chuyển trạng thái kèm timestamp `CLOCK_MONOTONIC`: các buffer đẩy xuống V4L2 mang trạng thái `QUEUEING`; mỗi khi nhận tín hiệu đồng bộ dọc qua semaphore **`vsync_sem`** (từ `vsync-proc`), streaming thread thực hiện `DQBUF` chuyển buffer sang `CAPTURED`, gửi chỉ số `buffer_index` sang `ClusterGUI` và đánh dấu `PROVIDED`; chỉ khi `ClusterGUI` vẽ xong frame mới và gửi trả lại chỉ số buffer cũ đã dùng xong (`USED buffer_index`), `Camera Input App` mới `QBUF` đưa buffer đó quay về `QUEUEING` (tránh tuyệt đối hiện tượng **xé hình / screen tearing** do DMA ghi đè lên đúng buffer mà GPU đang đọc vẽ).
  - `pthread_mutex_t sync_mutex` bảo vệ truy cập đồng thời vào trạng thái buffer và cấu trúc dữ liệu chia sẻ giữa **luồng streaming V4L2** và **luồng xử lý IDC/IPC chu kỳ `10ms`**.
  - Nếu một bản tin IPC trao đổi `buffer_index` bị drop do tràn hàng đợi Message Queue, cả hai phía sẽ mất dấu quyền sở hữu của buffer đó (**Buffer Leak / Starvation** — buffer kẹt vĩnh viễn ở trạng thái `PROVIDED`), làm số lượng buffer khả dụng giảm dần dẫn đến giật hình hoặc đứng stream; vì vậy phải kiểm soát kích thước queue chặt chẽ (ví dụ tinh chỉnh queue size và đồng bộ bắt tay không được phép drop bản tin).

### M04-Q4 `[Chuyên sâu]`
Trên phương tiện giao thông, lỗi nguy hiểm nhất của hệ thống Camera quan sát là **hình ảnh trên màn hình bị đứng yên (Frozen Camera Frame)** khiến người lái tưởng phía sau xe vẫn trống trải trong khi xe đang lùi vào chướng ngại vật. Hệ thống của bạn trên Dolphin+ TCC8030 đã kết hợp những cơ chế nào ở cả tầng phần mềm (`CA53`) và phần cứng liên nhân (`CA53` ↔ `CR5`) để phát hiện sớm cả lỗi **tụt FPS** lẫn lỗi **đóng băng hình ảnh**?
- **Key points:**
  - **Giám sát tốc độ khung hình ở tầng thu nhận (`CA53`)**: trong `streaming_thread`, phần mềm đếm `count_frames` trên mỗi cửa sổ `1 giây` (`last_ts_fps`); nếu FPS thực tế tụt xuống dưới ngưỡng an toàn (ví dụ `< 1/2` FPS cài đặt `30 fps`), ứng dụng lập tức báo lỗi `CAMERA_ERROR_CODE_FPS_ERR` về SFM — tuy nhiên cách này **không bắt được trường hợp chip giải mã camera bị treo và liên tục bơm lặp lại cùng một bức ảnh tĩnh ở đúng tốc độ 30 fps**!
  - **Phát hiện đứng hình bằng phần cứng Video Region CRC liên nhân (`CA53` ↔ `CR5`)**: khi bắt đầu stream hoặc cập nhật vùng hiển thị (`SET_GEOMETRY`), `Camera Input App` trên `CA53` gửi bản tin **IDC (`E_FUNC_ID_CAM_FREEZE_DETECT`: `REQ_START_VCRC`)** sang nhân an toàn `CR5`, truyền tọa độ vùng kiểm tra `(region_id, x, y, w, h)` (đã trừ lề margin để không tính dính vùng nút bấm UI tĩnh đè lên) cùng ngưỡng `threshold` số khung hình trùng liên tiếp.
  - Khối giám sát hiển thị phần cứng ở miền `CR5` tự động tính mã **CRC của vùng điểm ảnh video đầu ra theo từng frame**; nếu giá trị CRC giống hệt nhau liên tục vượt quá ngưỡng `threshold` chu kỳ, `CR5` phát ngắt cảnh báo và gửi thông báo IDC ngược lên `CA53` (`CAMERA_ERROR_CODE_FREEZE`) đồng thời ghi nhận lỗi vào **SFM** để cảnh báo người lái ngay lập tức.

---

## MODULE 05: Cập nhật Phần mềm qua USB (SwUpdateUSB), A/B Dual-Bank & Bootloader Rollback

### M05-Q1 `[Cơ bản]`
Hãy trình bày kiến trúc cập nhật phần mềm **2-Bank (A/B Dual-Bank)** trên hệ thống Digital Cluster sử dụng kết hợp bộ nhớ **eMMC (phân vùng GPT)** và **SNOR Flash**. Tại sao hệ thống có thể ghi bản cập nhật mới từ USB (định dạng `FAT32`) ngay trong lúc màn hình đồng hồ vẫn đang vận hành bình thường, và làm sao ngăn ngừa xung đột khi xe vừa có dịch vụ cập nhật **OTA** vừa cắm **USB Update**?
- **Key points:**
  - Bộ nhớ **eMMC** được chia theo bảng phân vùng **GPT (GUID Partition Table)** thành 2 bank đối xứng (**Active Bank** và **Inactive Bank**), cập nhật theo đơn vị nguyên phân vùng (partition-unit programming chứ không chép lẻ từng file); vì quá trình xóa/ghi chỉ tác động lên **Inactive Bank**, hệ điều hành Linux và ứng dụng Cluster đang chạy trên Active Bank (mount read-only) hoàn toàn không bị ảnh hưởng.
  - Dịch vụ `SwUpdateUSB` trên `CA53` phát hiện sự kiện cắm/rút USB thông qua **`libudev`** (hoặc `NETLINK_KOBJECT_UEVENT` thuần Linux Kernel để tránh ràng buộc giấy phép mã nguồn mở như LGPL khi cần), kiểm tra định dạng `FAT32` và xác thực gói image GPT.
  - Cơ chế khóa chéo (**Mutual Exclusion**) giữa hai dịch vụ `SwUpdate` (OTA) và `SwUpdateUSB`: sử dụng cặp lock file `/opt/tmp/SwUpdateOTA_lock` và `/opt/tmp/SwUpdateUSB_lock` — trước khi bắt đầu phiên nạp, dịch vụ nào chạy trước sẽ kiểm tra cờ bên kia bằng `"0"` rồi khóa cờ của mình lên `"1"`, đảm bảo hai tiến trình không bao giờ ghi đè tranh chấp lên cùng Inactive Bank.

### M05-Q2 `[Trung bình]`
Hãy mô tả luồng tương tác IPC giữa dịch vụ **`SwUpdateUSB`** và **`ClusterGUI`** (tại sao thông điệp lại cần 3 loại `subtype`: `request`, `receive confirm` và `response`?), cách parse gói firmware GPT, và chuỗi chuyển tiếp của 8 trạng thái trên `CA53` từ `IDLE` đến `ACTIVATE`.
- **Key points:**
  - Giao thức bắt tay 3 pha qua Message Queue (`/msg_SwUpdateUSB_to_Cluster` & `/msg_Cluster_to_SwUpdateUSB`): khi phát hiện firmware hợp lệ trên USB, `SwUpdateUSB` gửi lệnh `NORMAL_CONFIRM` (`subtype = 0: request`) yêu cầu hiển thị hộp thoại hỏi người dùng; vì người lái có thể mất vài chục giây mới bấm chọn trên màn hình, `ClusterGUI` phải lập tức trả về `subtype = 2: receive confirm` để báo rằng "GUI vẫn sống và đã hiện popup" (giúp `SwUpdateUSB` không bị nhầm là lỗi mất kết nối IPC timeout), rồi khi người dùng chạm xác nhận mới gửi `subtype = 1: response` (`NO` / `NORMAL_UPDATE` / `RESUME_UPDATE`).
  - `SwUpdateUSB` sử dụng bộ phân tích GPT (port từ công cụ tạo ảnh `mktcimg` sang Linux `CA53`) để bóc tách từng phân vùng trong gói firmware và chạy qua chuỗi 8 trạng thái: **`IDLE` → `CONFIRMING` → `ERASE` → `WRITE` → `VERIFY` (đọc lại từ eMMC đối chiếu CRC32) → `WAIT_UNPLUG` → `FIN_PROGRAM` → `ACTIVATE`** (cập nhật thanh tiến trình `%` liên tục lên GUI qua `NOTIFY_STATE` và gửi mã lỗi `E_SFM_A53_ERR_021_*` tới SFM nếu bất kỳ bước nào thất bại).

### M05-Q3 `[Nâng cao]`
Trong yêu cầu khắt khe của ngành ô tô: *"Hệ thống không được phép rơi vào trạng thái không thể khởi động ngay cả khi mất điện đột ngột giữa lúc đang nạp phần mềm, và phải có khả năng tiếp tục cài đặt lại (Resume)"*. Bạn đã thiết kế file lưu vết trạng thái và quy trình phối hợp liên nhân với **`CR5 FBL` (Flash Bootloader)** ở giai đoạn **`ACTIVATE`** như thế nào để đáp ứng yêu cầu này?
- **Key points:**
  - **Cơ chế Resume khi mất điện / tuột USB ở pha ghi eMMC**: `SwUpdateUSB` duy trì file trạng thái bền vững `/opt/tmp/swupdateusb_status` ghi lại chi tiết `status.state`, `status.partition_no`, `status.partition_name`, `status.offset`, `status.crc32`, `status.bootflag`, `status.switched_bootflag` và mã băm **`fw.sha256`** của gói firmware; ở lần bật máy tiếp theo, khi cắm lại USB có gói firmware trùng khớp mã `SHA256`, dịch vụ nhận diện phiên nạp dở dang và gửi `SW_UPDATE_USB_IPC_CMD_RESUME_CONFIRM` cho phép ghi tiếp ngay từ phân vùng/offset bị gián đoạn thay vì xóa nạp lại từ đầu.
  - **Phối hợp liên nhân ở pha `ACTIVATE` (cập nhật SNOR & đảo Bank)**: trong khi Kernel/Rootfs của `CA53` nằm trên eMMC thì firmware khởi động/an toàn của hệ thống còn liên quan tới **SNOR Flash** do `CR5` quản lý; sau khi `VERIFY` xong eMMC (`FIN_PROGRAM`), `SwUpdateUSB` gửi yêu cầu reset hệ thống qua `SystemManagement` (`/msg_SwUpdateUSB_to_sys`) để đưa `CR5` vào chế độ **`CR5 FBL`**, sau đó truyền dữ liệu và CRC qua kênh **IDC riêng (`E_FUNC_ID_SWUPDATE_USB`: `E_SEND_ERASE` → `E_SEND_UPDATE` → `E_SEND_VERIFY` kèm `send_cnt`/`retry_req`)** để `CR5 FBL` cập nhật SNOR, xác thực CRC và chuyển đổi cờ Active Bank giữa eMMC và SNOR (nếu mất nguồn đúng giữa pha `ACTIVATE`, cờ trạng thái chưa hoàn tất sẽ giữ hệ thống vào lại `FBL` để thực hiện reactivate an toàn).

### M05-Q4 `[Chuyên sâu]`
Hãy phân tích chi tiết cơ chế **Version Rollback thông qua biến môi trường Bootloader (`bootflag` / `switched_bootflag` / `bootcount`)**: trong trường hợp gói cập nhật mới đã vượt qua bước `VERIFY` CRC32 hoàn hảo lúc cài đặt, nhưng sau khi chuyển sang bank mới và reboot thì bản mới lại bị **Kernel Panic** hoặc **ứng dụng Cluster chính bị crash liên tục**, hệ thống tự động nhận diện và lùi về phiên bản cũ (Rollback) như thế nào? Làm sao bảo vệ chính vùng biến môi trường Bootloader không bị hỏng khi sụt áp lúc đang ghi cờ boot?
- **Key points:**
  - **Phân biệt Verify tĩnh (lúc cài) và Verify động (lúc chạy thật)**: CRC32/SHA256 chỉ chứng minh dữ liệu ghi xuống eMMC/SNOR không bị lỗi bit, nhưng không đảm bảo bản phần mềm mới không có bug cấu hình Device Tree hay lỗi tương thích làm treo máy khi boot; do đó, khi vừa đảo từ `bootflag` sang `switched_bootflag`, bank mới chỉ được đặt ở trạng thái **Trial / Pending Validation** đi kèm bộ đếm thử nghiệm `bootcount` trong biến môi trường Bootloader.
  - Ở mỗi lần boot khi cờ cập nhật chưa được chốt (`commit`), Bootloader tăng `bootcount++` trước khi nhảy vào OS: nếu bản mới bị Kernel Panic hoặc ứng dụng Cluster/IPC crash khiến Watchdog kích hoạt reset liên tiếp vượt ngưỡng `bootlimit` trước khi tầng User-space kịp xác nhận hệ thống khỏe mạnh, Bootloader tự động kết luận bank mới lỗi, khôi phục cờ môi trường về `bootflag` ban đầu (**Automatic Rollback về Bank cũ**) và báo mã lỗi cập nhật lên SFM.
  - **Bảo vệ chống hỏng biến môi trường Bootloader (Power-fail-safe Env)**: sử dụng thiết kế **Redundant Environment Sectors** trên Flash (hai bản sao độc lập kèm `Generation Counter` và `CRC32`), luôn ghi sang sector dự phòng trước rồi mới đánh dấu hiệu lực — đảm bảo sụt áp ắc-quy ở bất kỳ micro-giây nào cũng luôn còn ít nhất một bản biến môi trường Bootloader nguyên vẹn để khởi động.

---

## MODULE 06: Hệ thống Chẩn đoán Tập trung DLT (dlt-daemon) & Multi-core Flightlog

### M06-Q1 `[Cơ bản]`
Trong kiến trúc đa nhân trên Dolphin+ TCC8030, tại sao bạn triển khai **`dlt-daemon`** chuẩn AUTOSAR tập trung trên nhân chính `Cortex-A53`, trong khi trên hai nhân phụ `Cortex-R5` và `Cortex-A7` lại xây dựng cơ chế **`flightlog`** định tuyến dữ liệu qua kênh **SFM**? Các định danh `ECU ID`, `Application ID (APID)` và `Context ID (CTID)` trong chuẩn DLT giúp ích gì khi phân tích log toàn hệ thống?
- **Key points:**
  - `dlt-daemon` là dịch vụ Linux hoàn chỉnh (hỗ trợ gom log đa tiến trình qua FIFO/Unix socket, nén, lọc động, đóng dấu thời gian, lưu file vòng và stream qua TCP/Serial ra công cụ DLT Viewer), quá nặng cho môi trường Bare-metal không có hệ điều hành POSIX và tài nguyên RAM hạn hẹp trên `CR5`/`CA7`.
  - Việc cài đặt `flightlog` siêu nhẹ trên `CR5`/`CA7` rồi chuyển tiếp qua kênh liên nhân SFM lên một `DLT Proxy/Client` trên `CA53` tạo ra **kiến trúc chẩn đoán tập trung duy nhất (Single Point of Diagnostic Aggregation)**.
  - Cấu trúc phân cấp 3 tầng của DLT (`ECU ID` → `APID` đại diện cho từng tiến trình/nhân như `CAM`, `TCH`, `CR5`, `CA7` → `CTID` đại diện cho từng module con như `I2C`, `FPD3`, `SM`) giúp kỹ sư lọc tức thì luồng sự kiện của đúng một module giữa hàng trăm nghìn dòng log và bật/tắt mức độ chi tiết (`FATAL`, `ERROR`, `WARN`, `INFO`, `VERBOSE`) cho riêng module đó lúc runtime mà không cần biên dịch lại code.

### M06-Q2 `[Trung bình]`
Hãy mô tả cách bạn thiết kế cấu trúc bộ đệm và hàm ghi **`flightlog`** trên hai nhân Bare-metal `CR5` và `CA7` để việc gọi ghi log bên trong tác vụ chu kỳ `10ms` hoặc bên trong hàm ngắt (ISR) **không làm ảnh hưởng tới tính thời gian thực (real-time determinism)**?
- **Key points:**
  - **Cấm tuyệt đối `sprintf`/`vsnprintf` và chờ I/O đồng bộ tại điểm ghi log** trên `CR5`/`CA7` (vì định dạng chuỗi tốn hàng trăm chu kỳ CPU không tất định và chiếm nhiều stack): thay vào đó dùng kỹ thuật **Binary / Tokenized Logging** — chỉ ghi một struct kích thước gọn cố định gồm `Timestamp + Module/Event_ID + Raw_Params (uint32_t)` vào bộ đệm vòng trên RAM.
  - Sử dụng **Lock-free Ring Buffer** (hoặc chỉ khóa ngắt cực ngắn vài lệnh assembly khi cấp phát chỉ số slot `write_idx`) đạt thời gian thực thi hằng số `O(1)`, hoàn toàn không chặn (non-blocking).
  - Việc đóng gói và đẩy dữ liệu từ Ring Buffer của `flightlog` qua kênh IDC/SFM sang `CA53` được thực hiện theo lô (**batching**) ở tác vụ nền độ ưu tiên thấp nhất khi CPU rảnh, và quá trình giải mã ID sang chuỗi văn bản dễ đọc được dồn sang phía `CA53` hoặc file cấu hình trên PC DLT Viewer.

### M06-Q3 `[Nâng cao]`
Khi một sự cố liên nhân xảy ra (ví dụ: `CR5` gửi lệnh qua IDC, `CA7` mất `LOCK` FPD-Link III, đồng thời `CA53` báo timeout cảm ứng), mỗi nhân lại có bộ đếm thời gian riêng và độ trễ truyền qua kênh SFM là khác nhau. Làm thế nào bạn **đồng bộ hóa trục thời gian (Timestamp Synchronization)** giữa `flightlog` của `CR5`/`CA7` và `dlt-daemon` trên `CA53` để khi mở trên DLT Viewer thứ tự nhân quả của các sự kiện không bị đảo lộn?
- **Key points:**
  - Nếu `CA53` chỉ lấy thời điểm lúc nó *nhận được* gói `flightlog` qua IDC để gắn timestamp DLT thì mọi log của `CR5`/`CA7` (vốn được gom batch gửi trễ sau vài chục ms) sẽ bị hiển thị **sau** sự kiện hệ quả trên `CA53`, làm sai lệch hoàn toàn quá trình điều tra root-cause.
  - Giải pháp tốt nhất trên cùng một SoC TCC8030: sử dụng chung một **Hardware Free-Running System Counter / Global Timer thanh ghi phần cứng** mà cả `CR5`, `CA7` và `CA53` đều đọc trực tiếp được ở ngay thời điểm phát sinh log (hoặc thực hiện giao thức hiệu chuẩn độ lệch gốc thời gian `offset` giữa `CLOCK_MONOTONIC` của Linux `CA53` và SysTick/Timer của `CR5`/`CA7` ngay lúc handshake khởi động và định kỳ bù trôi clock).
  - Khi DLT adapter trên `CA53` nhận bản ghi `flightlog`, nó giữ nguyên/quy đổi chính xác **Source Timestamp gốc lúc sự kiện xảy ra trên `CR5`/`CA7`** đưa vào trường header timestamp của bản tin DLT.

### M06-Q4 `[Chuyên sâu]`
Phân tích bài toán đánh đổi khi xảy ra **Log Storm (Bão lỗi)** — ví dụ một lỗi phần cứng làm phát sinh hàng nghìn bản tin lỗi mỗi giây từ cả 3 nhân: làm thế nào bạn thiết kế cơ chế kiểm soát luồng, nén và lưu trữ của hệ thống DLT để **(1) không đánh sập băng thông IPC/CPU**, **(2) không làm mòn hỏng chip nhớ eMMC**, nhưng **(3) tuyệt đối không làm rơi mất các bản tin lỗi quan trọng đầu tiên gây ra sự cố (First-Fault Traceability)**?
- **Key points:**
  - **Bảo vệ First-Fault vs Drop-Tail / Rate-Limiting**: trong một vụ sập hệ thống, vài chục dòng log *đầu tiên* lúc lỗi vừa chớm xuất hiện và vài chục dòng *cuối cùng* ngay trước khi treo là quý giá nhất, còn hàng vạn dòng lỗi giống hệt nhau lặp lại ở giữa là nhiễu → áp dụng **Per-Event Rate Limiting / Suppression Counter** (nếu cùng một mã lỗi xuất hiện quá `N` lần/giây thì tạm ngừng đẩy chuỗi log đầy đủ mà chỉ cộng dồn biến đếm `suppressed_count` và báo tóm tắt định kỳ).
  - **Tách vùng đệm ưu tiên theo mức độ nghiêm trọng**: dành riêng một Ring Buffer bất khả xâm phạm cho mức `FATAL` / `ERROR` tách rời khỏi vùng đệm `INFO` / `DEBUG` (khi đầy, log `INFO` tự ghi đè vòng lên nhau chứ không bao giờ đẩy mất log `FATAL` đầu tiên).
  - **Chiến lược nén & bảo vệ eMMC**: `dlt-daemon` gom log trên bộ nhớ RAM (`tmpfs` / offline ring buffer), nén khối (`zlib`/`lz4`) để giảm dung lượng 70–85%, giới hạn kích thước xoay vòng tổng cộng của thư mục log (log rotation quota) và chỉ thực hiện `fsync` ghi xuống phân vùng lưu trữ bền vững theo ngưỡng dung lượng lớn hoặc ngay khi nhận tín hiệu `SHUTDOWN` / `FATAL_FAULT` từ SFM.

---

## MODULE 07: Multi-core Failsafe / Watchdog & Bảo toàn Crash Log (SRAM CA7 / PMU CR5)

### M07-Q1 `[Cơ bản]`
Trong hệ thống **Multi-core Failsafe / Watchdog** mà bạn triển khai trên Dolphin+ TCC8030, khi xảy ra trạng thái treo không phản hồi (system hang / fatal exception), tại sao bạn phải lưu mã lỗi vào **SRAM (trên nhân `CA7`)** và **các thanh ghi `PMU` - Power Management Unit (trên nhân `CR5`)** thay vì gọi hàm ghi thẳng xuống eMMC hoặc EEPROM ngay lúc đó? Hãy phân biệt hành vi của SRAM và thanh ghi PMU giữa **Warm Reset** và **Cold Reset**.
- **Key points:**
  - Khi CPU đã rơi vào ngoại lệ nghiêm trọng (`Data Abort`, `Prefetch Abort`, `HardFault`, stack corruption) hoặc bị kẹt ngắt chờ Watchdog sắp kéo reset, hệ điều hành/scheduler và các bus ngoại vi chậm dựa trên ngắt như eMMC hay I2C EEPROM đã mất khả năng hoạt động an toàn hoặc không đủ thời gian hoàn tất (tốn hàng ms); ngược lại, ghi trực tiếp vào **SRAM nội** và **thanh ghi PMU** chỉ mất vài chu kỳ lệnh CPU, không cần ngắt, không cần stack lớn.
  - Qua một đợt **Warm Reset / Watchdog Reset** (chỉ reset lõi logic CPU và ngoại vi, nguồn điện nuôi RAM và miền nguồn Always-On PMU vẫn giữ nguyên): các thanh ghi scratch/backup trong khối **PMU** được thiết kế phần cứng đặc biệt để bảo toàn nguyên vẹn giá trị bit, và các ô nhớ **SRAM** vẫn giữ nguyên trạng thái điện tích trước lúc reset.
  - Ngược lại, khi **Cold Reset** (rút nguồn ắc-quy hoàn toàn), thanh ghi PMU quay về giá trị mặc định phần cứng (`0x00000000`), còn SRAM chứa dữ liệu nhiễu ngẫu nhiên không xác định lúc cấp điện lại.

### M07-Q2 `[Trung bình]`
Mặc định trong quy trình khởi động của chương trình C nhúng, cả Bootloader lẫn đoạn mã khởi tạo (`startup.s` / `crt0`) đều có xu hướng xóa hoặc ghi đè các vùng RAM trước khi nhảy vào `main()`. Bạn đã cấu hình **Linker Script**, **Startup Code** và thiết kế cấu trúc bản ghi dữ liệu crash trên **SRAM của `CA7`** và **thanh ghi PMU của `CR5`** như thế nào để nhân chính **`CA53` trích xuất được chính xác sau khi reboot** mà không bao giờ đọc nhầm rác bộ nhớ lúc Cold Boot?
- **Key points:**
  - **Quy hoạch bộ nhớ cố định & ngăn xóa lúc khởi động**: trong Linker Script của `CA7` (và Bootloader), tách riêng một địa chỉ vật lý cố định ở cuối SRAM đặt vào section đặc biệt mang thuộc tính **`NOLOAD` / `.noinit`** để trình khởi tạo `crt0` không chạy vòng lặp zero-init (`memset 0` như vùng `.bss`) đè lên; đồng thời trên Device Tree của Linux `CA53`, khai báo đúng địa chỉ vật lý đó vào vùng `reserved-memory` (ánh xạ `ioremap` / `/dev/mem` không cache) để ứng dụng chẩn đoán trên `CA53` đọc lên được.
  - **Thiết kế cấu trúc tự xác thực (Self-validating Crash Record)**: vì dung lượng thanh ghi PMU trên `CR5` rất hạn chế (chỉ vài thanh ghi 32-bit), cần mã hóa gọn theo bitfield (`Magic nibble + Core/Task ID + Fault Reason + Error Code + Parity/CRC8`); còn trên SRAM `CA7` rộng hơn, lưu đầy đủ struct gồm **`Magic Signature (ví dụ 0xC0DEC7A7)` + `Boot/Crash Counter` + `Fault Type` + `Snapshot thanh ghi CPU (PC, LR, SP, CPSR, DFSR, DFAR)` + `Last Task/State ID` + `CRC32`**.
  - **Quy trình trích xuất một lần (Extract-and-Clear) trên `CA53` sau reboot**: ngay khi khởi động xong, dịch vụ trên `CA53` kiểm tra thanh ghi **Reset Status** của SoC (xác nhận vừa xảy ra Watchdog/Warm Reset) *kết hợp* kiểm tra khớp `Magic Signature` và `CRC32`; nếu hợp lệ sẽ đóng gói đẩy toàn bộ crash dump vào **DLT / SFM non-volatile log**, rồi **xóa ngay `Magic Signature` về `0`** (và gửi thông báo clear thanh ghi PMU) để những lần khởi động bình thường về sau không bao giờ ghi nhận trùng lại lỗi cũ.

### M07-Q3 `[Nâng cao]`
Làm thế nào hệ thống **Multi-core Watchdog** của bạn phát hiện và phân biệt được các dạng "treo mềm" tinh vi — ví dụ: trên nhân Linux `CA53` hoặc trên nhân `CA7`, trình phục vụ ngắt timer vẫn đập đều đặn để "cho Watchdog ăn" (kick/feed watchdog), nhưng luồng chính xử lý giao diện/cảm ứng/camera lại đang bị **Deadlock hoặc lặp vô hạn**?
- **Key points:**
  - **Nguyên tắc vàng của thiết kế Watchdog: Tuyệt đối không bao giờ kick Hardware Watchdog trực tiếp bên trong Timer ISR** (vì ngay cả khi toàn bộ các task ở main loop đã chết cứng do deadlock, Timer ISR có độ ưu tiên cao vẫn tiếp tục ngắt đều đặn để kick watchdog, khiến Watchdog hoàn toàn bị vô hiệu hóa!).
  - Áp dụng kỹ thuật **Logical / Alive Supervision theo cơ chế tổng hợp cờ (Bitmask / Token-Passing Checkpoints)**: mỗi task hoặc luồng quan trọng (trên `CA53` gồm `ClusterGUI`, `CameraApp`, `TouchFramework`, `SFM`; trên `CA7` là chu kỳ `10ms` main loop; trên `CR5` là các task điều khiển) phải báo cáo tiến độ (`alive_counter++` tại cả điểm đầu và điểm cuối vòng lặp xử lý) về một **Watchdog Manager** duy nhất trên từng nhân.
  - Chỉ khi **tất cả** các luồng bắt buộc đều tăng `alive_counter` đúng trong cửa sổ thời gian cho phép (không thiếu và cũng không chạy lặp điên cuồng quá giới hạn), `CA53` và `CA7` mới gửi gói Heartbeat qua IDC về `CR5`, và chỉ khi `CR5` xác nhận chính các task nội bộ của nó cũng khỏe mạnh thì `CR5` mới xuất xung kick **Hardware/External Window Watchdog**.

### M07-Q4 `[Chuyên sâu]`
Khi cơ chế giám sát phát hiện một nhân bị treo không phản hồi, trước khi Watchdog phần cứng cắt reset toàn bộ chip làm mất toàn bộ hiện trường của nhân bị treo, làm thế nào hệ thống của bạn kịp ghi lại ngữ cảnh lỗi (`PC`, `LR`, mã lỗi task đang kẹt) vào **SRAM (`CA7`)** và **thanh ghi PMU (`CR5`)**? Đồng thời, bạn xử lý thế nào để thiết bị không rơi vào **vòng lặp Reboot vô tận (Boot-Loop)** nếu nguyên nhân gây treo là một hỏng hóc phần cứng cố định trên mạch?
- **Key points:**
  - **Bắt hiện trường trước tích tắc Reset bằng Pre-timeout Interrupt (NMI / FIQ)**: cấu hình Watchdog theo cơ chế **2 giai đoạn (Two-Stage / Pre-warning Watchdog)**: ở ngưỡng cảnh báo sớm (ví dụ `T1 = 450 ms`), Watchdog không kéo chân Reset ngay mà phát ngắt không thể che (**NMI / FIQ**) có mức ưu tiên cao nhất xuyên qua mọi đoạn code đang deadlock ở mức IRQ thường; trình xử lý `NMI/FIQ Handler` lập tức chộp giá trị `PC`/`LR` từ stack khung ngắt (chính xác là dòng lệnh đang bị treo!), kết hợp mã ID của task chưa checkin heartbeat, ghi thẳng vào `.noinit` SRAM (`CA7`) hoặc thanh ghi PMU (`CR5`), thực thi `DSB` rồi mới để giai đoạn 2 (`T2 = 500 ms`) thực hiện Warm Reset sạch sẽ!
  - **Chống Infinite Reboot Loop (Degraded / Limp-Home Safe Mode)**: sử dụng một bộ đếm `consecutive_fatal_reset_cnt` lưu ngay trong thanh ghi PMU / EEPROM (chỉ xóa về `0` nếu hệ thống vận hành ổn định liên tục qua ngưỡng thời gian an toàn, ví dụ `> 60 giây`); nếu đếm thấy quá `3–5 lần` crash liên tiếp vì cùng một module ngoại vi hỏng cứng (ví dụ IC Camera hoặc Touch chập bus), ở lần boot tiếp theo hệ thống chủ động **cô lập/vô hiệu hóa module lỗi đó** và chuyển sang chế độ **Degraded Mode (`E_SYS_STAT_ERROR_EMERGENCY_DRAW` / `ONLY_2D_DRAW`)** để vẫn duy trì được các thông số lái xe cốt lõi thay vì chớp tắt khởi động lại liên tục trên đường cao tốc.

---

## MODULE 08: System Failure Monitoring (SFM), Giao tiếp Liên nhân (IPC/IDC) & Ghi lỗi EEPROM

### M08-Q1 `[Cơ bản]`
Hãy mô tả kiến trúc tổng thể của module **System Failure Monitoring (`SFM`)** và kênh truyền thông liên nhân **`IPC/IDC`** trên Dolphin+ TCC8030. Một lỗi phát sinh ở ứng dụng trên Linux `CA53` (ví dụ lỗi Camera hoặc lỗi cập nhật USB) hoặc một lỗi driver trên nhân `CA7` (ví dụ lỗi cáp FPD-Link III) đi theo con đường nào để được ghi nhận vào **EEPROM** và kích hoạt xử lý an toàn?
- **Key points:**
  - **Tại miền Linux `CA53`**: các tiến trình (`CameraInputApp`, `A53TouchPanelFramework`, `SwUpdateUSB`, ...) đóng gói cấu trúc chuẩn `T_SFM_Record_log` (gồm `domain = E_A53`, `component`, `status`, `notify_type`, `error_type`, `timestamp`, `log_msg`, `count`) gửi qua POSIX Message Queue `/sys_fail_mon_error` tới dịch vụ `SysFailureMonitoring` của `CA53`.
  - **Truyền thông liên nhân (`IDC`)**: dịch vụ SFM trên `CA53` và các module giám sát trên `CA7` chuyển tiếp trạng thái lỗi qua vùng **Shared Memory + Hardware Mailbox Interrupt (`IDC`)** về trung tâm **`SysFailureMonitor App` trên nhân an toàn `CR5`**.
  - **Tại trung tâm `CR5`**: module SFM hợp nhất bảng trạng thái lỗi toàn hệ thống (`CA53` + `CA7` + `CR5`), quyết định lưu các mã lỗi chẩn đoán quan trọng xuống bộ nhớ không bay hơi **EEPROM** và phối hợp trực tiếp với `SystemManagement` trên `CR5` nếu mức độ lỗi yêu cầu chuyển trạng thái khẩn cấp hoặc thực hiện **System Reset**.

### M08-Q2 `[Trung bình]`
Khi hiện thực giao tiếp liên nhân **`IDC`** qua vùng nhớ chia sẻ (**Shared Memory**) giữa `CA53` (chạy Linux 64-bit có MMU & L1/L2 Cache), `CA7` (32-bit) và `CR5` (32-bit có MPU), bạn phải giải quyết những cạm bẫy kỹ thuật nào về **biểu diễn dữ liệu giữa 32-bit/64-bit**, **Memory Barrier** và **Cache Coherency**?
- **Key points:**
  - **Tương thích ABI 32-bit vs 64-bit**: tuyệt đối không bao giờ đặt con trỏ (`void*`), kiểu `long`, `size_t` hay `enum` không cố định kích thước vào trong struct truyền qua IDC (vì `long`/con trỏ trên `CA53` AArch64 dài 8 bytes trong khi trên `CR5`/`CA7` chỉ dài 4 bytes làm lệch hoàn toàn bố cục bộ nhớ); bắt buộc dùng kiểu độ rộng cố định (`UI_8`, `UI_16`, `UI_32`) và chèn mảng `reserved[]` căn chỉnh chẵn **4-byte alignment** tường minh.
  - **Cache Coherency liên miền**: `CA53`, `CA7` và `CR5` nằm ở các cụm CPU (clusters) khác nhau nên L1/L2 cache không tự động đồng bộ phần cứng với nhau — vùng Shared Memory dùng cho IDC phải được cấu hình thuộc tính **`Device` / `Normal Non-Cacheable`** ở cả bảng trang MMU của `CA53` lẫn vùng MPU của `CR5`/`CA7` (hoặc phải gọi tường minh lệnh `Cache Clean` trước khi gửi và `Cache Invalidate` trước khi đọc theo ranh giới 64-byte cache line).
  - **Thứ tự hiển thị bộ nhớ (Memory Ordering)**: CPU ARM cho phép thực thi không theo thứ tự (out-of-order memory store), nên bên gửi bắt buộc chèn lệnh rào cản **`DMB` / `DSB`** sau khi chép xong mảng `data[]` vào Shared Memory và *trước* khi cập nhật chỉ số `write_idx` / ghi thanh ghi kích ngắt Mailbox, ngăn lỗi nhân nhận đọc trúng payload chưa ghi xong.

### M08-Q3 `[Nâng cao]`
Trong quá trình vận hành trên xe, nhiễu điện từ thoáng qua có thể làm một phép đọc cảm biến hoặc một khung I2C/IDC bị lỗi trong đúng 1 chu kỳ `10ms` rồi bình thường trở lại ngay ở chu kỳ kế tiếp. Module **SFM** của bạn thiết kế thuật toán **Error Debouncing (Qualification / De-qualification)** và cơ chế phối hợp **System Reset Request** như thế nào để tránh báo lỗi giả hoặc reset màn hình oan uổng?
- **Key points:**
  - Áp dụng bộ lọc xác nhận lỗi **Up/Down Counter Debouncing** (tương tự cơ chế Dem trong AUTOSAR): mỗi mã lỗi có biến đếm nội bộ — khi phát hiện điều kiện lỗi (`D_ON`), bộ đếm tăng lên `+step_up`; khi chu kỳ đọc thành công (`D_OFF`), bộ đếm giảm đi `-step_down`; chỉ khi bộ đếm chạm ngưỡng `Fault Confirmation Threshold` (ví dụ lỗi liên tiếp `N` chu kỳ hoặc quá `100ms`/`5 retries`) thì SFM mới chính thức chốt trạng thái **`Confirmed Fault`** để ghi EEPROM và kích hoạt hành động an toàn.
  - Phân loại mức độ phản ứng lỗi (**Fault Reaction Matrix**) trong SFM:
    - *Mức nhẹ/cục bộ* (ví dụ lỗi tạm thời đọc 1 thanh ghi trạng thái): chỉ ghi log chẩn đoán vào DLT/EEPROM, tự phục hồi tại chỗ.
    - *Mức suy giảm chức năng* (ví dụ lỗi Camera Freeze): báo lên GUI tắt/cảnh báo khung hình lỗi, hệ thống đồng hồ chính vẫn chạy bình thường.
    - *Mức nghiêm trọng* (ví dụ đứt hẳn kênh IDC cốt lõi hoặc treo miền hiển thị): SFM gửi yêu cầu **Controlled System Reset** sang `SystemManagement` kèm kiểm soát điều kiện an toàn trước khi reset.

### M08-Q4 `[Chuyên sâu]`
Khi SFM trên `CR5` vừa phải **ghi mã lỗi nghiêm trọng xuống EEPROM** vừa phải **phát yêu cầu System Reset**, hãy phân tích kịch bản lỗi kinh điển nếu hai việc này không được đồng bộ hóa chặt chẽ hoặc nếu nguồn ắc-quy sụt áp đúng lúc đang ghi EEPROM. Bạn thiết kế cấu trúc bản ghi trên EEPROM và giao thức bắt tay Reset như thế nào để vừa **không mất log lỗi**, vừa **không làm hỏng dữ liệu cũ trên EEPROM**, vừa **không đốt cháy giới hạn số lần ghi của chip EEPROM**?
- **Key points:**
  - **Đồng bộ bắt tay trước khi Reset (Flush-Before-Reset Handshake)**: một chu kỳ ghi trang vật lý bên trong chip EEPROM mất `3–5 ms`; nếu SFM vừa phát lệnh ghi I2C/SPI sang EEPROM đã lập tức gọi Reset ngay ở dòng code kế tiếp thì xung Reset sẽ cắt ngang chu kỳ nạp điện tích ô nhớ Flash/EEPROM khiến bản ghi lỗi nguyên nhân reset bị mất trắng hoặc hỏng bit → State Machine của `SystemManagement` bắt buộc đợi cờ **`SFM_NVM_FLUSH_COMPLETE`** (kèm hard-timeout dự phòng `~20 ms` phòng trường hợp chính bus EEPROM bị chập) rồi mới kéo lệnh Reset.
  - **Cấu trúc lưu trữ chống hỏng dữ liệu (Atomic Ring Slots + CRC)**: chia vùng nhớ EEPROM thành mảng vòng các bản ghi kích thước cố định (`Slot[0..K-1]`), mỗi slot chứa `Sequence_ID` tăng dần + `Error_ID` + `Occurrence_Count` + `Timestamp/Operating_Cycle` + **`CRC16`**; luôn ghi sang slot kế tiếp thay vì ghi đè tại chỗ lên bản ghi hợp lệ cuối cùng — nếu sụt áp làm hỏng CRC của slot mới nhất, lúc boot lại hệ thống quét `Sequence_ID` và `CRC16` vẫn giữ nguyên vẹn 100% toàn bộ lịch sử lỗi trước đó.
  - **Bảo vệ độ bền ghi (`Write Endurance`)**: giữ bảng ánh xạ trạng thái lỗi trên RAM (Shadow RAM), nếu cùng một mã lỗi đã được ghi `Confirmed` trong chu kỳ lái xe hiện tại (`Ignition Cycle`) thì không ghi lặp xuống EEPROM mỗi `10ms` mà chỉ cập nhật biến đếm trên RAM và commit có kiểm soát khi chuyển trạng thái hoặc lúc `IGN OFF`.

---

## MODULE 09: Embedded Linux, Yocto Project, Kernel Drivers & System Profiling

### M09-Q1 `[Cơ bản]`
Từ kinh nghiệm thực hành xây dựng custom Linux image bằng **Yocto Project** trên Raspberry Pi 3B+ và chỉnh sửa mã nguồn Linux/Device Tree trên dự án Dolphin+ TCC8030 (ví dụ thay đổi cấu hình độ phân giải màn hình `800x480` trong Device Tree), hãy giải thích luồng hoạt động của **BitBake** qua các bước chính của một recipe và cách quản lý bản vá bằng `.bbappend` chuẩn mực.
- **Key points:**
  - Chuỗi tác vụ chuẩn của BitBake cho một recipe (`.bb`): `do_fetch` (tải mã nguồn theo `SRC_URI` & kiểm tra checksum) → `do_unpack` → `do_patch` (áp các file `.patch`) → `do_configure` (chạy CMake/Autotools/Kconfig) → `do_compile` (biên dịch chéo với sysroot riêng) → `do_install` (đặt binary vào thư mục staging `${D}`) → `do_package` (tách gói runtime, `-dev`, `-dbg`) → `do_rootfs` (ghép thành image hoàn chỉnh).
  - Khi cần sửa cấu hình framebuffer/màn hình trong **Device Tree (`.dts`)** hoặc thêm config Kernel trên dự án thực tế: không sửa trực tiếp trong thư mục `tmp/work/` (vì chạy `bitbake -c clean` sẽ mất sạch), mà tạo bản patch hoặc file `.dtsi`/`.cfg` đưa vào layer riêng của dự án thông qua `linux-<soc>_%.bbappend`, kiểm chứng nhanh bằng `devtool modify` trước khi đóng gói chính thức vào Git/SVN.

### M09-Q2 `[Trung bình]`
Khi phát triển **Linux Kernel Module & Device Driver** (trên Raspberry Pi 3B+ hoặc trên nền tảng SoC ARM), hãy giải thích sự khác biệt giữa **Character Device Driver** và **Platform / I2C Bus Driver**, ý nghĩa của nhóm API quản lý tài nguyên **`devm_*` (Managed Device Resources)**, và cách chia tách xử lý ngắt thành **Top-Half vs Bottom-Half (Workqueue / Tasklet / Threaded IRQ)**.
- **Key points:**
  - **Platform / I2C Driver** gắn với mô hình Linux Device Model để Kernel tự gọi `probe()` khi khớp `compatible` với phần cứng khai báo trong Device Tree, sau đó bên trong `probe()` driver thường đăng ký giao diện **Character Device (`/dev/...`)**, **Input Device** hoặc **V4L2 Device** để lộ API (`open`, `read`, `write`, `ioctl`, `mmap`, `poll`) lên cho User-space.
  - Sử dụng **`devm_kzalloc`**, **`devm_ioremap_resource`**, **`devm_gpiod_get`**, **`devm_request_threaded_irq`** giúp Kernel tự động giải phóng bộ nhớ, unmap thanh ghi và gỡ ngắt theo đúng thứ tự ngược lại khi `probe()` thất bại giữa chừng hoặc khi `rmmod` tháo module, triệt tiêu hoàn toàn lỗi rò rỉ tài nguyên trong Kernel space.
  - **Top-Half (Hard IRQ context)** chạy khi đang tắt ngắt cục bộ nên tuyệt đối không được gọi bất kỳ hàm nào có thể sleep (`msleep`, `mutex_lock`, `i2c_transfer`, `copy_to_user`); chỉ dùng Top-Half để đọc/xóa cờ ngắt thanh ghi cực nhanh rồi đẩy phần xử lý nặng hoặc giao tiếp bus sang **Bottom-Half (`Threaded IRQ` hoặc `Workqueue`)**.

### M09-Q3 `[Nâng cao]`
Trong cả hai dự án Digital Cluster và Smart Meter, bạn đều thực hiện **System Profiling** chuyên sâu: giám sát **CPU load**, phân tích **memory stacks**, và đo **task execution times** để tối ưu hóa camera pipeline, display flow và độ ổn định hệ thống. Hãy trình bày cụ thể bộ công cụ và phương pháp đo chính xác cho từng chỉ số này trên cả hai miền **Linux (`CA53`)** và **Bare-metal (`CR5`/`CA7`)**!
- **Key points:**
  - **Đo CPU Load**: trên Linux `CA53` đọc thống kê `/proc/stat`, `/proc/<pid>/task/<tid>/stat` (`mpstat -P ALL`, `pidstat -t`, `top -H`) để phân tích tải riêng từng nhân và từng thread (tách biệt `%usr`, `%sys`, `%irq`, `%iowait`); trên Bare-metal `CR5`/`CA7` đo tỷ lệ thời gian rảnh trong vòng lặp nền (`Idle Loop Counter` / thời gian ngủ `WFI` so với tổng chu kỳ `10ms`).
  - **Đo Task Execution Time**: trong code dùng đồng hồ đơn điệu độ phân giải nano-giây `clock_gettime(CLOCK_MONOTONIC)` trên Linux hoặc thanh ghi **Hardware Cycle Counter (`PMCCNTR` / Free-running Timer)** kết hợp đảo chân **Test GPIO** đo trên PicoScope trên `CR5`/`CA7` (luôn ghi nhận bộ 3 giá trị: `Avg`, `Min` và quan trọng nhất là **`Worst-Case Execution Time - WCET / Max`** để đảm bảo tổng thời gian các hàm trong `10ms task` không bao giờ vượt ngưỡng `10.0 ms`).
  - **Phân tích Memory & Stack**: trên Bare-metal dùng file `.map` kiểm soát tĩnh `.text`/`.data`/`.bss` kết hợp `-fstack-usage` và **Stack Watermarking** đo đỉnh stack thực tế sau bài test tải nặng; trên Linux theo dõi `/proc/<pid>/smaps` (RSS vs PSS), `/proc/meminfo` (đặc biệt vùng **CMA - Contiguous Memory Allocator** cấp cho V4L2 DMABUF và GPU) để phát hiện sớm rò rỉ bộ nhớ hoặc phân mảnh CMA.

### M09-Q4 `[Chuyên sâu]`
Trong quá trình tối ưu hóa hệ thống trên nhân Linux `CA53` (khi hệ thống đồng thời vừa giải mã/hiển thị đồ họa Cluster, vừa stream Camera V4L2, vừa xử lý MP4 và gom log DLT), nếu xảy ra hiện tượng **khung hình hiển thị bị khựng định kỳ hoặc trễ phản hồi IPC** dù tổng dung lượng RAM và CPU trung bình vẫn còn dư, bạn sẽ đi sâu phân tích những nút thắt kiến trúc nào của Linux Kernel và giải quyết ra sao?
- **Key points:**
  - **Tranh chấp băng thông bộ nhớ & I/O Writeback Stall**: khi tiến trình DLT hoặc cập nhật phần mềm flush dữ liệu lớn xuống eMMC, trang nhớ bẩn (`dirty pages`) vượt ngưỡng khiến Kernel kích hoạt luồng flush chiếm nghẽn băng thông bus DDR/AXI và làm tăng độ trễ I/O → khắc phục bằng cách giới hạn `vm.dirty_bytes` / `dirty_background_bytes`, dùng `O_DIRECT` hoặc điều tiết tốc độ ghi theo chunk nhỏ cho tác vụ nền, tách cgroup/ionice.
  - **Tranh chấp lập lịch CPU & Ngắt (Scheduling & IRQ Contention)**: luồng hiển thị/camera nếu để mặc định ở lớp lập lịch `SCHED_OTHER (CFS)` sẽ bị các luồng giải mã MP4 hoặc nén log DLT tranh chấp lát cắt thời gian CPU → khắc phục bằng cách dùng `ftrace` xác định điểm bị preempt, ghim nhân CPU (**CPU Pinning / `sched_setaffinity`**) tách riêng các luồng giải mã nền sang nhân phụ, đưa luồng VSync/Camera/IPC cốt lõi lên **`SCHED_FIFO`** với mức ưu tiên phân tầng rõ ràng và điều hướng ngắt phần cứng (`smp_affinity`).
  - **Khóa bộ nhớ thời gian thực**: gọi `mlockall(MCL_CURRENT | MCL_FUTURE)` và chạm trước (pre-fault) các vùng đệm của tiến trình thời gian thực lúc khởi tạo để Kernel không bao giờ thu hồi trang nhớ gây Minor/Major Page Fault giữa lúc xe đang chạy.

---

## MODULE 10: C/C++ Nhúng, Kiến trúc WindowManager (IVI), Multithreading/IPC, CMake & MISRA C/C++

### M10-Q1 `[Cơ bản]`
Dựa trên kinh nghiệm giải quyết triệt để các cảnh báo Static Code Analysis theo chuẩn **MISRA C / MISRA C++** trong dự án **Renault Automotive Multimedia System (IVI)** và Digital Cluster, hãy nêu 4 nhóm quy tắc MISRA mà lập trình viên C/C++ thường vi phạm nhất nhưng lại tiềm ẩn lỗi thực tế cực kỳ nguy hiểm trên thiết bị ô tô?
- **Key points:**
  - **Nhóm chuyển đổi kiểu ngầm định & thao tác Bitwise trên kiểu có dấu (Essential Type Model)**: dịch bit (`<<`, `>>`) trên số nguyên `signed` hoặc trộn lẫn `int` và `uint32_t` trong phép so sánh dễ dẫn tới lỗi mở rộng dấu (sign-extension) hoặc Undefined Behavior khi tràn bit dấu.
  - **Nhóm con trỏ & quản lý vùng nhớ**: ép kiểu con trỏ vi phạm alignment/strict aliasing, trả về địa chỉ của biến cục bộ trên stack, số học con trỏ vượt ngoài phạm vi mảng, và sử dụng cấp phát động (`malloc`/`new`) gây phân mảnh heap sau giai đoạn init.
  - **Nhóm cấu trúc điều khiển & hiệu ứng phụ (Side Effects)**: thiếu nhánh `default` trong `switch`, rơi nhánh `case` không tường minh (implicit fallthrough), gọi hàm có tác dụng phụ bên trong toán tử logic ngắn mạch `&&` / `||` hoặc `sizeof()`, và bỏ qua không kiểm tra mã lỗi trả về của hàm.

### M10-Q2 `[Trung bình]`
Trong dự án **Renault IVI** tại LG EDV, bạn đã thiết kế kiến trúc và logic cho hệ thống **`WindowManager`** bằng biểu đồ Sequence và Activity trên **Enterprise Architect (EA)**, sử dụng **CMake** để tự động hóa build. Hãy giải thích cách `WindowManager` quản lý vòng đời cửa sổ (Surface Lifecycle), phân lớp hiển thị (**Z-order / Layer Policy**) và điều hướng tiêu điểm đầu vào (**Input Focus**) khi nhiều ứng dụng (Navigation, Media, Popup Cảnh báo, Camera lùi) cùng tranh quyền hiển thị trên màn hình?
- **Key points:**
  - **Kiến trúc phân lớp theo chính sách ưu tiên (Layer / Role-based Compositing Policy)**: `WindowManager` không cho phép ứng dụng tự ý đặt Z-order tuyệt đối mà chia màn hình thành các lớp logic có thứ tự ưu tiên cứng từ thấp lên cao (ví dụ: `Background/Home` < `App/Media/Navigation` < `System Bar/Notification` < `Safety Popup` < `Rear-View Camera / Emergency Overlay`) để đảm bảo cảnh báo an toàn không bao giờ bị một cửa sổ giải trí che khuất.
  - **Quản lý Surface Lifecycle bất đồng bộ qua IPC**: ứng dụng Client yêu cầu tạo Surface → chuẩn bị xong frame đầu tiên (`Commit/Ready`) → `WindowManager` mới chuyển trạng thái Surface sang `VISIBLE`, tính toán lại vùng che khuất (occlusion), cập nhật bảng định tuyến **Touch/Key Focus** khớp đúng với lớp đang hiển thị trên cùng rồi kích hoạt bộ trộn hiển thị (tránh hiện tượng chớp khung hình rỗng trắng lúc mở app).
  - **Tổ chức CMake**: phân chia thành các target thư viện độc lập (`wm_core_policy`, `wm_ipc_adapter`, `wm_hal`), quản lý phụ thuộc tường minh bằng `target_link_libraries` để có thể build và kiểm thử tự động toàn bộ logic phân xử cửa sổ ngay trên máy build server trước khi nạp xuống board phần cứng.

### M10-Q3 `[Nâng cao]`
Hệ thống `WindowManager` và các dịch vụ nền trên IVI hoạt động đa luồng (**Multithreading**) và giao tiếp liên tiến trình (**IPC**) cường độ cao. Hãy phân tích một kịch bản cụ thể có thể gây **Deadlock liên tiến trình / đa luồng** giữa `WindowManager` và ứng dụng Client UI, cùng các mẫu thiết kế (Design Patterns) bạn đã áp dụng để hệ thống luôn phản hồi mượt mà ngay cả khi một ứng dụng Media bên thứ ba bị treo cứng!
- **Key points:**
  - **Kịch bản Deadlock kinh điển (Callback-under-Lock / Synchronous Two-way IPC)**: Luồng chính của `WindowManager` đang khóa `surface_table_mutex` và thực hiện một lời gọi **IPC đồng bộ (blocking)** sang ứng dụng Media để yêu cầu vẽ lại kích thước cửa sổ (`onResize`), đúng vào khoảnh khắc ứng dụng Media đó cũng đang gọi ngược một lệnh IPC đồng bộ sang `WindowManager` (như `getDisplayInfo`) và ngồi chờ phản hồi → cả hai tiến trình khóa chết lẫn nhau vĩnh viễn!
  - **Giải pháp kiến trúc triệt để**:
    1. **Bất đồng bộ hóa hoàn toàn đường gửi từ Server xuống Client (Asynchronous Event Notification)**: `WindowManager` không bao giờ gọi blocking chờ Client bên trong critical section; mọi thông báo trạng thái gửi xuống Client đều là non-blocking kèm timeout giám sát (nếu một app Media treo không phản hồi `ping/pong` sau ngưỡng ANR — Application Not Responding — `WindowManager` tự ẩn/đóng băng surface lỗi và thu hồi tài nguyên mà không bị kéo chết theo).
    2. **Copy-on-Read / Lock-free Snapshot hoặc Event-Loop Actor Model**: đưa các thao tác biến đổi cây cửa sổ (`Scene Graph / Z-order tree`) về một luồng điều phối sự kiện đơn nhất (Single Event-Dispatcher Thread) kết hợp hàng đợi sự kiện thread-safe, giúp loại bỏ phần lớn tranh chấp khóa phức tạp và tránh **Priority Inversion** (kết hợp `PTHREAD_PRIO_INHERIT` cho các mutex chia sẻ còn lại).

### M10-Q4 `[Chuyên sâu]`
Trong thực tế làm dự án Automotive với C/C++ và **MISRA C/C++**, đôi khi việc sửa một cảnh báo của công cụ Static Analysis một cách máy móc (chỉ để làm biến mất warning) lại vô tình làm hỏng logic hoặc giảm hiệu năng nghiêm trọng. Hãy nêu cách bạn xử lý đúng bản chất các cảnh báo khó (như thao tác thanh ghi/IPC buffer, vòng lặp sự kiện vô tận, hoặc đa hình/quản lý tài nguyên trong C++), và cách bạn săn tìm các lỗi **Race Condition đa luồng** chỉ xuất hiện dưới tải nặng!
- **Key points:**
  - **Không sửa code "đối phó tool"**: ví dụ khi gặp cảnh báo ép kiểu buffer byte nhận từ IPC (`uint8_t buf[]`) sang con trỏ `struct Msg*` (vi phạm cả MISRA Rule 11.3, Strict Aliasing lẫn Alignment Fault trên ARM), tuyệt đối không lách luật bằng cách ép qua hai tầng `void*`, mà sửa đúng bản chất bằng `memcpy` sang biến struct đã căn chỉnh chuẩn trên stack (compiler hiện đại tối ưu hóa `memcpy` kích thước nhỏ thành vài lệnh thanh ghi cực nhanh mà an toàn 100%); với những vị trí bắt buộc như bảng thanh ghi phần cứng MMIO thì đóng gói vào module HAL duy nhất và lập **MISRA Deviation Record** có kiểm chứng đầy đủ.
  - **Săn lỗi Race Condition đa luồng hiếm gặp**: lỗi race condition thường biến mất khi thêm câu lệnh `printf` để debug (**Heisenbug** do `printf` làm thay đổi hoàn toàn timing và chứa sẵn lock nội bộ!).
  - Phương pháp bắt lỗi chuẩn: chạy bộ test kịch bản ép tải đồng thời cùng **ThreadSanitizer (`-fsanitize=thread`)** để phát hiện truy cập bộ nhớ không đồng bộ ngay cả khi chưa kịp gây crash, kết hợp ghi vết vào **Lock-free In-memory Ring Trace** (chi phí vài chục nano-giây, không làm xáo trộn timing) và phân tích trạng thái các luồng trên coredump bằng GDB (`info threads`, `thread apply all bt full`, kiểm tra chủ sở hữu `pthread_mutex_t.__data.__owner`).

---

## MODULE 11: Mạng Giao tiếp Ô tô — CAN_HS, CAN FD, LIN (Vector CANoe & PicoScope)

### M11-Q1 `[Cơ bản]`
Trong dự án kiểm thử hệ thống mạng giao tiếp ô tô cho khách hàng **DongAh**, bạn đã mô phỏng và xác thực cả 3 chuẩn **CAN High-Speed (`CAN_HS`)**, **CAN FD** và **LIN**. Hãy giải thích cơ chế **Phân xử đường truyền không phá hủy (Bitwise Non-Destructive Arbitration)** trên bus CAN, ý nghĩa của 3 bit điều khiển mới trong khung **CAN FD (`FDF/EDL`, `BRS`, `ESI`)**, và lý do trên bus **LIN** không cần cơ chế phân xử va chạm.
- **Key points:**
  - Trên bus CAN (`Dominant = 0`, `Recessive = 1` kiểu Wired-AND): khi hai node phát cùng lúc, chúng vừa phát vừa đọc lại mức logic trên dây — node nào phát bit `1` nhưng đọc về thấy `0` (do node kia có ID nhỏ hơn, ưu tiên cao hơn đang kéo xuống `0`) sẽ lập tức ngừng phát chuyển sang chế độ nhận mà không làm hỏng một bit nào của khung tin thắng cuộc.
  - Ba bit cốt lõi trong **CAN FD**: **`FDF` (EDL = Recessive `1`)** đánh dấu chuyển từ định dạng Classical CAN sang CAN FD (cho phép DLC mã hóa tới **64 bytes**); **`BRS` (Bit Rate Switch = `1`)** kích hoạt chuyển tốc độ bit từ pha phân xử chậm (<= 1 Mbps) sang pha dữ liệu tốc độ cao (2–8 Mbps) từ giữa bit BRS tới dấu phân cách CRC; **`ESI` (Error State Indicator)** cho biết node đang phát ở trạng thái `Error Active` (`0`) hay `Error Passive` (`1`).
  - Trên **LIN**: chỉ có duy nhất **1 Master Node** nắm quyền phát phần **Header** (Sync Break + Sync Byte `0x55` + Protected ID) theo lịch trình **Schedule Table** định sẵn, và tại mỗi khe thời gian chỉ có đúng 1 tác nhân được chỉ định trả lời phần **Response** (1–8 bytes + Checksum Classic/Enhanced), nên về nguyên lý không bao giờ xảy ra tranh chấp phát đồng thời.

### M11-Q2 `[Trung bình]`
Hãy trình bày cách bạn xây dựng môi trường mô phỏng (**Restbus Simulation**) và kịch bản kiểm thử tự động trên **Vector CANoe** cho một ECU như Digital Cluster. Làm thế nào bạn dùng CANoe (và ngôn ngữ **CAPL**) để kiểm chứng hành vi xử lý lỗi của ECU trước các kịch bản bất thường trên mạng xe?
- **Key points:**
  - Nạp cơ sở dữ liệu mạng (**`DBC`** cho CAN/CAN FD, **`LDF`** cho LIN) vào CANoe để định nghĩa toàn bộ Nodes, Messages, Signals, Scaling/Offset và Schedule Tables; dùng **Simulation Setup + CAPL** để mô phỏng các ECU còn lại trên xe (Engine, ABS, BCM, Gateway) phát đúng chu kỳ kèm thuật toán tính **Alive/Rolling Counter** và **Checksum/CRC (E2E)**.
  - Thiết kế kịch bản kiểm thử hộp đen & tiêm lỗi (**Fault Injection bằng CAPL**):
    - *Lỗi Timeout / Missing Message*: dừng phát một ID bản tin cụ thể (như bản tin tốc độ xe) để đo chính xác sau bao nhiêu ms thì ECU chuyển sang giá trị mặc định an toàn (`---`) và ghi mã lỗi DTC/SFM.
    - *Lỗi E2E / Data Integrity*: cố tình giữ đứng yên Rolling Counter, làm sai byte Checksum, gửi sai độ dài `DLC`, gửi tín hiệu ngoài dải vật lý (`Out-of-Range` / `Invalid`), hoặc mô phỏng nhiễu gây trạng thái **`Bus-Off`** để xác thực thuật toán tự khôi phục (`Fast / Slow Bus-Off Recovery`) của ECU.

### M11-Q3 `[Nâng cao]`
Trong quá trình dùng **PicoScope** đo kiểm tầng vật lý (`Physical Layer`) của mạng **CAN / CAN FD** và **LIN**, hãy mô tả dạng sóng điện áp chuẩn trên đường dây và cách bạn nhìn vào hình dạng xung trên PicoScope để chẩn đoán chính xác 4 bệnh phần cứng/cấu hình sau: **(1) thiếu một điện trở đầu cuối `120 Ω`**, **(2) chập thêm một điện trở đầu cuối thừa**, **(3) lỗi cấu hình điểm lấy mẫu `Sample Point` / thiếu `TDC` trên CAN FD**, và **(4) lỗi độ dốc sườn xung (Slew Rate) trên đường LIN**?
- **Key points:**
  - Chuẩn mức áp **CAN High-Speed / CAN FD**: trạng thái `Recessive (1)` cả `CAN_H` và `CAN_L` cùng nằm quanh `2.5 V` (`V_diff ≈ 0 V`); trạng thái `Dominant (0)` có `CAN_H ≈ 3.5 V`, `CAN_L ≈ 1.5 V` (`V_diff = CAN_H - CAN_L ≈ 2.0 V`) trên bus chuẩn có 2 điện trở `120 Ω` ở hai đầu (tổng trở tương đương **`60 Ω`**).
  - Bắt bệnh trực tiếp từ dạng sóng PicoScope:
    1. **Thiếu 1 trở `120 Ω`** (tổng trở còn `120 Ω`): biên độ áp vi sai `V_diff` vọt cao bất thường (`> 2.5–3.0 V`) đi kèm **dao động vọt lố / phản xạ sóng dữ dội (ringing/overshoot)** ở mọi sườn chuyển mức, đặc biệt phá nát các bit ngắn ở pha Data của CAN FD.
    2. **Thừa trở đầu cuối** (3–4 con `120 Ω` mắc song song làm tổng trở tụt xuống `30–40 Ω`): dòng tải quá nặng kéo sụt biên độ vi sai `V_diff` xuống thấp (`< 1.2–1.4 V`), làm giảm biên dự trữ nhiễu khiến các node ở xa đọc sai bit Dominant.
    3. **Lỗi `Sample Point` / `TDC` trên CAN FD**: khi phóng đại ranh giới bit `BRS`, nếu sườn xung ở tốc độ 2–5 Mbps còn rung hoặc trễ vòng lặp qua bộ thu phát (Transceiver Loop Delay `~120–180 ns`) chiếm mất hơn nửa chu kỳ bit `200 ns` (5 Mbps) mà controller chưa bật **Transceiver Delay Compensation (`TDC` / Secondary Sample Point `SSP`)**, chính node đang phát sẽ tự đọc sai bit của mình và phang ngay **Error Frame** tại pha Data!
    4. **Đường LIN (`0 V` – `12 V V_BAT`)**: sườn xung LIN được giới hạn độ dốc có chủ đích (`~1–2 V/µs`) để giảm phát xạ EMI trên dây đơn không bọc giáp; nếu tụ tải trên đường LIN quá lớn (lắp thừa tụ lọc ESD sai trị số) làm sườn lên `RC` quá tù, độ rộng bit `0`/`1` bị méo lệch duty-cycle gây lỗi `Framing Error / Sync Error`.

### M11-Q4 `[Chuyên sâu]`
Hãy trình bày phương pháp bạn kết hợp **Vector CANoe** và **PicoScope** để kiểm chứng **Hardware-Software Synchronization** (đồng bộ hóa phần cứng - phần mềm) trên một yêu cầu thời gian thực khắt khe của hệ thống Cluster — ví dụ: *"Từ thời điểm khung tin CAN cảnh báo nguy hiểm hoàn tất bit kết thúc trên đường bus đồng cho tới khi ECU xử lý xong và kích hoạt đầu ra cảnh báo phải đạt dưới `X ms` trong mọi điều kiện tải"*. Làm sao đảm bảo phép đo của bạn phản ánh đúng thực tế 100% mà không có sai số ẩn?
- **Key points:**
  - **Loại trừ sai số công cụ đo**: không bao giờ lấy hiệu số giữa timestamp trên cửa sổ Trace của CANoe (PC) với timestamp trong log UART/DLT của ECU vì hai đồng hồ không chung gốc và đều chịu jitter truyền thông; thay vào đó, dùng **PicoScope nhiều kênh làm thước đo thời gian vật lý duy nhất**: Kênh A/B đo trực tiếp `CAN_H`/`CAN_L` (dùng bộ giải mã phần cứng của PicoScope đặt trigger tại đúng bit `ACK`/`EOF` của ID bản tin cảnh báo), các kênh còn lại đo chân **GPIO Instrumentation** (hoặc cảm biến quang/tín hiệu điều khiển phần cứng đầu ra) từ board ECU.
  - **Thiết kế kịch bản tìm Worst-Case thực sự (Phase-Sweeping & Bus Contention)**: độ trễ thực tế phụ thuộc mạnh vào *thời điểm tương đối* mà gói CAN đến so với chu kỳ task `10ms` bên trong ECU (đến ngay trước hay ngay sau nhịp chạy task sẽ chênh lệch tới gần `10 ms`!) — do đó trên CAPL của CANoe phải viết kịch bản **quét lệch pha (Phase Drift / Jitter Sweep)** gửi bản tin cảnh báo trượt dần qua mọi thời điểm của chu kỳ `10ms`, đồng thời bơm tải nền bus CAN lên `70–80%` với các gói ID ưu tiên cao hơn chen ngang.
  - Thu thập phân phối thống kê trên hàng nghìn lần kích hoạt liên tục bằng chế độ Persistence / Deep Memory của PicoScope để chứng minh cả giá trị **Maximum (Worst-Case Latency)** lẫn độ lệch **Jitter** đều nằm gọn dưới ngân sách thiết kế.

---

## MODULE 12: Lập trình Thanh ghi Bare-metal STM32F411 & Custom Flash Bootloader

### M12-Q1 `[Cơ bản]`
Khi lập trình vi điều khiển **STM32F411 (ARM Cortex-M4)** hoàn toàn ở mức **thanh ghi (Register-level, không dùng thư viện HAL/SPL)** cho các ngoại vi `GPIO`, `Timers`, `UART`, `ADC` và `Interrupts`, trình tự khởi tạo phần cứng chuẩn xác gồm những bước nào? Hãy giải thích sự khác biệt giữa **Preemption Priority** và **Sub-priority** trong bộ điều khiển ngắt **NVIC** của Cortex-M4!
- **Key points:**
  - Trình tự khởi tạo thanh ghi bắt buộc trên STM32: **(1) Cấp xung nhịp (`RCC->AHB1ENR` / `APB1ENR` / `APB2ENR`)** cho port GPIO và khối ngoại vi *trước* khi ghi vào thanh ghi của ngoại vi đó (kèm một lệnh đọc dummy để đảm bảo clock đã ổn định qua pipeline bus, nếu không lệnh ghi thanh ghi đầu tiên sẽ bị bỏ qua âm thầm!); **(2) Cấu hình chân GPIO** (`MODER` chọn Alternate Function/Analog, `OTYPER`, `OSPEEDR`, `PUPDR`, và `AFR[0/1]` chọn đúng mã AF cho UART/Timer); **(3) Cấu hình thanh ghi điều khiển của ngoại vi** trong trạng thái đang tắt cờ `EN`, xóa cờ lỗi/trạng thái cũ, bật bit cho phép ngắt/DMA rồi mới bật bit `EN` cuối cùng.
  - Trong **NVIC** (`SCB->AIRCR` cấu hình `PRIGROUP`, giá trị số càng nhỏ mức ưu tiên càng cao):
    - **Preemption Priority (Group Priority)** quyết định quyền **ngắt lồng nhau (Interrupt Nesting)**: một ngắt có Preemption Priority cao hơn được phép cắt ngang ngay lập tức một ISR có Preemption Priority thấp hơn đang chạy dở.
    - **Sub-priority** **không** được phép cắt ngang ISR đang chạy; nó chỉ dùng làm tiêu chí phân xử xem ngắt nào được phục vụ trước khi có **hai ngắt cùng Preemption Priority xuất hiện chờ đồng thời**.

### M12-Q2 `[Trung bình]`
Hãy mô tả cách bạn cấu hình mức thanh ghi kết hợp **Timer + ADC + DMA** và **UART + DMA** trên **STM32F411** để thu nhận dữ liệu liên tục với tải CPU tối thiểu. Tại sao khi kích hoạt ADC định kỳ trong hệ thống đo lường thời gian thực, người ta ưu tiên dùng **Hardware Timer Trigger (`TRGO`) + DMA** thay vì đặt hàm đọc ADC bên trong một ngắt Timer phần mềm?
- **Key points:**
  - **Vì sao dùng Timer `TRGO` phần cứng kích thẳng sang ADC**: nếu dùng ngắt Timer phần mềm để gọi lệnh `SWSTART` của ADC, thời điểm lấy mẫu thực tế sẽ bị dao động (**Sampling Jitter**) mỗi khi CPU đang bận xử lý một ngắt khác hoặc đang trong đoạn tắt ngắt (`__disable_irq`), làm méo phổ tín hiệu đo; khi cấu hình Timer xuất sự kiện phần cứng `MMS = Update -> TRGO` nối thẳng vào chân kích ngoại vi `EXTSEL` của ADC và bật `ADC_CR2_DMA | ADC_CR2_DDS`, xung lấy mẫu chính xác tuyệt đối tới từng chu kỳ thạch anh mà không cần một lệnh CPU nào can thiệp!
  - **Kết hợp DMA2/DMA1 Circular Buffer + Ping-Pong Processing**: cấu hình thanh ghi kênh/stream DMA (`PAR` trỏ tới `ADC1->DR` hoặc `USARTx->DR`, `MAR` trỏ tới mảng RAM, `NDTR` đặt kích thước bộ đệm chẵn, bật `CIRC = 1`, `MINC = 1`, cùng ngắt `HTIE` và `TCIE`); đối với UART nhận gói tin độ dài thay đổi, bật thêm cờ ngắt **`USART_CR1_IDLEIE`** (xóa cờ bằng trình tự đọc `SR` rồi đọc `DR`) để đọc số byte còn lại qua `Total_Size - DMA_SxNDTR` ngay khi khung truyền vừa dứt.

### M12-Q3 `[Nâng cao]`
Bạn đã tự phát triển một **Custom Flash Bootloader** trên **STM32F411**. Hãy trình bày cách phân chia bố cục các **Sector Flash** của STM32F411 (lưu ý đặc thù kích thước sector không đồng đều của dòng STM32F4!), cách chỉnh sửa **Linker Script (`.ld`)** của Application, và đoạn mã chuẩn bị ở mức thanh ghi trước khi Bootloader nhảy (`jump`) vào Application!
- **Key points:**
  - **Đặc thù kiến trúc Flash của STM32F411 (512 KB)**: không chia trang nhỏ đều nhau mà gồm các Sector kích thước tăng vọt: `Sector 0..3` chỉ **16 KB/sector** (`0x08000000`–`0x0800FFFF`), `Sector 4` là **64 KB** (`0x08010000`), và `Sector 5..7` lên tới **128 KB/sector** (`0x08020000`–`0x0807FFFF`) → thiết kế hợp lý nhất là đặt **Bootloader gọn trong Sector 0 (16 KB, `0x08000000`)**, dành `Sector 1` (16 KB, `0x08004000`) cho **Metadata/Config/CRC header**, và đặt **Application bắt đầu từ `Sector 2` (`0x08008000`) hoặc `Sector 4` (`0x08010000`)**; trong Linker Script của Application phải sửa gốc `FLASH (rx) : ORIGIN = 0x08008000` để mọi địa chỉ hàm và bảng hằng số được link đúng vị trí mới.
  - **Chuỗi thao tác nhảy an toàn từ Bootloader sang Application**:
    1. Kiểm tra `Magic` & **`CRC32`** của vùng Flash Application và xác minh word đầu tiên tại `APP_ADDR` (`Initial_MSP`) nằm trong dải SRAM (`0x20000000`..`0x20020000`).
    2. Tắt ngắt (`__disable_irq()`), dừng DMA, tắt `SysTick` (`SysTick->CTRL = 0; SysTick->LOAD = 0; SysTick->VAL = 0`), đưa các ngoại vi UART/Timer/Clock về trạng thái sạch, xóa toàn bộ các thanh ghi `NVIC->ICER[i]` và `NVIC->ICPR[i]`.
    3. Dời bảng Vector ngắt bằng **`SCB->VTOR = APP_ADDR`**, gọi `__DSB(); __ISB();`, nạp lại Stack Pointer chính bằng `__set_MSP(*(volatile uint32_t*)APP_ADDR)`, bật lại ngắt (hoặc để startup của App bật) rồi nhảy vào hàm `Reset_Handler` tại `*(volatile uint32_t*)(APP_ADDR + 4)`.

### M12-Q4 `[Chuyên sâu]`
Khi thực hiện xóa và ghi Flash nội (**In-Application Programming - IAP**) trong Custom Bootloader trên STM32F411 qua UART, CPU sẽ xảy ra hiện tượng gì trong suốt thời gian bộ điều khiển Flash đang xóa một Sector 128 KB (có thể mất tới **1–2 giây**)? Làm thế nào bạn thiết kế giao thức truyền gói tin UART và cơ chế bảo vệ để **(1) không bị mất byte UART trong lúc đang xóa/ghi Flash**, và **(2) thiết bị không bao giờ bị brick nếu sụt nguồn hoặc rút cáp UART giữa chừng**?
- **Key points:**
  - **Hiện tượng Bus Stall (Read-While-Write Stall trên Single-Bank Flash)**: STM32F411 chỉ có **1 Bank Flash duy nhất**, nên trong suốt 1–2 giây phần cứng Flash đang thực hiện lệnh Erase một sector 128 KB (hoặc vài chục µs khi Program word), mọi truy cập đọc lệnh (instruction fetch) và đọc bảng vector ngắt từ Flash đều bị **treo cứng trên bus AHB**! Nếu bên PC tiếp tục bơm dữ liệu UART sang trong lúc STM32 đang xóa Flash, thanh ghi `USART->DR` không được đọc sẽ lập tức bị tràn (`Overrun`) làm hỏng phiên nạp!
  - **Thiết kế giao thức Flow-Control theo từng gói (Packetized Stop-and-Wait / Chunked ACK Protocol)**: chia firmware thành các gói nhỏ (ví dụ `256` hoặc `1024 bytes` kèm `Header + Seq_Num + Length + Payload + CRC16`); PC gửi lệnh `CMD_ERASE` rồi **đứng chờ** tới khi STM32 xóa xong hoàn toàn các sector đích và gửi trả byte `ACK` mới bắt đầu gửi gói số 1; tương tự mỗi gói nhận đầy đủ vào buffer RAM, kiểm tra khớp CRC16 và ghi xong xuống Flash rồi STM32 mới gửi `ACK` cho phép PC bắn gói kế tiếp (nếu đang chạy Hardware Watchdog `IWDG`, hàm chờ xóa sector 128 KB hoặc các hàm nhạy cảm có thể đặt sang chạy trên SRAM bằng `__attribute__((section(".ramfunc")))` để kick watchdog hoặc phục vụ ngắt trên RAM).
  - **Thiết kế Anti-Brick khi mất nguồn giữa chừng**: vùng Sector 0 chứa Bootloader được bật bảo vệ chống ghi/xóa (`WRP`); cờ xác nhận Application hợp lệ (`Valid_Magic + Firmware_CRC32 + Firmware_Size`) nằm ở cuối quy trình nạp và **chỉ được ghi xuống Flash ở bước cuối cùng sau khi toàn bộ các gói của Application đã ghi xong và tính lại tổng CRC32 khớp 100%** — nếu đứt cáp hay mất điện ở gói 99%, lần cấp điện sau Bootloader thấy cờ `Valid_Magic` chưa có (hoặc tổng CRC32 sai) sẽ tự động dừng ở chế độ **Bootloader Recovery Mode** chờ nạp lại an toàn thay vì nhảy vào vùng code gãy nửa vời.

---

## MODULE 13: Quy trình V-Model, A-SPICE (SWE.1–SWE.6), Functional Safety & Debug (GDB / GHS Probe)

### M13-Q1 `[Cơ bản]`
Trong các dự án cho khách hàng **Nippon Seiki**, bạn đã trực tiếp thực hiện toàn bộ quy trình từ **`SWE.1` đến `SWE.6`** theo chuẩn **A-SPICE** và mô hình **V-Model** (biên soạn `SRS`, `SAD`, `SDD`; thực thi `SUT`, `SIT`, `SQT`). Hãy trình bày rõ đầu vào, đầu ra, tiêu chí kiểm chứng của từng bước từ `SWE.1` đến `SWE.6`, và nêu ví dụ thực tế từ một module bạn đã làm (như FPD-Link III hoặc Touch/Camera) để phân biệt bài test ở **`SIT` (`SWE.5`)** khác bài test ở **`SUT` (`SWE.4`)** và **`SQT` (`SWE.6`)** như thế nào?
- **Key points:**
  - Chuỗi đối xứng trên V-Model:
    - **`SWE.1` (SRS)** phân tích yêu cầu hệ thống thành yêu cầu phần mềm đo kiểm được ↔ kiểm chứng bởi **`SWE.6` (SQT)** trên bản phần mềm hoàn chỉnh ở mức hộp đen (ví dụ: cắm màn hình thật, bật nguồn đo thời gian lên hình, rút cáp FPD-Link kiểm tra hệ thống ghi đúng mã lỗi yêu cầu).
    - **`SWE.2` (SAD)** thiết kế kiến trúc tĩnh (phân rã component, phân lớp, cấp phát bộ nhớ/timing) & động (Sequence Diagram trên Enterprise Architect) ↔ kiểm chứng bởi **`SWE.5` (SIT)** tập trung vào **sự phối hợp tại ranh giới giữa các module/nhân** (ví dụ: kiểm chứng trình tự gọi bất đồng bộ giữa bộ điều phối `10ms` → `FPDLinkIIISer` → `IOBUS I2C Driver` → báo lỗi sang `SFM`, hoặc kiểm chứng giao thức bản tin IDC giữa `A7TouchPanelFramework` và `A53TouchPanelFramework`).
    - **`SWE.3` (SDD + Source Code)** thiết kế chi tiết từng hàm C (Activity Diagram, biên tham số, thuật toán) và lập trình chuẩn MISRA ↔ kiểm chứng bởi **`SWE.4` (SUT)** ở mức hộp trắng từng hàm đơn lẻ (dùng stub giả lập giá trị trả về của hàm đọc I2C để đạt độ phủ câu lệnh/nhánh).

### M13-Q2 `[Trung bình]`
Trong CV, bạn nhấn mạnh việc thiết lập **Bidirectional Traceability (Truy vết hai chiều)** xuyên suốt các pha để tuân thủ **Functional Safety (`FuSa`)**, đồng thời trực tiếp **đề xuất chỉnh sửa module cho khách hàng**. Hãy giải thích: khi khách hàng thay đổi yêu cầu (ví dụ loại bỏ một khối hiển thị phụ không còn dùng hoặc thêm cơ chế kiểm tra lỗi mới trên Dolphin+), quy trình đề xuất kỹ thuật, phân tích ảnh hưởng (**Impact Analysis**) và cập nhật truy vết của bạn diễn ra như thế nào? Trường hợp nào trong A-SPICE được phép rút gọn tài liệu (ví dụ khi xóa bỏ một driver cũ hoặc tái sử dụng nguyên mẫu API)?
- **Key points:**
  - Khi nhận bài toán mới hoặc phát hiện điểm bất hợp lý trong spec khách hàng: bước đầu lập tài liệu **Technical Approach / Achievement Method Proposal** phân tích phương án kiến trúc (so sánh ưu/nhược điểm như Synchronous vs Asynchronous I2C trên task `10ms`, tính toán timing budget trên bus, liệt kê danh sách thanh ghi và các mã lỗi SFM liên đới) để thống nhất và chốt xác nhận với khách hàng trước khi đi vào viết SRS/SAD/SDD.
  - **Phân tích phạm vi quy trình A-SPICE linh hoạt nhưng chặt chẽ**:
    - Với *tính năng thêm mới hoặc thay đổi hành vi/cấu hình phức tạp* (như thêm FPD-Link III Ser/Des, Touch Framework, USB Update, Camera V4L2): bắt buộc đi đủ trọn vẹn cả 6 pha `SWE.1` → `SWE.6` và duy trì ma trận truy vết 2 chiều khép kín (`Req ID` ↔ `Arch ID` ↔ `Detail Design ID` ↔ `Function Name` ↔ `UT/IT/SQT Test ID`).
    - Với *hạng mục chỉ gỡ bỏ module không còn trong phần cứng mới* (ví dụ tắt biên dịch driver HUD/TFT cũ): cập nhật ở mức mã nguồn/cấu hình build (`SWE.3`) và chạy kiểm thử tích hợp hồi quy (`SWE.5` SIT) để chứng minh việc tháo gỡ không gây lỗi dây chuyền lên các module còn lại mà không cần viết mới SRS/UT thừa thãi.

### M13-Q3 `[Nâng cao]`
Hãy phân tích cách các yêu cầu **Functional Safety (ISO 26262)** được hiện thực hóa thành các cơ chế kỹ thuật cụ thể xuyên suốt những module bạn đã làm trên Digital Cluster (từ kiến trúc đa nhân `CR5`/`CA7`/`CA53`, truyền thông `IPC/IDC`, giám sát hiển thị/camera cho tới `SFM` và `Watchdog`)?
- **Key points:**
  - **Cô lập miền an toàn (Freedom from Interference - FFI)**: tách rời các tác vụ an toàn & quản lý hệ thống sang nhân thời gian thực `CR5` (và lớp hiển thị sớm/ngoại vi kiểm soát chặt trên `CA7`) khỏi hệ điều hành phức tạp mức QM trên `CA53` (Linux, MP4, GUI phức tạp), bảo vệ không gian nhớ bằng MMU/MPU và kiểm soát băng thông/thời gian thực thi của task chu kỳ `10ms`.
  - **Phát hiện lỗi đầu-cuối (End-to-End Fault Detection)**: không tin tưởng mù quáng vào bất kỳ mắt xích trung gian nào — truyền thông liên nhân IDC/IPC đều có `Sequence Counter`, `Timeout` (`100ms` + retry) và kiểm tra hợp lệ tham số; đường truyền hiển thị FPD-Link III giám sát liên tục `PCLK_DETECT`, `LINK_DETECT`, `LOCK` và `CRC`; luồng Camera V4L2 vừa đo FPS phần mềm vừa kiểm tra **Video Region CRC phần cứng trên `CR5`** để bắt lỗi Frozen Frame.
  - **Quản lý chuyển tiếp về Safe State & Truy vết sau sự cố**: mọi bất thường từ cả 3 nhân đều hội tụ về **SFM** để lọc nhiễu (debounce), ghi vết bền vững xuống **EEPROM** (hoặc **SRAM `CA7` / thanh ghi PMU `CR5`** khi treo khẩn cấp) và phối hợp `SystemManagement` / **Multi-core Watchdog** đưa hệ thống về trạng thái an toàn trong giới hạn thời gian **FTTI**.

### M13-Q4 `[Chuyên sâu]`
Trong môi trường phát triển đa nhân thực tế của dự án Dolphin+ TCC8030 (sử dụng trình biên dịch/IDE Green Hills `MULTI` + thiết bị debug phần cứng **`GHS Probe`** cho `CR5`/`CA7` song hành cùng toolchain `arm-linux-gcc` + **`GDB`** cho Linux `CA53`), hãy mô tả quy trình bạn phối hợp các công cụ này để bắt một ca lỗi **treo hoặc sai lệch dữ liệu liên nhân giữa `CR5`/`CA7` và `CA53`** mà nếu chỉ nhìn log trên một phía thì không thể giải thích được!
- **Key points:**
  - **Phân định đúng vũ khí debug**: trên Linux `CA53`, dùng `GDB` / `gdbserver` và phân tích `coredump` + `DLT` để soi sâu trạng thái đa luồng `pthread`, mutex owner, backtrace của các tiến trình User-space (`CameraInputApp`, `A53TouchPanelFramework`, `SwUpdateUSB`); nhưng khi lỗi liên quan tới tương tác cấp thấp với `CR5`/`CA7`, ngắt GIC/Mailbox, cấu hình thanh ghi phần cứng `VIOC`/`LVDS`/`I2C` hoặc khi toàn chip treo cứng làm chết cổng console Linux thì **`GHS Probe` (kết nối JTAG/CoreSight cùng IDE Green Hills `MULTI`)** là công cụ quyết định.
  - **Kỹ thuật Debug đồng bộ đa nhân trên `GHS Probe`**:
    1. Dùng chế độ **Attach / Halt without Reset** lên target đang chạy để giữ nguyên hiện trường RAM và thanh ghi của cả `CR5`, `CA7` và `CA53`.
    2. Mở cửa sổ Memory/Struct Viewer nạp đồng thời file symbol `.elf` của `CR5` và `CA7` để kiểm tra trực tiếp vùng **Shared Memory IDC** (đối chiếu chỉ số `write_idx`/`read_idx`, `seq`, cờ `idc_sent`, trạng thái `transfer_status` của bảng I2C async `s_FPDLinkIIISer_mgt` / `T_TouchCtlr_Management`) — từ đó lập tức phát hiện được lỗi là do bên gửi chưa bắn ngắt Mailbox, do lệch cache chưa flush xuống DDR, hay do lệch alignment struct giữa compiler Green Hills (`CR5`/`CA7`) và `arm-linux-gcc` (`CA53`)!
    3. Đặt **Hardware Breakpoint / Data Watchpoint** lên vùng thanh ghi hoặc ô nhớ Shared Memory nghi vấn và đọc thanh ghi lỗi phần cứng (`DFSR`, `DFAR`, `IFSR`, Call Stack) cùng vùng crash SRAM/PMU để chốt chính xác dòng lệnh gốc gây lỗi.
