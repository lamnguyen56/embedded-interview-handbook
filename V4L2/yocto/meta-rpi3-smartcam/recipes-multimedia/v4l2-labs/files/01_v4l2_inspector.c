/**
 * @file    01_v4l2_inspector.c
 * @brief   Công cụ C11 chẩn đoán tầng thấp V4L2 Device Nodes & Media Controller.
 * @author  RPi3-SmartCam Project (Stage 2 Lab)
 *
 * @details
 * Chương trình sử dụng trực tiếp System Call (open, ioctl, close) và 2 header
 * chuẩn của Linux Kernel UAPI (<linux/videodev2.h>, <linux/media.h>) — hoàn toàn
 * KHÔNG phụ thuộc bất kỳ thư viện ngoài nào (0 external libraries) — để thay thế
 * chức năng cốt lõi của `v4l2-ctl --list-devices` và `media-ctl -p`:
 *   - Phần 1: Quét /dev/video0..35 qua VIDIOC_QUERYCAP & VIDIOC_ENUM_FMT,
 *             minh họa cách đọc chuẩn `cap.device_caps` thay vì `cap.capabilities`.
 *   - Phần 2: Quét /dev/media0..7 qua MEDIA_IOC_DEVICE_INFO & kỹ thuật gọi 2 pha
 *             MEDIA_IOC_G_TOPOLOGY để vẽ sơ đồ Entities -> Pads -> MC Data Links.
 *
 * @par Cách biên dịch chéo trên Linux Host:
 * @code
 *   aarch64-linux-gnu-gcc -Wall -Wextra -Werror -O2 01_v4l2_inspector.c -o v4l2_inspector
 * @endcode
 */

#include <errno.h>          /* Mã lỗi hệ thống (errno, EINVAL...) */
#include <fcntl.h>          /* Cờ mở file thiết bị (open, O_RDONLY, O_NONBLOCK) */
#include <stdint.h>         /* Kiểu số nguyên cố định bit (uint32_t, uintptr_t) */
#include <stdio.h>          /* Hàm xuất/định dạng chuỗi (printf, snprintf) */
#include <stdlib.h>         /* Cấp phát bộ nhớ động trên Heap (calloc, free) */
#include <string.h>         /* Xóa sạch vùng nhớ struct trước ioctl (memset) */
#include <sys/ioctl.h>      /* System call giao tiếp trực tiếp với driver (ioctl) */
#include <unistd.h>         /* Đóng file descriptor sau khi dùng (close) */

#include <linux/media.h>    /* Kernel UAPI cho Media Controller (/dev/media*) */
#include <linux/videodev2.h>/* Kernel UAPI cho V4L2 Core (/dev/video*) */

/**
 * @def   V4L2_CAP_IO_MC
 * @brief Cờ báo hiệu thiết bị V4L2 được điều phối bởi Media Controller (MC-centric).
 * @note  Định nghĩa dự phòng (fallback) phòng trường hợp toolchain dùng header cũ.
 */
#ifndef V4L2_CAP_IO_MC
#define V4L2_CAP_IO_MC 0x20000000
#endif

/**
 * @brief  Giải mã mã định dạng điểm ảnh FourCC 32-bit sang chuỗi 4 ký tự ASCII.
 *
 * @details
 * Trong V4L2, mỗi định dạng ảnh (như 'NV12', 'YUYV', 'pGAA', 'H264') được nén
 * thành một số nguyên 32-bit theo thứ tự Little-Endian (byte thấp nhất là ký tự đầu).
 *
 * @param[in]  pixfmt  Mã FourCC 32-bit lấy từ `v4l2_fmtdesc.pixelformat`.
 * @param[out] out     Mảng tối thiểu 5 byte để nhận 4 ký tự ASCII + ký tự kết thúc '\0'.
 */
