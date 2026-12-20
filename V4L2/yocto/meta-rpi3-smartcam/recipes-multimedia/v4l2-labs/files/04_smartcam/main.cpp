/**
 * @file    main.cpp
 * @brief   Nhạc trưởng điều phối dịch vụ `RPi3-SmartCam` (Công đoạn 7 — Modular C++17 Daemon).
 * @author  RPi3-SmartCam Project (Stage 7 Modular Architecture)
 *
 * @details
 * Sau khi tách 4 tính năng chuyên biệt ra từng cặp `.hpp / .cpp` riêng, file `main.cpp` chỉ còn
 * làm đúng nhiệm vụ của một **Ông Nhạc Trưởng (Orchestrator)** cực kỳ sáng sủa, dễ đọc:
 *   1. Bắt tín hiệu hệ điều hành (`SIGINT` từ Ctrl+C và `SIGTERM` từ `systemd`) để tắt máy an toàn.
 *   2. Đọc tham số dòng lệnh (`--host`, `--port`, `--event-dir`, `--thresh`, `--post-sec`...).
 *   3. Khởi tạo 4 khối lắp ghép:
 *        - `DualCameraCapture` : Thu cặp ảnh `1280x720` + `320x240` từ ISP ở 30 FPS kèm `3A`.
 *        - `H264StreamEngine`  : Nén cứng `/dev/video11` 1 lần -> Phát Wi-Fi 24/7 + Trả gói H.264.
 *        - `MotionDetector`    : Quét luồng `320x240` phát hiện chuyển động (`< 0.3% CPU`).
 *        - `EventMp4Recorder`  : Giữ vòng đệm `Pre-Roll 2s` & tự động ghi clip `.mp4` khi có người.
 *   4. Chạy vòng lặp canh gác 24/7 và đóng sạch bảng mục lục `MOOV` trước khi thoát!
 */

#include "dual_camera_capture.hpp"
#include "event_mp4_recorder.hpp"
#include "h264_stream_engine.hpp"
#include "motion_detector.hpp"
#include "smartcam_types.hpp"

#include <csignal>              /* std::signal, sig_atomic_t, SIGINT, SIGTERM */
#include <cstdlib>              /* std::strtoul, std::strtof */
#include <getopt.h>             /* getopt_long phân tích cờ tham số chuẩn Linux */
#include <iomanip>              /* std::fixed, std::setprecision căn lề log */
#include <iostream>             /* std::cout, std::cerr */
#include <vector>               /* std::vector<EncodedH264Packet> */

#include <gst/gst.h>

/** @brief Cờ tín hiệu toàn cục an toàn bất đồng bộ (Async-signal-safe) điều khiển vòng lặp 24/7 */
static volatile sig_atomic_t g_keep_running = 1;

/**
 * @brief  Hàm xử lý tín hiệu POSIX khi người dùng bấm `Ctrl+C` hoặc `systemd` gọi `systemctl stop`.
 * @param[in] sig  Mã tín hiệu nhận được (`SIGINT` hoặc `SIGTERM`).
 */
static void onPosixSignal(int sig)
{
    (void)sig;
    g_keep_running = 0; /* Hạ cờ để vòng lặp chính thoát ra và đóng file .mp4 êm ái */
}

/**
 * @brief  In bảng hướng dẫn các tham số dòng lệnh của `smartcam_app`.
 * @param[in] prog  Tên file thực thi (`argv[0]`).
 */
static void printUsage(const char *prog)
{
    std::cout
        << "Usage: " << prog << " [OPTIONS]\n"
        << "  --host <IP>        Laptop IP receiving RTP/H.264 stream (default: 127.0.0.1)\n"
        << "  --port <PORT>      UDP destination port (default: 5000)\n"
        << "  --event-dir <DIR>  Folder to save motion .mp4 clips (default: /tmp/events)\n"
        << "  --bitrate <BPS>    HW H.264 bitrate in bps (default: 2500000)\n"
        << "  --thresh <PCT>     Motion area percentage threshold (default: 2.5)\n"
        << "  --post-sec <SEC>   Seconds to keep recording after motion stops (default: 8)\n"
        << "  --max-frames <N>   Stop after N frames (0 = run 24/7 forever, default: 0)\n"
        << "  --help             Show this help message\n";
}

