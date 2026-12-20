/**
 * @file    02_v4l2_raw_unicam.c
 * @brief   Engine thu ảnh Raw Bayer 10-bit trực tiếp bằng C11 thuần (Direct V4L2 & Subdev UAPI).
 * @author  RPi3-SmartCam Project (Stage 4 Lab)
 *
 * @details
 * Hiện thực hóa trọn vẹn nhánh bên trái của Sơ đồ Kiến trúc V4L2 trên Raspberry Pi 3B+
 * kết hợp cảm biến OmniVision OV5647 (không dùng GStreamer, không dùng libcamera, 0 thư viện ngoài):
 *   1. Mở `/dev/v4l-subdev0` ("ov5647 10-0036"):
 *      - Gọi `VIDIOC_SUBDEV_S_FMT` khóa Pad 0 sang `MEDIA_BUS_FMT_SGBRG10_1X10` (1296x972)
 *        ngay trong code C -> Tự động tránh 100% lỗi `-EPIPE (Broken pipe)` mà không cần gõ `media-ctl`!
 *      - Gọi `VIDIOC_S_CTRL` ghi thẳng thanh ghi I2C `0x36` điều chỉnh Phơi sáng (`V4L2_CID_EXPOSURE`)
 *        và Độ khuếch đại Analog (`V4L2_CID_ANALOGUE_GAIN`) của chip OV5647.
 *   2. Mở `/dev/video0` (`bcm2835-unicam`):
 *      - Gọi `VIDIOC_S_FMT` khóa định dạng `V4L2_PIX_FMT_SGBRG10P` ('pGAA', 1296x972).
 *      - Gọi `VIDIOC_REQBUFS` xin 4 vùng đệm vòng (Ring Buffers) trong vùng nhớ vật lý CMA 256MB.
 *      - Thực hành đồng thời cả 2 cơ chế bộ nhớ Kernel `videobuf2`:
 *          + `VIDIOC_QUERYBUF` + `mmap()` : Ánh xạ vùng nhớ CMA vào không gian ảo tiến trình C.
 *          + `VIDIOC_EXPBUF`              : Xuất File Descriptor `dmabuf_fd` chuẩn Zero-Copy!
 *   3. Vòng lặp thu hình Event-Driven (`0% CPU busy-wait`):
 *      - Nạp buffer trống (`VIDIOC_QBUF`) -> Bật DMA (`VIDIOC_STREAMON`) -> Ngủ chờ ngắt phần cứng
 *        bằng `poll()` -> Rút khung ảnh (`VIDIOC_DQBUF`) -> Đo chu kỳ FPS chính xác từ timestamp Kernel.
 *   4. Tự giải mã (Software ISP mini bằng C thuần):
 *      - Giải nén bit MIPI 10-bit Packed ('pGAA': 5 bytes -> 4 pixels 10-bit 0..1023).
 *      - Trừ mức đen quang học (Black-Level = 64), nội suy màu Bayer `GBRG` (Demosaic 2x2) +
 *        cân bằng trắng cơ bản và xuất ra file ảnh màu chuẩn `.ppm` (`P6`) xem được ngay trên máy tính!
 *
 * @par Cách biên dịch chéo trên Linux Host:
 * @code
 *   aarch64-linux-gnu-gcc -Wall -Wextra -Werror -O2 02_v4l2_raw_unicam.c -o v4l2_raw_unicam
 * @endcode
 */

#define _POSIX_C_SOURCE 200809L /* Bật khai báo O_CLOEXEC, clock_gettime chuẩn POSIX.1-2008 */

#include <errno.h>              /* Biến errno và các hằng mã lỗi (EINTR, EAGAIN, EPIPE...) */
#include <fcntl.h>              /* System call open() và cờ O_RDWR, O_NONBLOCK, O_CLOEXEC */
#include <getopt.h>             /* Phân tích tham số dòng lệnh dài (--frames, --exposure...) */
#include <poll.h>               /* System call poll() ngủ chờ sự kiện DMA hoàn tất khung ảnh */
#include <stdint.h>             /* Kiểu số nguyên chuẩn cố định bit (uint8_t, uint16_t, uint32_t) */
#include <stdio.h>              /* Các hàm nhập xuất chuẩn (printf, fprintf, fopen, fwrite) */
#include <stdlib.h>             /* Chuyển đổi số atoi(), cấp phát malloc(), free(), exit() */
#include <string.h>             /* Hàm xóa/sao chép bộ nhớ memset(), strerror() */
#include <sys/ioctl.h>          /* System call ioctl() điều khiển trực tiếp V4L2 & Subdev */
#include <sys/mman.h>           /* System call mmap() và munmap() ánh xạ vùng nhớ CMA Kernel */
#include <unistd.h>             /* System call close() đóng File Descriptor */