static void fourcc_to_str(uint32_t pixfmt, char out[5])
{
    out[0] = (char)(pixfmt & 0xFF);         /* Lấy 8 bit thấp nhất (bits 0..7)   -> Ký tự 1 */
    out[1] = (char)((pixfmt >> 8) & 0xFF);  /* Dịch phải 8 bit     (bits 8..15)  -> Ký tự 2 */
    out[2] = (char)((pixfmt >> 16) & 0xFF); /* Dịch phải 16 bit    (bits 16..23) -> Ký tự 3 */
    out[3] = (char)((pixfmt >> 24) & 0xFF); /* Dịch phải 24 bit    (bits 24..31) -> Ký tự 4 */
    out[4] = '\0';                          /* Ký tự null-terminator kết thúc chuỗi C */
}

/**
 * @brief  Phân loại vai trò thực tế của một node `/dev/videoN` dựa trên `device_caps`.
 *
 * @details
 * Thứ tự kiểm tra rất quan trọng: thiết bị Memory-to-Memory (M2M như chip nén H.264
 * `/dev/video11`) phải được kiểm tra TRƯỚC, vì bản thân thiết bị M2M vừa nhận dữ liệu
 * vào vừa xuất dữ liệu ra.
 *
 * @param[in] dcaps  Mặt nạ bit `device_caps` của riêng node `/dev/videoN` đang xét.
 * @return    Chuỗi hằng (const char *) mô tả ngắn gọn vai trò phần cứng của node.
 */
static const char *classify_role(uint32_t dcaps)
{
    /* 1. Khối xử lý Memory-to-Memory (nhận từ RAM, xử lý cứng, trả về RAM: Codec H.264, ISP) */
    if (dcaps & (V4L2_CAP_VIDEO_M2M | V4L2_CAP_VIDEO_M2M_MPLANE))
        return "M2M-CODEC/ISP";

    /* 2. Cổng thu hình ảnh (Capture): nếu có thêm cờ IO_MC thì chính là cổng CSI như unicam */
    if (dcaps & (V4L2_CAP_VIDEO_CAPTURE | V4L2_CAP_VIDEO_CAPTURE_MPLANE))
        return (dcaps & V4L2_CAP_IO_MC) ? "CSI-CAPTURE(MC)" : "VIDEO-CAPTURE";

    /* 3. Cổng nạp ảnh đầu vào cho khối M2M (ví dụ: /dev/video13 ngõ vào Raw của bcm2835-isp) */
    if (dcaps & (V4L2_CAP_VIDEO_OUTPUT | V4L2_CAP_VIDEO_OUTPUT_MPLANE))
        return "M2M-OUTPUT(IN)";

    /* 4. Cổng thu dữ liệu phụ trợ/thống kê (ví dụ: /dev/video1 embedded, /dev/video16 3A stats) */
    if (dcaps & V4L2_CAP_META_CAPTURE)
        return "META-CAPTURE(3A/EMB)";

    /* 5. Cổng nạp tham số cấu hình metadata xuống phần cứng ISP */
    if (dcaps & V4L2_CAP_META_OUTPUT)
        return "META-OUTPUT(CFG)";

    return "OTHER-V4L2";
}

/**
 * @brief  Liệt kê các định dạng pixel (FourCC) mà một node `/dev/videoN` hỗ trợ.
 *
 * @details
 * Sử dụng `ioctl(VIDIOC_ENUM_FMT)` lặp tăng chỉ số `index = 0, 1, 2...` trên từng
 * loại hàng đợi buffer (`v4l2_buf_type`) mà node đó hỗ trợ cho tới khi Kernel trả về
 * lỗi (-1 / EINVAL) báo hiệu đã hết danh sách.
 *
 * @param[in] fd     File descriptor đang mở của node `/dev/videoN`.
 * @param[in] dcaps  Mặt nạ bit `device_caps` để chọn đúng loại `v4l2_buf_type`.
 */
