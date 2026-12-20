#!/bin/sh
# ==============================================================================
# Test Gate 0 Verification Script — Yocto Automotive BSP (RPi 3B+)
# Checks: 64-bit Kernel, CMA 256MB, DRM HDMI, Qt5 EGLFS/SerialPort,
#         Clean PL011 /dev/ttyAMA0, I2C1 SSD1306 (0x3C), and I2C-10 OV5647 (0x36)
# ==============================================================================
set -u

PASS=0
FAIL=0

ok()   { PASS=$((PASS + 1)); printf "  [PASS] %s\n" "$1"; }
err()  { FAIL=$((FAIL + 1)); printf "  [FAIL] %s\n" "$1"; }

echo "======================================================================"
echo " EV-COCKPIT & VCU — TEST GATE 0 AUDIT (YOCTO AUTOMOTIVE BSP)"
echo "======================================================================"

# 1. Architecture & Board Model
ARCH=$(uname -m)
MODEL=$(tr -d '\0' < /proc/device-tree/model 2>/dev/null || echo "unknown")
if [ "$ARCH" = "aarch64" ]; then
    ok "64-bit Kernel active ($ARCH) on $MODEL"
else
    err "Expected aarch64, got $ARCH"
fi

# 2. CMA >= 200MB
CMA_KB=$(awk '/^CmaTotal:/ {print $2}' /proc/meminfo)
if [ -n "${CMA_KB:-}" ] && [ "$CMA_KB" -ge 200000 ]; then
    ok "CMA contiguous DMA pool allocated: ${CMA_KB} kB"
else
    err "CmaTotal too low (${CMA_KB:-0} kB) — check vc4-kms-v3d,cma-256 in /boot/config.txt"
fi

# 3. DRM/KMS & HDMI Status
if ls /dev/dri/card* >/dev/null 2>&1; then
    HDMI_ST=$(cat /sys/class/drm/card*-HDMI-A-1/status 2>/dev/null | head -n 1)
    ok "DRM/KMS nodes present (/dev/dri/card*) — HDMI-A-1 status: ${HDMI_ST:-unknown}"
else
    err "Missing /dev/dri/card* — vc4-kms-v3d not loaded!"
fi

# 4. Qt5 EGLFS & QtSerialPort libraries
if [ -f /usr/lib/plugins/platforms/libqeglfs.so ] || find /usr/lib -name "libqeglfs.so" 2>/dev/null | grep -q "libqeglfs"; then
    ok "Qt5 EGLFS platform plugin (libqeglfs.so) installed"
else
    err "libqeglfs.so missing — check qtbase_%.bbappend PACKAGECONFIG (eglfs kms gbm gles2)"
fi

if find /usr/lib -name "libQt5SerialPort.so*" 2>/dev/null | grep -q "SerialPort"; then
    ok "QtSerialPort library installed"
else
    err "libQt5SerialPort missing — check qtserialport in IMAGE_INSTALL"
fi

# 5. PL011 /dev/ttyAMA0 free of getty
if [ -c /dev/ttyAMA0 ]; then
    if ps aux 2>/dev/null | grep -v grep | grep -q "ttyAMA0"; then
        err "/dev/ttyAMA0 is still occupied by getty/console! Set SERIAL_CONSOLES = \"\""
    else
        ok "ARM PL011 /dev/ttyAMA0 exists and is 100% free of serial-getty"
    fi
else
    err "/dev/ttyAMA0 not found — check dtoverlay=miniuart-bt"
fi

# 6. Secondary Gear/Safety OLED SSD1306 on I2C-1 (0x3C, Pin 3 SDA1 / Pin 5 SCL1)
modprobe i2c-dev 2>/dev/null || true
if command -v i2cdetect >/dev/null 2>&1 && [ -c /dev/i2c-1 ]; then
    if i2cdetect -y 1 2>/dev/null | grep "30:" | grep -qiE "3c|UU"; then
        ok "Secondary OLED SSD1306 detected at 0x3C on /dev/i2c-1 (Pin 3 SDA1 / Pin 5 SCL1)"
    else
        err "SSD1306 not responding at 0x3C on /dev/i2c-1 (check 3.3V, GND, Pin 3 SDA, Pin 5 SCL)"
    fi
else
    err "/dev/i2c-1 missing — check dtparam=i2c_arm=on in /boot/config.txt"
fi

# 7. Rear-View Camera OV5647 on I2C-10 (0x36)
if command -v i2cdetect >/dev/null 2>&1 && [ -c /dev/i2c-10 ]; then
    if i2cdetect -y 10 2>/dev/null | grep "30:" | grep -qE "UU|36"; then
        ok "Rear-View Camera OV5647 detected at 0x36 on /dev/i2c-10"
    else
        err "OV5647 not responding at 0x36 on /dev/i2c-10 (check CSI ribbon cable)"
    fi
fi

echo "======================================================================"
echo " SUMMARY: ${PASS} PASSED, ${FAIL} FAILED"
echo "======================================================================"
[ "$FAIL" -eq 0 ] && exit 0 || exit 1