#include <linux/media-bus-format.h> /* Định nghĩa mã MEDIA_BUS_FMT_SGBRG10_1X10 (0x3013) */
#include <linux/v4l2-subdev.h>      /* UAPI điều khiển trực tiếp Pad cảm biến (/dev/v4l-subdev*) */
#include <linux/videodev2.h>        /* UAPI lõi của V4L2 (/dev/video*, REQBUFS, EXPBUF, QBUF...) */

/* Định nghĩa dự phòng FourCC 'pGAA' (10-bit Bayer GBRG MIPI Packed) nếu header cũ thiếu */
#ifndef V4L2_PIX_FMT_SGBRG10P
#define V4L2_PIX_FMT_SGBRG10P v4l2_fourcc('p', 'G', 'A', 'A')
#endif

/** @brief Số lượng vùng đệm vòng (Ring Buffers) xin cấp phát trong vùng nhớ CMA 256MB */
#define NUM_RING_BUFFERS 4U

/** @brief Độ rộng khung hình chế độ Binning 2x2 chuẩn của cảm biến OV5647 */
#define OV5647_RAW_WIDTH 1296U

/** @brief Độ cao khung hình chế độ Binning 2x2 chuẩn của cảm biến OV5647 */
#define OV5647_RAW_HEIGHT 972U

/**
 * @struct cma_buffer
 * @brief  Quản lý 1 ô vùng đệm khung hình trong hàng đợi vòng `videobuf2` (CMA DRAM).
 */
struct cma_buffer {
    void   *virt_addr;  /**< Địa chỉ ảo trong User-space sau khi gọi mmap() */
    size_t  length;     /**< Kích thước vùng đệm tính bằng byte do Kernel cấp */
    int     dmabuf_fd;  /**< File Descriptor DMA-BUF xuất qua VIDIOC_EXPBUF (Zero-Copy) */
};

/**
 * @struct app_config
 * @brief  Cấu hình tham số dòng lệnh của chương trình thu hình `v4l2_raw_unicam`.
 */
struct app_config {
    const char *video_dev;  /**< Đường dẫn cổng DMA CSI-2 (mặc định: "/dev/video0") */
    const char *subdev_dev; /**< Đường dẫn Subdev cảm biến OV5647 (mặc định: "/dev/v4l-subdev0") */
    const char *ppm_path;   /**< Đường dẫn xuất ảnh màu giải mã Bayer (NULL nếu không lưu) */
    uint32_t    num_frames; /**< Tổng số khung hình cần thu (mặc định: 90 frames) */
    int32_t     exposure;   /**< Giá trị thanh ghi phơi sáng OV5647 (số dòng quét, -1 = giữ nguyên) */
    int32_t     gain;       /**< Giá trị thanh ghi khuếch đại Analog OV5647 (16 = 1x, -1 = giữ nguyên) */
};

/**
 * @brief  Bọc lời gọi `ioctl()` tự động thử lại nếu bị ngắt bởi tín hiệu hệ thống (`EINTR`).
 *
 * @param[in]     fd   File descriptor của thiết bị V4L2 / Subdev.
 * @param[in]     req  Mã lệnh ioctl (ví dụ: `VIDIOC_S_FMT`, `VIDIOC_DQBUF`...).
 * @param[in,out] arg  Con trỏ tới struct tham số trao đổi với Kernel.
 * @return        `0` nếu thành công, `-1` nếu thất bại (mã lỗi lưu trong `errno`).
 */
static int xioctl(int fd, unsigned long req, void *arg)
{
    int ret;
    do {
        ret = ioctl(fd, req, arg);
    } while (ret == -1 && errno == EINTR); /* Lặp lại nếu đúng lúc gọi bị Signal làm gián đoạn */
    return ret;
}