static void print_sample_formats(int fd, uint32_t dcaps)
{
    uint32_t types[4];  /* Mảng lưu tối đa 4 loại hàng đợi buffer mà node này có thể sở hữu */
    int ntypes = 0;     /* Số lượng loại buffer thực tế cần quét */

    /* Kiểm tra từng bit tính năng để nạp đúng mã v4l2_buf_type tương ứng (tránh lỗi EINVAL) */
    if (dcaps & V4L2_CAP_VIDEO_CAPTURE)
        types[ntypes++] = V4L2_BUF_TYPE_VIDEO_CAPTURE;        /* Thu ảnh 1 mặt phẳng (unicam) */
    if (dcaps & V4L2_CAP_VIDEO_CAPTURE_MPLANE)
        types[ntypes++] = V4L2_BUF_TYPE_VIDEO_CAPTURE_MPLANE; /* Ngõ ra đa mặt phẳng (codec) */
    if (dcaps & V4L2_CAP_VIDEO_OUTPUT_MPLANE)
        types[ntypes++] = V4L2_BUF_TYPE_VIDEO_OUTPUT_MPLANE;  /* Ngõ vào đa mặt phẳng (codec) */
    if (dcaps & V4L2_CAP_META_CAPTURE)
        types[ntypes++] = V4L2_BUF_TYPE_META_CAPTURE;         /* Hàng đợi thu metadata/3A stats */

    /* Duyệt qua từng loại hàng đợi (IN hoặc OUT) đã phát hiện ở trên */
    for (int t = 0; t < ntypes; t++) {
        struct v4l2_fmtdesc fmtd; /* Struct chứa thông tin 1 định dạng ảnh do Kernel điền */
        int shown = 0;            /* Đếm tổng số định dạng tìm thấy trên hàng đợi này */

        /* Nhãn 'IN ' cho hàng đợi nạp dữ liệu vào M2M, 'OUT' cho hàng đợi xuất dữ liệu ra */
        printf("      Formats (%s): ",
               (types[t] == V4L2_BUF_TYPE_VIDEO_OUTPUT_MPLANE) ? "IN " : "OUT");

        /* Quét tuần tự index từ 0..63 cho đến khi VIDIOC_ENUM_FMT trả < 0 (hết danh sách) */
        for (uint32_t idx = 0; idx < 64; idx++) {
            memset(&fmtd, 0, sizeof(fmtd)); /* BẮT BUỘC xóa 0 toàn bộ struct (đặc biệt mảng reserved) */
            fmtd.index = idx;               /* Vị trí định dạng muốn hỏi (0, 1, 2...) */
            fmtd.type = types[t];           /* Loại hàng đợi buffer đang hỏi */

            /* Gọi xuống Kernel V4L2 Core; trả về < 0 nghĩa là đã liệt kê hết các format */
            if (ioctl(fd, VIDIOC_ENUM_FMT, &fmtd) < 0)
                break;

            /* Chỉ in tối đa 6 mã đầu tiên cho gọn màn hình (unicam có tới >30 mã Bayer) */
            if (shown < 6) {
                char fcc[5];
                fourcc_to_str(fmtd.pixelformat, fcc); /* Đổi số 32-bit sang chữ 4 ký tự */

                /* Nếu định dạng là luồng nén (như H264, MJPG) thì gắn thêm nhãn [COMP] */
                printf("%s'%s'%s", (shown > 0) ? ", " : "", fcc,
                       (fmtd.flags & V4L2_FMT_FLAG_COMPRESSED) ? "[COMP]" : "");
            }
            shown++;
        }

        /* Thông báo số lượng định dạng còn lại bị ẩn (nếu > 6) */
        if (shown > 6)
            printf(" ... (+%d more)", shown - 6);
        else if (shown == 0)
            printf("(none)");
        printf("\n");
    }
}

/**
 * @brief  Quét toàn bộ `/dev/video0` .. `/dev/video35` và in thông số `VIDIOC_QUERYCAP`.
 *
 * @details
 * Áp dụng Quy tắc Vàng của V4L2:
 * - `cap.capabilities`: Chứa TỔNG HỢP tính năng của toàn bộ phần cứng (dễ gây nhầm lẫn).
 * - `cap.device_caps` : Chỉ chứa tính năng của ĐÚNG file `/dev/videoN` đang mở (khi cờ
 *                       `V4L2_CAP_DEVICE_CAPS` bật).
 * Luôn nhận diện thiết bị bằng `cap.driver` / `cap.card` thay vì gắn cứng số `/dev/video0`.
 */
