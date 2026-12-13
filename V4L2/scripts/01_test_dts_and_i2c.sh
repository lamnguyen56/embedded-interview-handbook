#!/bin/sh
# ==============================================================================
# RPi3-SmartCam — Stage 1 Automated Verification Script (Test Gate 1)
# Target: Raspberry Pi 3B+ (BCM2837B0) + RPi Camera V1.3 (OmniVision OV5647)
# Usage on Pi 3B+: sh 01_test_dts_and_i2c.sh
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
echo " RPi3-SmartCam | TEST GATE 1: DEVICE TREE (.dtbo) & I2C BUS 10 (0x36)"
echo "======================================================================"

# 1. Check /boot/overlays/ov5647.dtbo file on FAT boot partition
echo ""
echo "[1/5] Checking /boot/overlays/ov5647.dtbo on boot partition..."
if [ -s /boot/overlays/ov5647.dtbo ]; then
    SZ=$(wc -c < /boot/overlays/ov5647.dtbo)
    pass "/boot/overlays/ov5647.dtbo exists (${SZ} bytes)"
else
    fail "/boot/overlays/ov5647.dtbo is MISSING! Add RPI_KERNEL_DEVICETREE_OVERLAYS:append = \" overlays/ov5647.dtbo\" and copy ov5647.dtbo to /boot/overlays/"
fi

# 2. Check CSI-2 Receiver node (/soc/csi@7e801000 -> bcm2835-unicam)
echo ""
echo "[2/5] Checking Live Device Tree CSI1 Receiver (/soc/csi@7e801000)..."
CSI_NODE="/proc/device-tree/soc/csi@7e801000"
if [ -f "${CSI_NODE}/status" ]; then
    CSI_STATUS=$(tr -d '\0' < "${CSI_NODE}/status")
    if [ "${CSI_STATUS}" = "okay" ]; then
        pass "csi@7e801000 (bcm2835-unicam) status = 'okay'"
    else
        fail "csi@7e801000 status = '${CSI_STATUS}' (expected 'okay' — ov5647.dtbo was not applied at boot)"
    fi
else
    fail "Node ${CSI_NODE} not found"
fi

# 3. Check 25MHz Camera Clock (/cam1_clk) & OV5647 Sensor Node (/soc/i2c0mux/i2c@1/ov5647@36)
echo ""
echo "[3/5] Checking Sensor DT Node (/soc/i2c0mux/i2c@1/ov5647@36) & 25MHz Clock..."
SENSOR_NODE="/proc/device-tree/soc/i2c0mux/i2c@1/ov5647@36"
if [ -d "${SENSOR_NODE}" ]; then
    COMPAT=$(tr -d '\0' < "${SENSOR_NODE}/compatible" 2>/dev/null)
    S_STAT=$(tr -d '\0' < "${SENSOR_NODE}/status" 2>/dev/null)
    pass "Found ov5647@36 node (compatible='${COMPAT}', status='${S_STAT}')"
else
    fail "Missing ${SENSOR_NODE} in live Device Tree!"
fi

if [ -f /proc/device-tree/cam1_clk/clock-frequency ]; then
    CLK_HEX=$(hexdump -v -e '1/1 "%02x"' /proc/device-tree/cam1_clk/clock-frequency 2>/dev/null)
    CLK_HZ=$(printf "%d" "0x${CLK_HEX}" 2>/dev/null)
    if [ "${CLK_HZ}" = "25000000" ]; then
        pass "cam1_clk frequency = 25000000 Hz (25.0 MHz crystal for OV5647)"
    else
        echo "  [INFO] cam1_clk frequency = ${CLK_HZ} Hz (hex: 0x${CLK_HEX})"
    fi
fi

# 4. Check Linux I2C Multiplexer Bus 10 (/dev/i2c-10)
echo ""
echo "[4/5] Checking Pinmux I2C Bus (/dev/i2c-10)..."
if [ -c /dev/i2c-10 ]; then
    pass "/dev/i2c-10 character device is active"
    i2cdetect -l | grep -E "i2c-10|i2c-0" | sed 's/^/         /'
else
    fail "/dev/i2c-10 does not exist (check i2c_mux_pinctrl & i2c_bcm2835 modules)"
fi

# 5. Scan I2C Bus 10 for OV5647 at 7-bit address 0x36
echo ""
echo "[5/5] Probing OV5647 on I2C Bus 10 (Address 0x36)..."
if command -v i2cdetect >/dev/null 2>&1 && [ -c /dev/i2c-10 ]; then
    I2C_OUT=$(i2cdetect -y 10)
    echo "${I2C_OUT}" | sed 's/^/    /'
    ROW30=$(echo "${I2C_OUT}" | awk '/^30:/ {print $8}')
    if [ "${ROW30}" = "UU" ]; then
        pass "Address 0x36 reports 'UU' -> OV5647 ACKed on I2C AND kernel driver ov5647.ko bound successfully!"
    elif [ "${ROW30}" = "36" ]; then
        pass "Address 0x36 reports '36' -> OV5647 hardware ACKed on I2C! (Run 'modprobe ov5647' to bind driver -> 'UU')"
    else
        fail "Address 0x36 reports '${ROW30:-none}' (No I2C ACK! Check 15-pin CSI ribbon orientation: silver contacts must face HDMI port)"
    fi
else
    fail "Cannot run 'i2cdetect -y 10'"
fi

echo ""
echo "--- Recent Kernel Logs (ov5647 / unicam) ---"
dmesg | grep -iE "ov5647|unicam|i2c-mux" | tail -n 10 | sed 's/^/  /'

echo ""
echo "======================================================================"
if [ "${FAIL_COUNT}" -eq 0 ]; then
    echo " RESULT: TEST GATE 1 PASSED (${PASS_COUNT}/${PASS_COUNT} checks OK) -> READY FOR STAGE 2!"
    echo "======================================================================"
    exit 0
else
    echo " RESULT: TEST GATE 1 INCOMPLETE (${PASS_COUNT} passed, ${FAIL_COUNT} failed)"
    echo "======================================================================"
    exit 1
fi