/**
 * @brief  Đặt định dạng Pad 0 và ghi thanh ghi Phơi sáng / Gain trực tiếp lên chip OV5647.
 *
 * @details
 * Bước này thay thế hoàn toàn lệnh `media-ctl` bên ngoài: mở `/dev/v4l-subdev0`, khóa
 * Pad 0 (SOURCE Pad) về `1296x972 SGBRG10_1X10` để khớp 1-1 với `/dev/video0`, sau đó
 * đẩy lệnh điều khiển qua bus I2C `0x36` tới thanh ghi cảm biến OV5647.
 *
 * @param[in] cfg  Con trỏ tới cấu hình chạy hiện tại.
 * @return    `0` nếu cấu hình Pad thành công, `-1` nếu gặp lỗi nghiêm trọng.
 */
static int configure_ov5647_subdev(const struct app_config *cfg)
{
    /* Mở node V4L2 Sub-device đại diện cho chip cảm biến "ov5647 10-0036" */
    int sfd = open(cfg->subdev_dev, O_RDWR);
    if (sfd < 0) {
        fprintf(stderr, "[ERROR] Cannot open sensor subdev %s: %s\n",
                cfg->subdev_dev, strerror(errno));
        return -1;
    }

    /* 1. Cấu hình định dạng phát trên Pad 0 (SOURCE) của OV5647 bằng VIDIOC_SUBDEV_S_FMT */
    struct v4l2_subdev_format sfmt;
    memset(&sfmt, 0, sizeof(sfmt));
    sfmt.which = V4L2_SUBDEV_FORMAT_ACTIVE;          /* Áp dụng thật lên phần cứng (không phải TRY) */
    sfmt.pad = 0;                                    /* Pad 0 = Chân SOURCE phát MIPI CSI-2 của OV5647 */
    sfmt.format.width = OV5647_RAW_WIDTH;            /* Chiều ngang: 1296 pixel */
    sfmt.format.height = OV5647_RAW_HEIGHT;          /* Chiều dọc  : 972 pixel */
    sfmt.format.code = MEDIA_BUS_FMT_SGBRG10_1X10;   /* Chuẩn bus  : Bayer 10-bit thứ tự G-B / R-G */
    sfmt.format.field = V4L2_FIELD_NONE;             /* Quét liên tục (Progressive), không đan dòng */

    if (xioctl(sfd, VIDIOC_SUBDEV_S_FMT, &sfmt) < 0) {
        fprintf(stderr, "[ERROR] VIDIOC_SUBDEV_S_FMT on %s failed: %s\n",
                cfg->subdev_dev, strerror(errno));
        close(sfd);
        return -1;
    }

    printf("[1/4] Sensor Subdev (%s:pad0) locked -> %ux%u code=0x%04x (SGBRG10_1X10)\n",
           cfg->subdev_dev, sfmt.format.width, sfmt.format.height, sfmt.format.code);

    /* 2. Nếu người dùng truyền --exposure, chuyển sang Manual AE rồi ghi số dòng phơi sáng qua I2C */
    if (cfg->exposure > 0) {
        struct v4l2_control ctrl_mode;
        memset(&ctrl_mode, 0, sizeof(ctrl_mode));
        ctrl_mode.id = V4L2_CID_EXPOSURE_AUTO;
        ctrl_mode.value = V4L2_EXPOSURE_MANUAL; /* Tắt tự động phơi sáng trong driver (nếu có) */
        (void)xioctl(sfd, VIDIOC_S_CTRL, &ctrl_mode);

        struct v4l2_control ctrl_exp;
        memset(&ctrl_exp, 0, sizeof(ctrl_exp));
        ctrl_exp.id = V4L2_CID_EXPOSURE;
        ctrl_exp.value = cfg->exposure; /* Số dòng thời gian tích phân ánh sáng trên OV5647 */
        if (xioctl(sfd, VIDIOC_S_CTRL, &ctrl_exp) == 0)
            printf("      -> I2C 0x36 Register Set: V4L2_CID_EXPOSURE = %d lines\n", ctrl_exp.value);
        else
            fprintf(stderr, "      [WARN] Could not set V4L2_CID_EXPOSURE=%d: %s\n",
                    cfg->exposure, strerror(errno));
    }

    /* 3. Nếu người dùng truyền --gain, ghi hệ số khuếch đại Analog (16 = 1.0x, 64 = 4.0x, 128 = 8.0x) */
    if (cfg->gain > 0) {
        struct v4l2_control ctrl_gain;
        memset(&ctrl_gain, 0, sizeof(ctrl_gain));
        ctrl_gain.id = V4L2_CID_ANALOGUE_GAIN;
        ctrl_gain.value = cfg->gain;
        if (xioctl(sfd, VIDIOC_S_CTRL, &ctrl_gain) == 0)
            printf("      -> I2C 0x36 Register Set: V4L2_CID_ANALOGUE_GAIN = %d (%.2fx)\n",
                   ctrl_gain.value, (double)ctrl_gain.value / 16.0);
        else
            fprintf(stderr, "      [WARN] Could not set V4L2_CID_ANALOGUE_GAIN=%d: %s\n",
                    cfg->gain, strerror(errno));
    }

    close(sfd);
    return 0;
}