static void scan_v4l2_video_nodes(void)
{
    int found = 0; /* Đếm tổng số node /dev/video* thực sự tồn tại trên hệ thống */

    printf("==============================================================================\n");
    printf(" [PART 1] V4L2 VIDEO DEVICE NODES (/dev/video0 .. /dev/video35)\n");
    printf("==============================================================================\n");

    /* Duyệt dải số 0..35 (trên RPi 3B+, unicam ở 0..1, codec ở 10..12/18/31, isp ở 13..16/20..23) */
    for (int i = 0; i <= 35; i++) {
        char path[32];
        struct v4l2_capability cap;

        /* Tạo đường dẫn chuỗi, ví dụ "/dev/video11" */
        snprintf(path, sizeof(path), "/dev/video%d", i);

        /* Mở file thiết bị ở chế độ chỉ đọc + không chặn (tránh treo nếu thiết bị đang bận) */
        int fd = open(path, O_RDONLY | O_NONBLOCK);
        if (fd < 0)
            continue; /* Node không tồn tại (ví dụ video2..video9 trống) -> bỏ qua */

        memset(&cap, 0, sizeof(cap)); /* Xóa sạch vùng nhớ trước khi truyền xuống Kernel */

        /* Gọi ioctl VIDIOC_QUERYCAP để hỏi danh tính driver, tên card và mặt nạ tính năng */
        if (ioctl(fd, VIDIOC_QUERYCAP, &cap) == 0) {
            /*
             * QUY TẮC VÀNG V4L2: Nếu driver hỗ trợ V4L2_CAP_DEVICE_CAPS, BẮT BUỘC lấy
             * `cap.device_caps` (tính năng của riêng file /dev/videoN này) thay vì `cap.capabilities`!
             */
            uint32_t dcaps = (cap.capabilities & V4L2_CAP_DEVICE_CAPS)
                                 ? cap.device_caps
                                 : cap.capabilities;

            /* Ép kiểu (const char *) vì trường driver/card trong UAPI khai báo là __u8[] */
            printf("  %-13s | %-20s | driver=%-15s | card=%s\n",
                   path, classify_role(dcaps),
                   (const char *)cap.driver, (const char *)cap.card);

            /* In địa chỉ bus phần cứng (vd: platform:3f801000.csi), mã hex caps và cờ DMA/MC */
            printf("      bus_info=%-23s | device_caps=0x%08x%s%s\n",
                   (const char *)cap.bus_info, dcaps,
                   (dcaps & V4L2_CAP_STREAMING) ? " [STREAMING]" : "",
                   (dcaps & V4L2_CAP_IO_MC) ? " [IO_MC]" : "");

            /* Liệt kê các mã màu FourCC hỗ trợ trên node này */
            print_sample_formats(fd, dcaps);
            found++;
        }

        /* Luôn đóng fd ngay sau khi quét xong từng node để không rò rỉ tài nguyên */
        close(fd);
    }

    if (found == 0)
        printf("  [WARN] No /dev/video* nodes found! Check lsmod for unicam/isp/codec.\n");
    else
        printf("\n  => Total active /dev/video* endpoints discovered: %d\n\n", found);
}

/**
 * @brief  Tìm kiếm con trỏ tới một thực thể (Entity) trong mảng phẳng theo ID số.
 *
 * @param[in] ents      Mảng các thực thể `media_v2_entity` thu được từ Kernel.
 * @param[in] num_ents  Tổng số phần tử trong mảng `ents`.
 * @param[in] id        Mã định danh `entity_id` cần tra cứu.
 * @return    Con trỏ tới struct `media_v2_entity` khớp ID, hoặc `NULL` nếu không thấy.
 */
static const struct media_v2_entity *find_entity_by_id(
    const struct media_v2_entity *ents, uint32_t num_ents, uint32_t id)
{
    for (uint32_t i = 0; i < num_ents; i++) {
        if (ents[i].id == id)
            return &ents[i]; /* Trả về địa chỉ phần tử có ID trùng khớp */
    }
    return NULL;
}

