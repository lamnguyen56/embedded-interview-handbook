/*
 * ============================================================================
 * RPi3-SmartCam — Stage 2 Tool: 01_v4l2_inspector.c
 * ============================================================================
 * Pure C11 Linux Kernel UAPI Diagnostic Tool (Zero external library deps!)
 * Replaces basic `v4l2-ctl --list-devices` & `media-ctl -p` using raw syscalls:
 *   1. Scans /dev/video0..35 via open() + ioctl(VIDIOC_QUERYCAP) + VIDIOC_ENUM_FMT
 *      (Demonstrates proper `cap.device_caps` vs `cap.capabilities` inspection)
 *   2. Scans /dev/media0..7 via ioctl(MEDIA_IOC_DEVICE_INFO) &
 *      ioctl(MEDIA_IOC_G_TOPOLOGY) to map Entities, Pads & MC Links!
 *
 * Compile:
 *   aarch64-linux-gnu-gcc -Wall -Wextra -Werror -O2 01_v4l2_inspector.c -o v4l2_inspector
 * ============================================================================
 */

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include <linux/media.h>
#include <linux/videodev2.h>

#ifndef V4L2_CAP_IO_MC
#define V4L2_CAP_IO_MC 0x20000000
#endif

static void fourcc_to_str(uint32_t pixfmt, char out[5])
{
    out[0] = (char)(pixfmt & 0xFF);
    out[1] = (char)((pixfmt >> 8) & 0xFF);
    out[2] = (char)((pixfmt >> 16) & 0xFF);
    out[3] = (char)((pixfmt >> 24) & 0xFF);
    out[4] = '\0';
}

static const char *classify_role(uint32_t dcaps)
{
    if (dcaps & (V4L2_CAP_VIDEO_M2M | V4L2_CAP_VIDEO_M2M_MPLANE))
        return "M2M-CODEC/ISP";
    if (dcaps & (V4L2_CAP_VIDEO_CAPTURE | V4L2_CAP_VIDEO_CAPTURE_MPLANE))
        return (dcaps & V4L2_CAP_IO_MC) ? "CSI-CAPTURE(MC)" : "VIDEO-CAPTURE";
    if (dcaps & (V4L2_CAP_VIDEO_OUTPUT | V4L2_CAP_VIDEO_OUTPUT_MPLANE))
        return "M2M-OUTPUT(IN)";
    if (dcaps & V4L2_CAP_META_CAPTURE)
        return "META-CAPTURE(3A/EMB)";
    if (dcaps & V4L2_CAP_META_OUTPUT)
        return "META-OUTPUT(CFG)";
    return "OTHER-V4L2";
}

static void print_sample_formats(int fd, uint32_t dcaps)
{
    uint32_t types[4];
    int ntypes = 0;

    if (dcaps & V4L2_CAP_VIDEO_CAPTURE)
        types[ntypes++] = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    if (dcaps & V4L2_CAP_VIDEO_CAPTURE_MPLANE)
        types[ntypes++] = V4L2_BUF_TYPE_VIDEO_CAPTURE_MPLANE;
    if (dcaps & V4L2_CAP_VIDEO_OUTPUT_MPLANE)
        types[ntypes++] = V4L2_BUF_TYPE_VIDEO_OUTPUT_MPLANE;
    if (dcaps & V4L2_CAP_META_CAPTURE)
        types[ntypes++] = V4L2_BUF_TYPE_META_CAPTURE;

    for (int t = 0; t < ntypes; t++) {
        struct v4l2_fmtdesc fmtd;
        int shown = 0;

        printf("      Formats (%s): ",
               (types[t] == V4L2_BUF_TYPE_VIDEO_OUTPUT_MPLANE) ? "IN " : "OUT");

        for (uint32_t idx = 0; idx < 64; idx++) {
            memset(&fmtd, 0, sizeof(fmtd));
            fmtd.index = idx;
            fmtd.type = types[t];
            if (ioctl(fd, VIDIOC_ENUM_FMT, &fmtd) < 0)
                break;
            if (shown < 6) {
                char fcc[5];
                fourcc_to_str(fmtd.pixelformat, fcc);
                printf("%s'%s'%s", (shown > 0) ? ", " : "", fcc,
                       (fmtd.flags & V4L2_FMT_FLAG_COMPRESSED) ? "[COMP]" : "");
            }
            shown++;
        }
        if (shown > 6)
            printf(" ... (+%d more)", shown - 6);
        else if (shown == 0)
            printf("(none)");
        printf("\n");
    }
}