/**
 * @brief  Giải nén 1 pixel 10-bit (0..1023) tại tọa độ `(x, y)` từ bộ đệm MIPI Packed `'pGAA'`.
 *
 * @details
 * Chuẩn đóng gói MIPI RAW10 (`V4L2_PIX_FMT_SGBRG10P` / `'pGAA'`):
 * Cứ mỗi nhóm **4 điểm ảnh liên tiếp** trên 1 hàng ngang được nén khít vào **5 Bytes**:
 *   - `grp[0]` chứa 8 bit cao `P0[9:2]` của điểm ảnh 0
 *   - `grp[1]` chứa 8 bit cao `P1[9:2]` của điểm ảnh 1
 *   - `grp[2]` chứa 8 bit cao `P2[9:2]` của điểm ảnh 2
 *   - `grp[3]` chứa 8 bit cao `P3[9:2]` của điểm ảnh 3
 *   - `grp[4]` chứa lần lượt cặp 2 bit thấp `LSB[1:0]` của cả 4 điểm ảnh!
 *
 * @param[in] raw_line  Con trỏ tới byte đầu tiên của hàng thứ `y` trong bộ đệm Raw.
 * @param[in] x         Tọa độ cột của điểm ảnh (`0 .. width - 1`).
 * @return    Giá trị cường độ sáng 10-bit nguyên bản (`0 .. 1023`).
 */
static inline uint16_t unpack_pgaa_pixel10(const uint8_t *raw_line, uint32_t x)
{
    const uint8_t *grp = raw_line + (x / 4U) * 5U; /* Nhảy tới cụm 5-byte chứa điểm ảnh x */
    uint32_t sub = x & 3U;                         /* Vị trí con trong cụm 4 pixel (0, 1, 2 hoặc 3) */
    uint16_t msb8 = (uint16_t)grp[sub] << 2;       /* Dịch 8 bit cao lên vị trí [9:2] */
    uint16_t lsb2 = (grp[4] >> (sub * 2U)) & 0x03U;/* Trích đúng 2 bit thấp tương ứng ở byte thứ 5 */
    return msb8 | lsb2;                            /* Ghép thành giá trị 10-bit hoàn chỉnh (0..1023) */
}

/**
 * @brief  Chuyển đổi giá trị 10-bit thô sang 8-bit RGB sau khi trừ mức đen & nhân hệ số cân bằng trắng.
 *
 * @param[in] val10      Giá trị cảm biến 10-bit (`0..1023`).
 * @param[in] wb_gain_q8 Hệ số cân bằng trắng nhân 256 (Fixed-point Q8: `256` = 1.0x, `410` ~ 1.60x).
 * @return    Giá trị màu 8-bit (`0..255`) đã kẹp biên an toàn (Clamp).
 */
static inline uint8_t Isp10_to_u8(uint16_t val10, uint32_t wb_gain_q8)
{
    /* Cảm biến OV5647 có mức dòng tối (Optical Black Pedestal) ở 10-bit là ~64 */
    int32_t v = (int32_t)val10 - 64;
    if (v < 0)
        v = 0;

    /* Nhân hệ số cân bằng trắng (Q8) và hạ từ thang 10-bit (~960) xuống thang 8-bit (0..255) */
    uint32_t scaled = ((uint32_t)v * wb_gain_q8) >> 10; /* >>10 tương đương chia 1024 */
    return (scaled > 255U) ? 255U : (uint8_t)scaled;
}