/**
 * @brief  Phân tích tham số dòng lệnh nạp vào cấu trúc `SmartCamConfig`.
 * @return `0` nếu hợp lệ, `1` nếu người dùng gọi `--help`, `-1` nếu sai cú pháp.
 */
static int parseCliArgs(int argc, char **argv, smartcam::SmartCamConfig &cfg)
{
    static const struct option long_opts[] = {
        {"host",       required_argument, nullptr, 'H'},
        {"port",       required_argument, nullptr, 'p'},
        {"event-dir",  required_argument, nullptr, 'd'},
        {"bitrate",    required_argument, nullptr, 'b'},
        {"thresh",     required_argument, nullptr, 't'},
        {"post-sec",   required_argument, nullptr, 's'},
        {"max-frames", required_argument, nullptr, 'n'},
        {"help",       no_argument,       nullptr, 'h'},
        {nullptr,      0,                 nullptr,  0 }
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "H:p:d:b:t:s:n:h", long_opts, nullptr)) != -1) {
        switch (opt) {
        case 'H': cfg.host_ip           = optarg; break;
        case 'p': cfg.udp_port          = static_cast<uint16_t>(std::strtoul(optarg, nullptr, 10)); break;
        case 'd': cfg.event_dir         = optarg; break;
        case 'b': cfg.bitrate_bps       = static_cast<uint32_t>(std::strtoul(optarg, nullptr, 10)); break;
        case 't': cfg.motion_thresh_pct = std::strtof(optarg, nullptr); break;
        case 's': cfg.post_motion_sec   = static_cast<uint32_t>(std::strtoul(optarg, nullptr, 10)); break;
        case 'n': cfg.max_frames        = static_cast<uint32_t>(std::strtoul(optarg, nullptr, 10)); break;
        case 'h': printUsage(argv[0]); return 1;
        default:  printUsage(argv[0]); return -1;
        }
    }
    return 0;
}

/**
 * @brief  Điểm vào chính của dịch vụ Camera Thông Minh `RPi3-SmartCam`.
 */