/**
 * @brief  Tìm kiếm con trỏ tới một chân kết nối (Pad) trong mảng phẳng theo ID số.
 *
 * @param[in] pads      Mảng các chân cắm `media_v2_pad` thu được từ Kernel.
 * @param[in] num_pads  Tổng số phần tử trong mảng `pads`.
 * @param[in] id        Mã định danh `source_id` hoặc `sink_id` lấy từ `media_v2_link`.
 * @return    Con trỏ tới struct `media_v2_pad` khớp ID, hoặc `NULL` nếu không thấy.
 */
static const struct media_v2_pad *find_pad_by_id(
    const struct media_v2_pad *pads, uint32_t num_pads, uint32_t id)
{
    for (uint32_t i = 0; i < num_pads; i++) {
        if (pads[i].id == id)
            return &pads[i]; /* Từ pad tìm được, ta sẽ tra ngược ra pad->entity_id */
    }
    return NULL;
}

/**
 * @brief  Giải phẫu đồ thị kết nối bên trong một thiết bị `/dev/mediaN`.
 *
 * @details
 * Sử dụng kỹ thuật gọi `ioctl(MEDIA_IOC_G_TOPOLOGY)` **2 pha (Two-Pass Allocation)**:
 *   - **Pha 1:** Gọi với struct `topo` toàn 0 để Kernel trả về số lượng `num_entities`,
 *                `num_pads`, `num_links` hiện có.
 *   - **Pha 2:** Dùng `calloc()` cấp phát mảng động đúng bằng số lượng trên, gán địa chỉ
 *                vào `ptr_entities / ptr_pads / ptr_links` rồi gọi lại `MEDIA_IOC_G_TOPOLOGY`
 *                để Kernel chép toàn bộ dữ liệu đồ thị lên User-space.
 *
 * @param[in] path  Đường dẫn tới node Media Controller (ví dụ: `"/dev/media0"`).
 */