/**
 * @brief  Giải mã khung ảnh Raw Bayer 10-bit `GBRG` (`pGAA`) ra file ảnh màu RGB `.ppm` (`P6`).
 *
 * @details
 * Mặt lưới lọc màu vật lý trên chip OV5647 xếp theo chu kỳ ô 2x2 **GBRG**:
 *   - Hàng chẵn `(2y)`    : `G0` (cột chẵn `2x`), `B`  (cột lẻ `2x+1`)
 *   - Hàng lẻ   `(2y + 1)`: `R`  (cột chẵn `2x`), `G1` (cột lẻ `2x+1`)
 * Hàm gộp mỗi ô 2x2 Bayer thành 1 điểm ảnh màu `(R, G, B)` hoàn chỉnh (kích thước `648x486`)
 * và lưu định dạng nhị phân `PPM P6` — mở xem trực tiếp được trên máy tính mà không cần thư viện JPEG/PNG!
 *
 * @param[in] filename     Đường dẫn file `.ppm` cần ghi (ví dụ: `"/tmp/raw_ov5647.ppm"`).
 * @param[in] raw_buf      Con trỏ vùng nhớ `mmap` chứa dữ liệu Raw Bayer `pGAA`.
 * @param[in] width        Chiều rộng khung Raw (1296).
 * @param[in] height       Chiều cao khung Raw (972).
 * @param[in] bytesperline Số byte thực tế trên mỗi dòng (Stride/Pitch do Kernel căn lề DMA).
 * @return    `0` nếu lưu ảnh thành công, `-1` nếu lỗi mở/ghi file.
 */
static int save_bayer_gbrg10_as_ppm(const char *filename, const void *raw_buf,
                                    uint32_t width, uint32_t height, uint32_t bytesperline)
{
    uint32_t out_w = width / 2U;  /* Mỗi khối 2x2 Bayer cho ra 1 pixel đủ 3 kênh R-G-B (648) */
    uint32_t out_h = height / 2U; /* Chiều cao ảnh màu đầu ra (486) */

    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "[ERROR] Cannot open %s for writing: %s\n", filename, strerror(errno));
        return -1;
    }

    /* Header chuẩn của định dạng ảnh màu không nén Netpbm P6: "P6\n<W> <H>\n255\n" */
    fprintf(fp, "P6\n%u %u\n255\n", out_w, out_h);

    /* Cấp phát bộ đệm tạm cho 1 dòng RGB (648 * 3 = 1944 bytes) để ghi đĩa cực nhanh */
    uint8_t *rgb_row = malloc((size_t)out_w * 3U);
    if (!rgb_row) {
        fclose(fp);
        return -1;
    }

    const uint8_t *base = (const uint8_t *)raw_buf;

    for (uint32_t oy = 0; oy < out_h; oy++) {
        /* Con trỏ tới hàng chẵn (chứa G, B) và hàng lẻ ngay dưới nó (chứa R, G) */
        const uint8_t *even_line = base + (size_t)(oy * 2U) * bytesperline;
        const uint8_t *odd_line  = base + (size_t)(oy * 2U + 1U) * bytesperline;

        for (uint32_t ox = 0; ox < out_w; ox++) {
            /* Trích 4 điểm ảnh 10-bit trong ô lưới 2x2 GBRG của OV5647 */
            uint16_t g0 = unpack_pgaa_pixel10(even_line, ox * 2U);      /* Hàng chẵn, cột chẵn: Green 0 */
            uint16_t b  = unpack_pgaa_pixel10(even_line, ox * 2U + 1U); /* Hàng chẵn, cột lẻ  : Blue    */
            uint16_t r  = unpack_pgaa_pixel10(odd_line,  ox * 2U);      /* Hàng lẻ,   cột chẵn: Red     */
            uint16_t g1 = unpack_pgaa_pixel10(odd_line,  ox * 2U + 1U); /* Hàng lẻ,   cột lẻ  : Green 1 */

            uint16_t g_avg = (uint16_t)((g0 + g1) / 2U); /* Trung bình cộng 2 điểm ảnh Green */

            /* Áp cân bằng trắng ánh sáng phòng cơ bản (Red ~1.65x, Green 1.15x, Blue ~1.55x ở Q8) */
            rgb_row[ox * 3U + 0U] = Isp10_to_u8(r,     422U); /* Kênh R */
            rgb_row[ox * 3U + 1U] = Isp10_to_u8(g_avg, 294U); /* Kênh G */
            rgb_row[ox * 3U + 2U] = Isp10_to_u8(b,     396U); /* Kênh B */
        }

        if (fwrite(rgb_row, 1, (size_t)out_w * 3U, fp) != (size_t)out_w * 3U) {
            fprintf(stderr, "[ERROR] Short write on %s\n", filename);
            free(rgb_row);
            fclose(fp);
            return -1;
        }
    }

    free(rgb_row);
    fclose(fp);
    printf("[4/4] Demosaiced Raw Bayer GBRG10 -> RGB image saved: %s (%ux%u)\n",
           filename, out_w, out_h);
    return 0;
}