int main(int argc, char **argv)
{
    /* 1. Đăng ký bắt tín hiệu dừng an toàn trước tiên */
    std::signal(SIGINT,  onPosixSignal);
    std::signal(SIGTERM, onPosixSignal);
    gst_init(&argc, &argv);

    /* 2. Đọc cấu hình vận hành từ tham số dòng lệnh */
    smartcam::SmartCamConfig cfg;
    const int cli_rc = parseCliArgs(argc, argv, cfg);
    if (cli_rc != 0)
        return (cli_rc > 0) ? 0 : 1;

    std::cout << "======================================================================\n"
              << " RPi3-SmartCam Daemon | Modular C++17 (ISP Dual-Stream + HW H.264)\n"
              << "  • Live RTP/UDP Target : " << cfg.host_ip << ":" << cfg.udp_port << "\n"
              << "  • Motion Event Folder : " << cfg.event_dir
              << " (thresh=" << cfg.motion_thresh_pct << "%, post=" << cfg.post_motion_sec << "s)\n"
              << "======================================================================\n";

    /* 3. Khởi tạo 4 Module tính năng độc lập */
    smartcam::H264StreamEngine streamer;
    if (!streamer.start(cfg))
        return 1;

    smartcam::DualCameraCapture camera;
    if (!camera.start())
        return 1;

    smartcam::MotionDetector   motion(cfg.pixel_delta, 30U);
    smartcam::EventMp4Recorder recorder(cfg.preroll_frames);
    std::vector<smartcam::EncodedH264Packet> encoded_batch;

    uint32_t frame_cnt       = 0;
    uint32_t event_id        = 0;
    uint32_t rec_frames_left = 0;
    const uint32_t max_clip_frames = cfg.max_clip_sec * 30U;

    std::cout << "[READY] Streaming 720p@30fps H.264 to " << cfg.host_ip << ":" << cfg.udp_port
              << " & watching 320x240 for motion...\n";

    /* 4. Vòng lặp thời gian thực 24/7 (30 nhịp / giây — mỗi nhịp ngân sách 33.3 ms) */
    while (g_keep_running) {
        smartcam::CapturedFramePair frame{};
        if (!camera.waitNextFrame(frame, 250))
            continue;

        frame_cnt++;

        /* Bước A: Đẩy ảnh lớn 1280x720 sang chip nén cứng /dev/video11 để phát Wi-Fi & lấy gói H.264 */
        (void)streamer.pushRawFrame(frame, frame_cnt);

        /* Bước B: Quét ảnh nhỏ 320x240 để tính % diện tích chuyển động (< 0.3% CPU) */
        float avg_y = 0.0f;
        const float motion_pct = motion.update(
            frame.lo_y_ptr, frame.lo_width, frame.lo_height, frame.lo_stride, avg_y);

        const int32_t exp_us = frame.exposure_us;
        const float   gain_x = frame.analogue_gain;

        /* Bước C: Trả ngay cặp vùng nhớ CMA về cho phần cứng ISP chụp khung tiếp theo! */
        if (cfg.max_frames == 0U || frame_cnt < cfg.max_frames)
            camera.releaseFrame(frame);

        /* Bước D: Hút các gói H.264 đã nén (~8 KB) nạp vào vòng đệm Pre-Roll 2s & Bộ ghi MP4 */
        streamer.pullEncodedPackets(encoded_batch);
        for (auto &pkt : encoded_batch)
            recorder.ingestPacket(std::move(pkt));

        /* Bước E: Máy trạng thái Kích hoạt / Duy trì / Đóng Clip sự kiện chuyển động */
        if (motion_pct >= cfg.motion_thresh_pct) {
            rec_frames_left = cfg.post_motion_sec * 30U; /* Reset đồng hồ đếm ngược mỗi khi còn người */
            if (!recorder.isRecording()) {
                event_id++;
                if (recorder.startClip(cfg.event_dir, event_id)) {
                    std::cout << "  [MOTION #" << event_id << " TRIGGERED] area=" << std::fixed
                              << std::setprecision(1) << motion_pct << "% | AvgY=" << avg_y
                              << " | 3A(Exp=" << exp_us << "us, Gain=" << std::setprecision(2) << gain_x
                              << "x) | Temp=" << std::setprecision(1) << smartcam::readSocTempCelsius()
                              << "C -> Recording (with 2s pre-roll): " << recorder.currentPath() << "\n";
                }
            }
        }

        if (recorder.isRecording()) {
            if (rec_frames_left > 0U)
                rec_frames_left--;

            /* Đóng file khi hết thời gian hậu kiểm (8s tĩnh lặng) hoặc chạm trần 30s/clip */
            if (rec_frames_left == 0U || recorder.writtenFrames() >= max_clip_frames) {
                const std::string saved_path  = recorder.currentPath();
                const uint32_t    saved_count = recorder.writtenFrames();
                recorder.closeClip();
                std::cout << "  [EVENT SAVED] " << saved_path << " (" << saved_count
                          << " frames = " << std::fixed << std::setprecision(1)
                          << (static_cast<float>(saved_count) / 30.0f) << "s, MOOV finalized)\n";
            }
        }

        /* Bước F: In nhịp tim sức khỏe định kỳ mỗi 5 giây (150 frames) lên systemd journald */
        if (frame_cnt % 150U == 0U) {
            std::cout << "[HEARTBEAT] frames=" << frame_cnt
                      << " | AvgY=" << std::fixed << std::setprecision(1) << avg_y
                      << " | motion=" << motion_pct << "%"
                      << " | 3A(Exp=" << exp_us << "us, Gain=" << std::setprecision(2) << gain_x << "x)"
                      << " | SoC=" << std::setprecision(1) << smartcam::readSocTempCelsius() << "C\n";
        }

        if (cfg.max_frames > 0U && frame_cnt >= cfg.max_frames)
            break;
    }

    /* 5. Dọn dẹp an toàn khi tắt dịch vụ: Chốt bảng mục lục MOOV và trả 100% CMA về cho Kernel */
    std::cout << "\n[SHUTDOWN] Signal received — finalizing MP4 MOOV & releasing CMA DMA-BUFs...\n";
    if (recorder.isRecording()) {
        const std::string last_clip = recorder.currentPath();
        recorder.closeClip();
        std::cout << "[SHUTDOWN] Safely finalized active clip: " << last_clip << "\n";
    }

    camera.stop();
    streamer.stop();
    std::cout << "[SHUTDOWN] Clean exit complete (0% memory leak).\n";
    return 0;
}
