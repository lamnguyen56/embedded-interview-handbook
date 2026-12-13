#!/bin/sh
# ==============================================================================
# RPi3-SmartCam — Stage 2 Automated Verification & Media Graph Exporter
# Target: Raspberry Pi 3B+ (BCM2837B0) + RPi Camera V1.3 (OV5647)
# Usage on Pi 3B+: sh 02_export_media_graph.sh
# ==============================================================================

PASS_COUNT=0
FAIL_COUNT=0

pass() {
    echo "  [PASS] $1"
    PASS_COUNT=$((PASS_COUNT + 1))
}

fail() {
    echo "  [FAIL] $1"
    FAIL_COUNT=$((FAIL_COUNT + 1))
}

echo "======================================================================"
echo " RPi3-SmartCam | TEST GATE 2: KERNEL MODULES, MEDIA GRAPH & V4L2 NODES"
echo "======================================================================"

# 1. Verify persistent autoload of i2c-dev across reboots
echo ""
echo "[1/5] Checking persistent i2c-dev autoload & /dev/i2c-10..."
if grep -q "i2c-dev" /lib/modules/"$(uname -r)"/modules.builtin 2>/dev/null || \
   grep -rq "i2c-dev" /etc/modules-load.d/ /usr/lib/modules-load.d/ 2>/dev/null; then
    pass "i2c-dev is configured for automatic boot loading (builtin or modules-load.d)"
else
    fail "i2c-dev is NOT in /etc/modules-load.d/ yet! Run: echo i2c-dev > /etc/modules-load.d/i2c.conf"
fi

if [ -c /dev/i2c-10 ]; then
    pass "/dev/i2c-10 is ready without manual modprobe"
else
    fail "/dev/i2c-10 is missing"
fi

# 2. Verify all 4 V4L2 Kernel Modules are loaded
echo ""
echo "[2/5] Checking loaded V4L2 Kernel Drivers (lsmod)..."
LSMOD_OUT=$(lsmod)
for mod in ov5647 bcm2835_unicam bcm2835_isp bcm2835_codec; do
    if echo "${LSMOD_OUT}" | grep -q "^${mod} "; then
        pass "Kernel module '${mod}' is loaded"
    else
        fail "Kernel module '${mod}' is NOT loaded in lsmod"
    fi
done

# 3. Verify core /dev/video* device nodes exist (unicam, codec-encode, isp)
echo ""
echo "[3/5] Checking core V4L2 Device Nodes (/dev/video0, /dev/video11, /dev/video13..16)..."
for vnode in /dev/video0 /dev/video11 /dev/video13 /dev/video14 /dev/video15 /dev/video16; do
    if [ -c "${vnode}" ]; then
        pass "Device node ${vnode} exists"
    else
        fail "Device node ${vnode} is MISSING"
    fi
done

# 4. Export Media Controller topologies to /tmp/*.dot & check OV5647 -> unicam link
echo ""
echo "[4/5] Checking Media Controller link (ov5647 10-0036 -> unicam-image) & exporting .dot..."
FOUND_UNICAM_MC=0
for mdev in /dev/media0 /dev/media1 /dev/media2 /dev/media3; do
    [ -c "${mdev}" ] || continue
    MNAME=$(basename "${mdev}")
    media-ctl -d "${mdev}" --print-dot > "/tmp/${MNAME}.dot" 2>/dev/null
    MP_OUT=$(media-ctl -d "${mdev}" -p 2>/dev/null)
    if echo "${MP_OUT}" | grep -q "unicam"; then
        FOUND_UNICAM_MC=1
        echo "    -> Found unicam Media Controller at ${mdev} (exported /tmp/${MNAME}.dot)"
        if echo "${MP_OUT}" | grep -q "ov5647 10-0036" && echo "${MP_OUT}" | grep -q "ENABLED,IMMUTABLE"; then
            pass "MC link 'ov5647 10-0036' -> 'unicam-image' is [ENABLED,IMMUTABLE] on ${mdev}"
        else
            fail "unicam on ${mdev} does NOT show active 'ov5647 10-0036' [ENABLED,IMMUTABLE] link!"
        fi
    fi
done
if [ "${FOUND_UNICAM_MC}" -eq 0 ]; then
    fail "No Media Controller device for unicam found!"
fi

# 5. Run custom C tool v4l2_inspector if present
echo ""
echo "[5/5] Checking custom C tool 'v4l2_inspector'..."
if command -v v4l2_inspector >/dev/null 2>&1; then
    pass "Found custom C tool $(command -v v4l2_inspector)"
elif [ -x ./v4l2_inspector ]; then
    pass "Found custom C tool ./v4l2_inspector"
else
    fail "Custom C binary 'v4l2_inspector' not found in PATH or current dir (compile & copy 01_v4l2_inspector.c)"
fi

echo ""
echo "======================================================================"
if [ "${FAIL_COUNT}" -eq 0 ]; then
    echo " RESULT: TEST GATE 2 PASSED (${PASS_COUNT}/${PASS_COUNT} checks OK) -> READY FOR STAGE 3!"
    echo "======================================================================"
    exit 0
else
    echo " RESULT: TEST GATE 2 INCOMPLETE (${PASS_COUNT} passed, ${FAIL_COUNT} failed)"
    echo "======================================================================"
    exit 1
fi