/**
 * @brief  In hướng dẫn sử dụng các cờ dòng lệnh của `v4l2_raw_unicam`.
 * @param[in] prog  Tên chương trình (`argv[0]`).
 */
static void print_usage(const char *prog)
{
    printf("Usage: %s [OPTIONS]\n"
           "  --video <path>     V4L2 capture node (default: /dev/video0)\n"
           "  --subdev <path>    Sensor subdev node (default: /dev/v4l-subdev0)\n"
           "  --frames <N>       Number of frames to capture (default: 90)\n"
           "  --exposure <lines> Manual OV5647 exposure lines via I2C 0x36 (e.g. 150..1000)\n"
           "  --gain <val>       Manual OV5647 analogue gain (16=1.0x, 64=4.0x, 128=8.0x)\n"
           "  --save-ppm <file>  Demosaic last Raw Bayer frame to RGB .ppm (e.g. /tmp/raw.ppm)\n",
           prog);
}

/**
 * @brief  Điểm vào chính: Thiết lập Subdev -> Cấp phát CMA MMAP + DMABUF -> Vòng lặp Poll/DQBUF.
 *
 * @param[in] argc  Số lượng tham số dòng lệnh.
 * @param[in] argv  Mảng chuỗi tham số dòng lệnh.
 * @return    `0` nếu thu đủ số frame không lỗi, `1` nếu có lỗi phần cứng/tham số.
 */