static void inspect_single_media_dev(const char *path)
{
    /* Mở node /dev/mediaN; nếu không tồn tại thì thoát êm */
    int fd = open(path, O_RDONLY);
    if (fd < 0)
        return;

    /* Bước 1: Hỏi tên driver quản lý /dev/mediaN này (unicam, bcm2835-isp hay bcm2835-codec) */
    struct media_device_info mdi;
    memset(&mdi, 0, sizeof(mdi));
    if (ioctl(fd, MEDIA_IOC_DEVICE_INFO, &mdi) < 0) {
        close(fd);
        return;
    }

    printf("  [%s] driver='%s' | model='%s' | bus='%s'\n",
           path, mdi.driver, mdi.model, mdi.bus_info);

    /* Bước 2 (PHA 1): Truyền con trỏ NULL (0) để hỏi Kernel cần cấp phát bao nhiêu phần tử */
    struct media_v2_topology topo;
    memset(&topo, 0, sizeof(topo));
    if (ioctl(fd, MEDIA_IOC_G_TOPOLOGY, &topo) < 0) {
        close(fd);
        return;
    }

    /* Cấp phát bộ nhớ Heap vừa khít cho 3 mảng: Thực thể (Entities), Chân (Pads), Dây nối (Links) */
    struct media_v2_entity *ents = calloc(topo.num_entities ? topo.num_entities : 1, sizeof(*ents));
    struct media_v2_pad *pads = calloc(topo.num_pads ? topo.num_pads : 1, sizeof(*pads));
    struct media_v2_link *links = calloc(topo.num_links ? topo.num_links : 1, sizeof(*links));

    if (ents && pads && links) {
        /* Bước 3 (PHA 2): Gán địa chỉ vùng nhớ vừa cấp phát vào trường __u64 của struct UAPI */
        topo.ptr_entities = (__u64)(uintptr_t)ents;
        topo.ptr_pads = (__u64)(uintptr_t)pads;
        topo.ptr_links = (__u64)(uintptr_t)links;
        topo.num_interfaces = 0; /* Không cần lấy danh sách interface devnode phụ */
        topo.ptr_interfaces = 0;

        /* Gọi lại MEDIA_IOC_G_TOPOLOGY lần 2 để Kernel điền dữ liệu thật vào 3 mảng */
        if (ioctl(fd, MEDIA_IOC_G_TOPOLOGY, &topo) == 0) {
            /* In danh sách tất cả các khối phần cứng (Entities) bên trong /dev/mediaN */
            printf("      Entities (%u): ", topo.num_entities);
            for (uint32_t e = 0; e < topo.num_entities; e++) {
                printf("%s\"%s\"(id=%u)", (e > 0) ? ", " : "", ents[e].name, ents[e].id);
            }
            printf("\n");

            /* Duyệt mảng Links để vẽ các đường truyền dữ liệu ảnh (DATA_LINK) giữa các khối */
            for (uint32_t l = 0; l < topo.num_links; l++) {
                /* Bỏ qua các link quản lý interface, chỉ giữ lại đường dây truyền dữ liệu (DATA_LINK) */
                uint32_t ltype = links[l].flags & MEDIA_LNK_FL_LINK_TYPE;
                if (ltype != MEDIA_LNK_FL_DATA_LINK)
                    continue;

                /* Từ ID của Pad nguồn & Pad đích -> tra ra struct Pad -> tra ngược ra tên Entity */
                const struct media_v2_pad *spad = find_pad_by_id(pads, topo.num_pads, links[l].source_id);
                const struct media_v2_pad *dpad = find_pad_by_id(pads, topo.num_pads, links[l].sink_id);
                const struct media_v2_entity *sent = spad ? find_entity_by_id(ents, topo.num_entities, spad->entity_id) : NULL;
                const struct media_v2_entity *dent = dpad ? find_entity_by_id(ents, topo.num_entities, dpad->entity_id) : NULL;

                /* In sơ đồ nối dây: ví dụ "ov5647 10-0036":pad0 (SRC) --> "unicam-image":pad0 (SINK) */
                printf("      MC Data Link : \"%s\":pad%u (SRC) --> \"%s\":pad%u (SINK) [%s%s]\n",
                       sent ? sent->name : "?", spad ? spad->index : 0,
                       dent ? dent->name : "?", dpad ? dpad->index : 0,
                       (links[l].flags & MEDIA_LNK_FL_ENABLED) ? "ENABLED" : "DISABLED",
                       (links[l].flags & MEDIA_LNK_FL_IMMUTABLE) ? ", IMMUTABLE" : "");
            }
        }
    }

    /* Dọn dẹp sạch bộ nhớ Heap và đóng file descriptor trước khi rời hàm */
    free(ents);
    free(pads);
    free(links);
    close(fd);
    printf("\n");
}

/**
 * @brief  Quét toàn bộ các bộ điều khiển `/dev/media0` .. `/dev/media7` trên bo mạch.
 *
 * @note   Trên Raspberry Pi 3B+, thứ tự số `/dev/media0..3` giữa `unicam`, `bcm2835-isp`
 *         và `bcm2835-codec` có thể thay đổi giữa các lần boot tùy module nào probe xong
 *         trước — do đó luôn phải quét toàn dải và nhận diện qua trường `mdi.driver`.
 */
static void scan_media_controllers(void)
{
    printf("==============================================================================\n");
    printf(" [PART 2] MEDIA CONTROLLER TOPOLOGY (/dev/media0 .. /dev/media7)\n");
    printf("==============================================================================\n");

    for (int i = 0; i <= 7; i++) {
        char path[32];
        snprintf(path, sizeof(path), "/dev/media%d", i);
        inspect_single_media_dev(path);
    }
}

/**
 * @brief  Điểm vào chính (Entry point) của công cụ chẩn đoán `v4l2_inspector`.
 * @return Luôn trả về `0` (EXIT_SUCCESS) sau khi hoàn tất báo cáo.
 */
int main(void)
{
    scan_v4l2_video_nodes();   /* Phần 1: Quét và phân loại toàn bộ /dev/video* */
    scan_media_controllers();  /* Phần 2: Giải phẫu đồ thị kết nối /dev/media*  */
    return 0;
}
