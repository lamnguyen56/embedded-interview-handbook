# 🎬 GStreamer Trong Embedded Linux: Lý Thuyết Cốt Lõi & Thực Chiến Hệ Thống Camera

> **Nguồn tham chiếu:** Chắt lọc và tinh gọn cho Embedded Linux từ bài thuyết trình [**"The GStreamer Multimedia Framework"**](https://www.youtube.com/watch?v=VLxAkmi9K-M) (*Martin Vachovski — Dublin C/C++ Meetup*).

---

## 1. Lý Thuyết Cốt Lõi (Tóm Gọn)

**GStreamer** là framework đa phương tiện viết bằng **C** (dựa trên mô hình hướng đối tượng `GObject`), cho phép xây dựng luồng xử lý Video/Audio bằng cách nối các khối chức năng độc lập (**Elements**) thành một đồ thị đường ống (**Pipeline**). **GStreamer Core** chỉ điều phối luồng dữ liệu, Thread và Đồng hồ; mọi thuật toán Camera/Codec/Màn hình nằm trong các **Plugins (`.so`)** nạp động.

### 1.1. Sơ Đồ Luồng Kiến Trúc Chuẩn Bên Trong GStreamer Pipeline

```mermaid
flowchart TB
    subgraph APP["ỨNG DỤNG C/C++ (Main Thread)"]
        CTRL["Điều khiển State (NULL -> PLAYING)<br/>Cấu hình g_object_set() / Gửi lệnh EOS, SEEK"]
        WATCH["Vòng lặp đọc GstBus<br/>(Nhận GstMessage: ERROR, EOS, STATE_CHANGED)"]
    end

    subgraph PIPE["GstPipeline (Top-level Bin: Cấp phát GstClock & GstBus)"]
        direction LR
        subgraph E1["1. Source Element (v4l2src)"]
            P1_SRC(["src pad"])
        end

        subgraph E2["2. Filter / Codec (v4l2h264enc)"]
            P2_SINK(["sink pad"])
            P2_SRC(["src pad"])
            P2_SINK --- P2_SRC
        end

        subgraph E3["3. Sink Element (waylandsink / filesink)"]
            P3_SINK(["sink pad"])
        end

        P1_SRC ==>|"1. Caps Negotiation (Chốt định dạng)<br/>2. GstBuffer (PTS + DMABuf fd)<br/>3. Downstream Event (CAPS, SEGMENT, EOS)"| P2_SINK
        P2_SRC ==>|"GstBuffer + Downstream Event"| P3_SINK

        P3_SINK -.->|"Upstream Event (QOS, SEEK) & GstQuery (ALLOCATION, LATENCY)"| P2_SRC
        P2_SINK -.->|"Upstream Event & GstQuery"| P1_SRC
    end

    CLK["GstClock (Đồng hồ chuẩn toàn cục)"]
    BUS["GstBus (Hàng đợi sự kiện Thread-safe)"]

    CTRL -->|"gst_element_set_state()"| PIPE
    CLK -.->|"Đồng bộ thời điểm hiển thị theo PTS"| E3
    PIPE -.->|"Các Streaming Threads đẩy GstMessage"| BUS
    BUS ==>|"Báo sự kiện bất đồng bộ"| WATCH
```

### 1.2. Bảng Tóm Tắt 7 Khái Niệm Xương Sống

| Thành phần | Bản chất ngắn gọn | Lưu ý thực chiến trên Embedded Linux |
| :--- | :--- | :--- |
| **`GstElement`** | Khối xử lý đơn lẻ, gồm 3 loại: **Source** (chỉ có `src` pad), **Filter/Codec/Mux/Demux** (có `sink` & `src` pad), **Sink** (chỉ có `sink` pad). | Ưu tiên dùng Element phần cứng của SoC (`v4l2src`, `v4l2h264enc`, `waylandsink`) thay vì Element chạy CPU (`videoconvert`, `x264enc`). |
| **`GstPad`** | Cổng kết nối vào (`sink`) và ra (`src`). Có 3 kiểu xuất hiện: **`Always`** (có sẵn), **`Sometimes`** (sinh động lúc chạy — phải bắt signal `"pad-added"`), **`On-Request`** (xin cấp phát thêm nhánh như ở `tee`). | Xem danh sách Pad của mọi Element bằng lệnh `gst-inspect-1.0 <tên_element>`. |
| **`GstCaps`** | Mô tả định dạng dữ liệu (`video/x-raw,format=NV12,width=1280,height=720,framerate=30/1`). Hai Pad tự đàm phán (**Caps Negotiation**) tìm định dạng chung trước khi chạy. | Nếu 2 khối không có định dạng chung (VD: Camera xuất `YUY2`, Encoder chỉ nhận `NV12`), Pipeline dừng ngay với lỗi **`not-negotiated (-4)`**. |
| **`GstBuffer`** | Gói dữ liệu chảy xuôi dòng, mang nhãn thời gian hiển thị (**`PTS`**) và trỏ tới vùng nhớ thực tế (`GstMemory`). | Dùng **`DMABuf` (`io-mode=dmabuf`)** để truyền thẳng File Descriptor vùng nhớ DMA vật lý giữa Camera → Encoder → Màn hình (**Zero-Copy, 0% CPU copy ảnh**). |
| **`GstEvent` & `GstQuery`** | **Event:** Tín hiệu điều khiển đi xuôi (`CAPS`, `EOS` kết thúc luồng) hoặc đi ngược (`SEEK` tua, `QOS` báo quá tải để bỏ frame). **Query:** Hỏi độ trễ (`LATENCY`), thời lượng (`DURATION`), vùng nhớ (`ALLOCATION`). | Khi ghi file `.mp4`, bắt buộc gửi sự kiện **`EOS`** xuống Pipeline trước khi tắt để `mp4mux` đóng gói xong bảng chỉ mục video. |
| **`GstBus`** | Hàng đợi thông điệp Thread-safe gom mọi cảnh báo/lỗi từ các luồng xử lý ngầm đẩy về `Main Thread` của ứng dụng C/C++. | Tuyệt đối không xử lý lỗi UI trực tiếp trên luồng dữ liệu mà luôn đọc qua `GstBus` (`GST_MESSAGE_ERROR`, `GST_MESSAGE_EOS`). |
| **`queue` & Threading** | Mặc định các Element nối thẳng chạy chung trên **1 Thread**. Mỗi khối **`queue`** đóng vai trò bộ đệm FIFO và **tách ra 1 Streaming Thread mới** ở đầu ra. | **Quy tắc bắt buộc:** Ngay sau mỗi nhánh chia của **`tee`** (hoặc `demuxer`) phải đặt **`queue`**, nếu thiếu sẽ gây **Deadlock** treo cứng Pipeline! |

### 1.3. Luồng Chuyển Đổi 4 Trạng Thái (`State Machine`)

```mermaid
stateDiagram-v2
    direction LR
    [*] --> NULL
    NULL --> READY : Mở thiết bị (/dev/video0)<br/>Cấp phát tài nguyên tĩnh
    READY --> PAUSED : Kích hoạt Pads & Tạo Threads<br/>(File: Preroll 1 frame | Live Camera: NO_PREROLL)
    PAUSED --> PLAYING : GstClock chạy<br/>Bơm và xử lý frame thời gian thực
    PLAYING --> PAUSED : Tạm dừng Clock
    PAUSED --> READY : Dừng Threads, xả Buffers
    READY --> NULL : Đóng /dev/video0, giải phóng toàn bộ RAM
```

### 1.4. Các Gói Plugin & 4 Công Cụ Debug Cần Nhớ
- **5 nhóm Plugin:** `base` (khung chuẩn, `appsrc`/`appsink`), `good` (ổn định, LGPL sạch: `v4l2src`, `mp4mux`, `rtp`), `bad` (công nghệ mới & phần cứng nhúng: `waylandsink`, `kmssink`, `v4l2codecs`, `webrtcbin`), `ugly` (vướng GPL/bằng sáng chế: `x264enc`), `libav` (bọc bộ giải mã `FFmpeg`).
- **4 lệnh tra cứu & debug:**
  1. `gst-inspect-1.0 <element>`: Xem Pad, Caps và tham số cấu hình của Element.
  2. `gst-launch-1.0`: Chạy thử nghiệm Pipeline ngay trên Terminal.
  3. `GST_DEBUG=3` (hoặc `GST_DEBUG=GST_CAPS:5`): Bật log tìm chính xác điểm nghẽn / lỗi lệch Caps.
  4. `GST_DEBUG_DUMP_DOT_DIR=/tmp`: Xuất sơ đồ Pipeline đang chạy ra file `.dot` (vẽ thành ảnh bằng Graphviz `dot -Tsvg`).

---

## 2. Ví Dụ Thực Chiến Duy Nhất: Hệ Thống Camera Trên Embedded Linux

### Bài Toán Thực Tế
Trên một board Embedded Linux (như NXP i.MX8 / Raspberry Pi / ECU Camera hành trình ô tô):
- Camera nối vào `/dev/video0` xuất ảnh thô `NV12` độ phân giải `1280x720 @ 30fps`.
- Yêu cầu xây dựng **1 Pipeline duy nhất** chạy **Zero-Copy (`DMABuf`)** chia làm 2 nhánh đồng thời:
  1. **Nhánh 1 (Hiển thị trực tiếp):** Đưa thẳng lên màn hình `Wayland` với độ trễ cực thấp (`< 40ms`), tự động bỏ frame cũ nếu màn hình bận (`leaky=downstream`).
  2. **Nhánh 2 (Ghi hình hộp đen):** Đưa vào bộ nén H.264 phần cứng (`v4l2h264enc`) và đóng gói lưu thành tệp `/tmp/camera_record.mp4` hoàn chỉnh.

---

### 2.1. Sơ Đồ Luồng Hệ Thống Camera Toàn Trình (Hardware → Kernel → GStreamer Threads)

```mermaid
flowchart TB
    subgraph HW["1. TẦNG PHẦN CỨNG (SoC & Ngoại Vi)"]
        SENSOR["Cảm biến Camera<br/>(MIPI CSI-2 / USB)"]
        DMA_RAM[("Vùng nhớ Vật lý CMA / DMA<br/>(Dùng chung Zero-Copy)")]
        VPU["Khối VPU Phần cứng<br/>(Hardware H.264 Encoder)"]
        DISP["Khối Display / GPU"]
        SENSOR -->|"Ghi thẳng frame NV12"| DMA_RAM
        DMA_RAM -->|"Đọc trực tiếp"| VPU
        DMA_RAM -->|"Đọc trực tiếp"| DISP
    end

    subgraph KERNEL["2. TẦNG NHÂN LINUX (Kernel Drivers)"]
        V4L2_CAP["V4L2 Capture Driver<br/>(/dev/video0)"]
        V4L2_ENC["V4L2 M2M Encoder Driver<br/>(/dev/video11)"]
        DRM["DRM / KMS & Wayland Compositor"]
    end

    subgraph GST["3. TẦNG USER SPACE — GSTREAMER PIPELINE (Chỉ truyền dmabuf_fd qua các Pad)"]
        subgraph TH1["Thread 1: Luồng Thu Hình (Capture Thread)"]
            SRC["v4l2src<br/>device=/dev/video0<br/>io-mode=dmabuf"]
            CAPS["capsfilter<br/>video/x-raw,format=NV12,<br/>1280x720,30/1"]
            TEE{"tee name=t"}
            SRC ==>|"dmabuf_fd"| CAPS ==> TEE
        end

        subgraph TH2["Thread 2: Luồng Hiển Thị (Tách bởi queue 1)"]
            Q1["queue<br/>max-size-buffers=2<br/>leaky=downstream"]
            WSINK["waylandsink<br/>sync=false"]
            Q1 ==>|"Frame mới nhất"| WSINK
        end

        subgraph TH3["Thread 3: Luồng Nén & Lưu File (Tách bởi queue 2)"]
            Q2["queue"]
            ENC["v4l2h264enc"]
            PARSE["h264parse"]
            MUX["mp4mux"]
            FSINK["filesink<br/>location=/tmp/camera_record.mp4"]
            Q2 ==> ENC ==>|"video/x-h264"| PARSE ==> MUX ==> FSINK
        end

        TEE ==>|"src_0"| Q1
        TEE ==>|"src_1"| Q2
    end

    V4L2_CAP <-->|"Xuất dmabuf_fd"| SRC
    ENC <-->|"Truyền dmabuf_fd"| V4L2_ENC
    WSINK -->|"Truyền dmabuf_fd"| DRM
```

---

### 2.2. Làm Thế Nào & Chạy Ra Làm Sao (Từng Bước Cụ Thể)

#### Bước 1: Kiểm tra phần cứng Camera và thử nhanh bằng lệnh CLI trên Board
Trước khi viết code C, kiểm tra định dạng thực tế Camera hỗ trợ và chạy thử bằng `gst-launch-1.0` (cờ **`-e`** bắt buộc phải có để khi nhấn `Ctrl+C`, GStreamer bắn sự kiện `EOS` đóng file `.mp4` an toàn):

```bash
# 1. Xác nhận /dev/video0 hỗ trợ định dạng NV12 1280x720@30fps
v4l2-ctl -d /dev/video0 --list-formats-ext

# 2. Chạy thử toàn bộ Pipeline Camera 2 nhánh ngay trên Terminal
gst-launch-1.0 -e \
  v4l2src device=/dev/video0 io-mode=dmabuf ! \
  video/x-raw,format=NV12,width=1280,height=720,framerate=30/1 ! \
  tee name=t \
    t. ! queue max-size-buffers=2 leaky=downstream ! waylandsink sync=false \
    t. ! queue ! v4l2h264enc ! h264parse ! mp4mux ! filesink location=/tmp/camera_record.mp4
```
> *(Mẹo nếu bạn muốn chạy thử ngay trên Laptop Ubuntu bằng Webcam thường chưa có `Wayland`/`VPU cứng`: thay `io-mode=dmabuf` bằng rỗng, thay `waylandsink` bằng `videoconvert ! autovideosink`, và thay `v4l2h264enc` bằng `videoconvert ! x264enc tune=zerolatency`).*

---

#### Bước 2: Viết ứng dụng C điều khiển Hệ thống Camera (`camera_system.c`)

Trong sản phẩm thực tế, ta viết chương trình C khởi chạy Pipeline trên, lắng nghe `GstBus`, và xử lý `Ctrl+C` (`SIGINT`) bằng cách **bắn sự kiện `EOS` vào Pipeline** để `mp4mux` chốt xong file video rồi mới tắt phần cứng:

```c
#include <gst/gst.h>
#include <signal.h>
#include <stdio.h>

static GstElement *g_pipeline = NULL;

/* Khi người dùng nhấn Ctrl+C (hoặc nhận lệnh tắt hệ thống):
 * KHÔNG tắt ngang Pipeline ngay, mà bắn sự kiện EOS để mp4mux đóng header file .mp4 an toàn! */
static void sigint_handler(int signum) {
    (void)signum;
    if (g_pipeline != NULL) {
        printf("\n[SIGNAL] Nhận Ctrl+C -> Đang gửi sự kiện EOS để chốt file MP4...\n");
        gst_element_send_event(g_pipeline, gst_event_new_eos());
    }
}

int main(int argc, char *argv[]) {
    gst_init(&argc, &argv);
    signal(SIGINT, sigint_handler);

    /* 1. Tạo các Elements chuẩn của hệ thống Camera */
    g_pipeline         = gst_pipeline_new("embedded-camera-pipeline");
    GstElement *src    = gst_element_factory_make("v4l2src",      "cam_src");
    GstElement *capsf  = gst_element_factory_make("capsfilter",   "cam_caps");
    GstElement *tee    = gst_element_factory_make("tee",          "splitter");

    /* Nhánh 1: Hiển thị màn hình thời gian thực */
    GstElement *q_disp = gst_element_factory_make("queue",        "q_display");
    GstElement *vsink  = gst_element_factory_make("waylandsink",  "wayland_out");

    /* Nhánh 2: Nén H.264 phần cứng & ghi file MP4 */
    GstElement *q_rec  = gst_element_factory_make("queue",        "q_record");
    GstElement *enc    = gst_element_factory_make("v4l2h264enc",  "hw_h264_enc");
    GstElement *parse  = gst_element_factory_make("h264parse",    "h264_parser");
    GstElement *mux    = gst_element_factory_make("mp4mux",       "mp4_muxer");
    GstElement *fsink  = gst_element_factory_make("filesink",     "file_out");

    if (!g_pipeline || !src || !capsf || !tee || !q_disp || !vsink ||
        !q_rec || !enc || !parse || !mux || !fsink) {
        fprintf(stderr, "[FATAL] Thiếu Plugin GStreamer trên hệ thống!\n");
        return -1;
    }

    /* 2. Cấu hình tham số cho từng khối qua GObject Properties */
    g_object_set(G_OBJECT(src),   "device", "/dev/video0", "io-mode", 4 /* dmabuf */, NULL);
    g_object_set(G_OBJECT(q_disp),"max-size-buffers", 2, "leaky", 2 /* downstream */, NULL);
    g_object_set(G_OBJECT(vsink), "sync", FALSE, NULL);
    g_object_set(G_OBJECT(fsink), "location", "/tmp/camera_record.mp4", NULL);

    GstCaps *caps = gst_caps_from_string("video/x-raw,format=NV12,width=1280,height=720,framerate=30/1");
    g_object_set(G_OBJECT(capsf), "caps", caps, NULL);
    gst_caps_unref(caps);

    /* 3. Đưa tất cả vào Pipeline và nối các Static Pads */
    gst_bin_add_many(GST_BIN(g_pipeline),
                     src, capsf, tee, q_disp, vsink, q_rec, enc, parse, mux, fsink, NULL);

    if (!gst_element_link_many(src, capsf, tee, NULL) ||
        !gst_element_link_many(q_disp, vsink, NULL) ||
        !gst_element_link_many(q_rec, enc, parse, mux, fsink, NULL)) {
        fprintf(stderr, "[FATAL] Lỗi nối các Static Pads!\n");
        gst_object_unref(g_pipeline);
        return -1;
    }

    /* 4. Xin cấp phát 2 Request Pads từ khối 'tee' để cắm vào 2 'queue' của 2 nhánh */
    GstPad *tee_disp_pad = gst_element_request_pad_simple(tee, "src_%u");
    GstPad *tee_rec_pad  = gst_element_request_pad_simple(tee, "src_%u");
    GstPad *q_disp_sink  = gst_element_get_static_pad(q_disp, "sink");
    GstPad *q_rec_sink   = gst_element_get_static_pad(q_rec,  "sink");

    if (gst_pad_link(tee_disp_pad, q_disp_sink) != GST_PAD_LINK_OK ||
        gst_pad_link(tee_rec_pad,  q_rec_sink)  != GST_PAD_LINK_OK) {
        fprintf(stderr, "[FATAL] Lỗi nối Request Pads từ khối tee!\n");
        return -1;
    }
    gst_object_unref(q_disp_sink);
    gst_object_unref(q_rec_sink);

    /* 5. Chuyển trạng thái sang PLAYING */
    if (gst_element_set_state(g_pipeline, GST_STATE_PLAYING) == GST_STATE_CHANGE_FAILURE) {
        fprintf(stderr, "[FATAL] Không thể khởi chạy Camera Pipeline!\n");
        return -1;
    }
    printf("[CAMERA RUNNING] Đang hiển thị màn hình & ghi hình vào /tmp/camera_record.mp4 (Nhấn Ctrl+C để dừng)...\n");

    /* 6. Đứng chờ thông báo ERROR hoặc EOS trên GstBus */
    GstBus *bus = gst_element_get_bus(g_pipeline);
    GstMessage *msg = gst_bus_timed_pop_filtered(
        bus, GST_CLOCK_TIME_NONE,
        (GstMessageType)(GST_MESSAGE_ERROR | GST_MESSAGE_EOS)
    );

    if (msg != NULL) {
        if (GST_MESSAGE_TYPE(msg) == GST_MESSAGE_ERROR) {
            GError *err = NULL;
            gchar *dbg  = NULL;
            gst_message_parse_error(msg, &err, &dbg);
            fprintf(stderr, "[BUS ERROR] Lỗi tại '%s': %s\n", GST_OBJECT_NAME(msg->src), err->message);
            g_clear_error(&err);
            g_free(dbg);
        } else if (GST_MESSAGE_TYPE(msg) == GST_MESSAGE_EOS) {
            printf("[BUS EOS] Đã chốt xong header file MP4 hoàn chỉnh!\n");
        }
        gst_message_unref(msg);
    }

    /* 7. Giải phóng Request Pads, hạ về NULL để đóng /dev/video0 và thu hồi RAM */
    gst_element_release_request_pad(tee, tee_disp_pad);
    gst_element_release_request_pad(tee, tee_rec_pad);
    gst_object_unref(tee_disp_pad);
    gst_object_unref(tee_rec_pad);
    gst_object_unref(bus);

    gst_element_set_state(g_pipeline, GST_STATE_NULL);
    gst_object_unref(g_pipeline);
    printf("[CLEAN EXIT] Đã đóng Camera và thoát an toàn.\n");
    return 0;
}
```

---

#### Bước 3: Biên dịch & Chạy Thực Tế Ra Kết Quả Như Thế Nào?

1. **Biên dịch chương trình (trên Board hoặc Cross-compile bằng SDK của Yocto):**
   ```bash
   # Nếu dùng Yocto SDK trên PC thì chạy 'source /opt/poky/.../environment-setup-...' trước, rồi dùng $CC:
   ${CC:-gcc} -Wall -Wextra -O2 camera_system.c -o camera_system $(pkg-config --cflags --libs gstreamer-1.0)
   ```

2. **Chạy trên Board nhúng & Quan sát kết quả thực tế:**
   ```bash
   ./camera_system
   ```
   - **Trên Màn hình của Board:** Hình ảnh trực tiếp từ Camera `1280x720 @ 30fps` hiện lên tức thì, mượt mà, không bị trễ khung hình.
   - **Kiểm tra tài nguyên hệ thống (`top`):** Tiến trình `camera_system` chỉ chiếm **~4% – 8% CPU** vì dữ liệu ảnh đi thẳng qua `DMABuf` giữa Camera Driver, VPU H.264 và màn hình Wayland.
   - **Khi nhấn `Ctrl+C` sau 15 giây quay hình — Log trên Terminal in ra:**
     ```text
     [CAMERA RUNNING] Đang hiển thị màn hình & ghi hình vào /tmp/camera_record.mp4 (Nhấn Ctrl+C để dừng)...
     ^C
     [SIGNAL] Nhận Ctrl+C -> Đang gửi sự kiện EOS để chốt file MP4...
     [BUS EOS] Đã chốt xong header file MP4 hoàn chỉnh!
     [CLEAN EXIT] Đã đóng Camera và thoát an toàn.
     ```
   - **Kiểm chứng tệp video đầu ra:**
     ```bash
     gst-discoverer-1.0 /tmp/camera_record.mp4
     # -> Báo rõ: Container: Quicktime/MP4 | Video: H.264 (1280x720, 30fps), Duration: 0:00:15, phát lại mượt trên mọi trình xem video!
     ```