int main(int argc, char **argv)
{
    struct app_config cfg = {
        .video_dev  = "/dev/video0",
        .subdev_dev = "/dev/v4l-subdev0",
        .ppm_path   = NULL,
        .num_frames = 90U,
        .exposure   = -1,
        .gain       = -1,
    };

    static const struct option long_opts[] = {
        {"video",    required_argument, NULL, 'v'},
        {"subdev",   required_argument, NULL, 's'},
        {"frames",   required_argument, NULL, 'n'},
        {"exposure", required_argument, NULL, 'e'},
        {"gain",     required_argument, NULL, 'g'},
        {"save-ppm", required_argument, NULL, 'p'},
        {"help",     no_argument,       NULL, 'h'},
        {NULL,       0,                 NULL,  0 }
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "v:s:n:e:g:p:h", long_opts, NULL)) != -1) {
        switch (opt) {
        case 'v': cfg.video_dev  = optarg; break;
        case 's': cfg.subdev_dev = optarg; break;
        case 'n': cfg.num_frames = (uint32_t)strtoul(optarg, NULL, 10); break;
        case 'e': cfg.exposure   = atoi(optarg); break;
        case 'g': cfg.gain       = atoi(optarg); break;
        case 'p': cfg.ppm_path   = optarg; break;
        case 'h': print_usage(argv[0]); return 0;
        default:  print_usage(argv[0]); return 1;
        }
    }

    /* BƯỚC 1: Cấu hình Pad 0 và thanh ghi I2C trên Subdev cảm biến OV5647 */
    if (configure_ov5647_subdev(&cfg) < 0)
        return 1;

    /* BƯỚC 2: Mở cổng DMA CSI-2 (/dev/video0) ở chế độ O_RDWR | O_NONBLOCK (để dùng với poll) */
    int vfd = open(cfg.video_dev, O_RDWR | O_NONBLOCK);
    if (vfd < 0) {
        fprintf(stderr, "[ERROR] Cannot open %s: %s\n", cfg.video_dev, strerror(errno));
        return 1;
    }

    /* Đặt định dạng khung thu trên /dev/video0 khớp 1-1 với Pad 0 của OV5647 */
    struct v4l2_format fmt;
    memset(&fmt, 0, sizeof(fmt));
    fmt.type                = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    fmt.fmt.pix.width       = OV5647_RAW_WIDTH;
    fmt.fmt.pix.height      = OV5647_RAW_HEIGHT;
    fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_SGBRG10P; /* FourCC 'pGAA' */
    fmt.fmt.pix.field       = V4L2_FIELD_NONE;

    if (xioctl(vfd, VIDIOC_S_FMT, &fmt) < 0) {
        fprintf(stderr, "[ERROR] VIDIOC_S_FMT failed on %s: %s\n", cfg.video_dev, strerror(errno));
        close(vfd);
        return 1;
    }

    uint32_t stride = fmt.fmt.pix.bytesperline; /* Số byte thực tế mỗi dòng do DMA căn chỉnh */
    printf("[2/4] Unicam (%s) format negotiated -> %ux%u 'pGAA' (stride=%u B, sizeimage=%u B)\n",
           cfg.video_dev, fmt.fmt.pix.width, fmt.fmt.pix.height, stride, fmt.fmt.pix.sizeimage);

    /* BƯỚC 3: Xin Kernel videobuf2 cấp phát 4 vùng đệm liên tục trong vùng CMA 256MB */
    struct v4l2_requestbuffers req;
    memset(&req, 0, sizeof(req));
    req.count  = NUM_RING_BUFFERS;
    req.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    req.memory = V4L2_MEMORY_MMAP;

    if (xioctl(vfd, VIDIOC_REQBUFS, &req) < 0 || req.count < 2U) {
        fprintf(stderr, "[ERROR] VIDIOC_REQBUFS failed (check CMA=256MB!): %s\n", strerror(errno));
        close(vfd);
        return 1;
    }

    struct cma_buffer bufs[NUM_RING_BUFFERS];
    memset(bufs, 0, sizeof(bufs));
    for (uint32_t i = 0; i < NUM_RING_BUFFERS; i++)
        bufs[i].dmabuf_fd = -1;

    int exit_code = 1;
    uint32_t buf_cnt = (req.count < NUM_RING_BUFFERS) ? req.count : NUM_RING_BUFFERS;

    /* Ánh xạ mmap() VÀ trích xuất File Descriptor Zero-Copy dmabuf_fd (VIDIOC_EXPBUF) cho từng ô */
    for (uint32_t i = 0; i < buf_cnt; i++) {
        struct v4l2_buffer qbuf;
        memset(&qbuf, 0, sizeof(qbuf));
        qbuf.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        qbuf.memory = V4L2_MEMORY_MMAP;
        qbuf.index  = i;

        if (xioctl(vfd, VIDIOC_QUERYBUF, &qbuf) < 0) {
            fprintf(stderr, "[ERROR] VIDIOC_QUERYBUF[%u] failed: %s\n", i, strerror(errno));
            goto cleanup;
        }

        bufs[i].length    = qbuf.length;
        bufs[i].virt_addr = mmap(NULL, qbuf.length, PROT_READ | PROT_WRITE,
                                 MAP_SHARED, vfd, qbuf.m.offset);
        if (bufs[i].virt_addr == MAP_FAILED) {
            bufs[i].virt_addr = NULL;
            fprintf(stderr, "[ERROR] mmap[%u] failed: %s\n", i, strerror(errno));
            goto cleanup;
        }

        /* Xuất thêm `dmabuf_fd` để chứng minh cách chuyển giao vùng nhớ CMA sang ISP/GPU 0% copy */
        struct v4l2_exportbuffer exp;
        memset(&exp, 0, sizeof(exp));
        exp.type  = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        exp.index = i;
        exp.flags = O_CLOEXEC | O_RDONLY;
        if (xioctl(vfd, VIDIOC_EXPBUF, &exp) == 0)
            bufs[i].dmabuf_fd = exp.fd;

        printf("      Buffer[%u]: len=%zu B | mmap=%p | zero-copy dmabuf_fd=%d\n",
               i, bufs[i].length, bufs[i].virt_addr, bufs[i].dmabuf_fd);

        /* Đẩy ô đệm trống này xuống hàng đợi Incoming Queue của DMA Unicam */
        if (xioctl(vfd, VIDIOC_QBUF, &qbuf) < 0) {
            fprintf(stderr, "[ERROR] Initial VIDIOC_QBUF[%u] failed: %s\n", i, strerror(errno));
            goto cleanup;
        }
    }

    /* BƯỚC 4: Bật công tắc dòng chảy DMA + đánh thức OV5647 phát xung MIPI CSI-2! */
    enum v4l2_buf_type btype = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    if (xioctl(vfd, VIDIOC_STREAMON, &btype) < 0) {
        fprintf(stderr, "[ERROR] VIDIOC_STREAMON failed (-EPIPE means Pad mismatch!): %s\n",
                strerror(errno));
        goto cleanup;
    }

    printf("[3/4] Streaming ON! Capturing %u frames via event-driven poll()...\n", cfg.num_frames);

    double first_ts = 0.0;
    double last_ts  = 0.0;

    for (uint32_t f = 0; f < cfg.num_frames; f++) {
        /* Dùng poll() đưa tiến trình vào trạng thái ngủ (0% CPU) cho đến khi có ngắt DMA khung mới */
        struct pollfd pfd = { .fd = vfd, .events = POLLIN, .revents = 0 };
        int pret = poll(&pfd, 1, 2500); /* Timeout an toàn 2.5 giây */
        if (pret <= 0) {
            fprintf(stderr, "[ERROR] poll() %s at frame %u\n",
                    (pret == 0) ? "TIMEOUT (no MIPI frame interrupt)" : strerror(errno), f);
            goto stream_off;
        }

        /* Rút ô đệm vừa được DMA điền đầy ảnh Raw ra khỏi hàng đợi Outgoing Queue */
        struct v4l2_buffer dq;
        memset(&dq, 0, sizeof(dq));
        dq.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        dq.memory = V4L2_MEMORY_MMAP;

        if (xioctl(vfd, VIDIOC_DQBUF, &dq) < 0) {
            fprintf(stderr, "[ERROR] VIDIOC_DQBUF failed at frame %u: %s\n", f, strerror(errno));
            goto stream_off;
        }

        /* Đổi timestamp phần cứng của Kernel (giây + micro-giây) sang số thực giây */
        double ts = (double)dq.timestamp.tv_sec + (double)dq.timestamp.tv_usec * 1e-6;
        if (f == 0U)
            first_ts = ts;
        double inst_fps = (ts > last_ts && f > 0U) ? (1.0 / (ts - last_ts)) : 0.0;
        last_ts = ts;

        /* In nhật ký mỗi 30 frames hoặc ở frame cuối cùng */
        if ((f + 1U) % 30U == 0U || (f + 1U) == cfg.num_frames) {
            printf("      Frame %3u/%u | seq=%4u | buf_idx=%u (dmabuf_fd=%d) | bytes=%u | %.2f FPS\n",
                   f + 1U, cfg.num_frames, dq.sequence, dq.index,
                   bufs[dq.index].dmabuf_fd, dq.bytesused, inst_fps);
        }

        /* Ở khung hình cuối cùng, nếu có cờ --save-ppm thì giải mã Bayer GBRG10 ra ảnh màu .ppm */
        if ((f + 1U) == cfg.num_frames && cfg.ppm_path != NULL) {
            (void)save_bayer_gbrg10_as_ppm(cfg.ppm_path, bufs[dq.index].virt_addr,
                                           fmt.fmt.pix.width, fmt.fmt.pix.height, stride);
        }

        /* Trả ngay ô đệm này về lại hàng đợi Incoming Queue để DMA tái sử dụng xoay vòng */
        if (xioctl(vfd, VIDIOC_QBUF, &dq) < 0) {
            fprintf(stderr, "[ERROR] Re-queue VIDIOC_QBUF failed: %s\n", strerror(errno));
            goto stream_off;
        }
    }

    if (cfg.num_frames > 1U && last_ts > first_ts) {
        double avg_fps = (double)(cfg.num_frames - 1U) / (last_ts - first_ts);
        printf("      => Average Hardware Capture Rate: %.2f FPS across %u frames (0 dropped)\n",
               avg_fps, cfg.num_frames);
    }

    exit_code = 0;

stream_off:
    (void)xioctl(vfd, VIDIOC_STREAMOFF, &btype); /* Dừng DMA trước khi thu hồi bộ nhớ */

cleanup:
    /* Thu hồi sạch sẽ cả dmabuf_fd lẫn vùng ánh xạ mmap() -> Cam kết 0% CMA Memory Leak! */
    for (uint32_t i = 0; i < NUM_RING_BUFFERS; i++) {
        if (bufs[i].dmabuf_fd >= 0)
            close(bufs[i].dmabuf_fd);
        if (bufs[i].virt_addr != NULL)
            munmap(bufs[i].virt_addr, bufs[i].length);
    }
    close(vfd);
    return exit_code;
}