static void scan_v4l2_video_nodes(void)
{
    int found = 0;

    printf("==============================================================================\n");
    printf(" [PART 1] V4L2 VIDEO DEVICE NODES (/dev/video0 .. /dev/video35)\n");
    printf("==============================================================================\n");

    for (int i = 0; i <= 35; i++) {
        char path[32];
        struct v4l2_capability cap;

        snprintf(path, sizeof(path), "/dev/video%d", i);
        int fd = open(path, O_RDONLY | O_NONBLOCK);
        if (fd < 0)
            continue;

        memset(&cap, 0, sizeof(cap));
        if (ioctl(fd, VIDIOC_QUERYCAP, &cap) == 0) {
            /*
             * Golden V4L2 Rule: cap.capabilities holds the physical hardware
             * union across ALL nodes of the driver, while cap.device_caps holds
             * the exact capability of THIS specific /dev/videoN file node!
             */
            uint32_t dcaps = (cap.capabilities & V4L2_CAP_DEVICE_CAPS)
                                 ? cap.device_caps
                                 : cap.capabilities;

            printf("  %-13s | %-20s | driver=%-15s | card=%s\n",
                   path, classify_role(dcaps),
                   (const char *)cap.driver, (const char *)cap.card);
            printf("      bus_info=%-23s | device_caps=0x%08x%s%s\n",
                   (const char *)cap.bus_info, dcaps,
                   (dcaps & V4L2_CAP_STREAMING) ? " [STREAMING]" : "",
                   (dcaps & V4L2_CAP_IO_MC) ? " [IO_MC]" : "");
            print_sample_formats(fd, dcaps);
            found++;
        }
        close(fd);
    }

    if (found == 0)
        printf("  [WARN] No /dev/video* nodes found! Check lsmod for unicam/isp/codec.\n");
    else
        printf("\n  => Total active /dev/video* endpoints discovered: %d\n\n", found);
}

static const struct media_v2_entity *find_entity_by_id(
    const struct media_v2_entity *ents, uint32_t num_ents, uint32_t id)
{
    for (uint32_t i = 0; i < num_ents; i++) {
        if (ents[i].id == id)
            return &ents[i];
    }
    return NULL;
}

static const struct media_v2_pad *find_pad_by_id(
    const struct media_v2_pad *pads, uint32_t num_pads, uint32_t id)
{
    for (uint32_t i = 0; i < num_pads; i++) {
        if (pads[i].id == id)
            return &pads[i];
    }
    return NULL;
}

static void inspect_single_media_dev(const char *path)
{
    int fd = open(path, O_RDONLY);
    if (fd < 0)
        return;

    struct media_device_info mdi;
    memset(&mdi, 0, sizeof(mdi));
    if (ioctl(fd, MEDIA_IOC_DEVICE_INFO, &mdi) < 0) {
        close(fd);
        return;
    }

    printf("  [%s] driver='%s' | model='%s' | bus='%s'\n",
           path, mdi.driver, mdi.model, mdi.bus_info);

    /* Pass 1: Query array counts with zeroed pointers */
    struct media_v2_topology topo;
    memset(&topo, 0, sizeof(topo));
    if (ioctl(fd, MEDIA_IOC_G_TOPOLOGY, &topo) < 0) {
        close(fd);
        return;
    }

    struct media_v2_entity *ents = calloc(topo.num_entities ? topo.num_entities : 1, sizeof(*ents));
    struct media_v2_pad *pads = calloc(topo.num_pads ? topo.num_pads : 1, sizeof(*pads));
    struct media_v2_link *links = calloc(topo.num_links ? topo.num_links : 1, sizeof(*links));

    if (ents && pads && links) {
        /* Pass 2: Populate full topology arrays */
        topo.ptr_entities = (__u64)(uintptr_t)ents;
        topo.ptr_pads = (__u64)(uintptr_t)pads;
        topo.ptr_links = (__u64)(uintptr_t)links;
        topo.num_interfaces = 0;
        topo.ptr_interfaces = 0;

        if (ioctl(fd, MEDIA_IOC_G_TOPOLOGY, &topo) == 0) {
            printf("      Entities (%u): ", topo.num_entities);
            for (uint32_t e = 0; e < topo.num_entities; e++) {
                printf("%s\"%s\"(id=%u)", (e > 0) ? ", " : "", ents[e].name, ents[e].id);
            }
            printf("\n");

            for (uint32_t l = 0; l < topo.num_links; l++) {
                uint32_t ltype = links[l].flags & MEDIA_LNK_FL_LINK_TYPE;
                if (ltype != MEDIA_LNK_FL_DATA_LINK)
                    continue;

                const struct media_v2_pad *spad = find_pad_by_id(pads, topo.num_pads, links[l].source_id);
                const struct media_v2_pad *dpad = find_pad_by_id(pads, topo.num_pads, links[l].sink_id);
                const struct media_v2_entity *sent = spad ? find_entity_by_id(ents, topo.num_entities, spad->entity_id) : NULL;
                const struct media_v2_entity *dent = dpad ? find_entity_by_id(ents, topo.num_entities, dpad->entity_id) : NULL;

                printf("      MC Data Link : \"%s\":pad%u (SRC) --> \"%s\":pad%u (SINK) [%s%s]\n",
                       sent ? sent->name : "?", spad ? spad->index : 0,
                       dent ? dent->name : "?", dpad ? dpad->index : 0,
                       (links[l].flags & MEDIA_LNK_FL_ENABLED) ? "ENABLED" : "DISABLED",
                       (links[l].flags & MEDIA_LNK_FL_IMMUTABLE) ? ", IMMUTABLE" : "");
            }
        }
    }

    free(ents);
    free(pads);
    free(links);
    close(fd);
    printf("\n");
}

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

int main(void)
{
    scan_v4l2_video_nodes();
    scan_media_controllers();
    return 0;
}
