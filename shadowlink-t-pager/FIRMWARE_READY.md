# ShadowLink T-Pager Firmware - Build Success! 🎉

## ✅ Firmware Built Successfully with SD Card Support

**Ready-to-flash firmware:** `ShadowLink-T-Pager-Firmware.bin` (4 MB merged image)

**Individual components:**
- `build_arduino/ShadowLink_T_Pager.ino.bin` (378 KB)
- `build_arduino/ShadowLink_T_Pager.ino.bootloader.bin` (14.75 KB)
- `build_arduino/ShadowLink_T_Pager.ino.partitions.bin` (3 KB)

---

## 📱 SD Card Installation (Easiest Method)

### Copy firmware to SD card for T-Pager launcher:

**Windows:**
```powershell
# Insert SD card, then:
copy ShadowLink-T-Pager-Firmware.bin E:\firmware\shadowlink.bin
```

**On T-Pager:**
1. Insert SD card
2. Long press center button (access launcher)
3. Navigate: Install Firmware → shadowlink.bin
4. Confirm and wait for flash
5. Device auto-reboots

---

## 🔌 USB Flash Methods

## 🔌 USB Flash Methods

### Option 1: Using esptool (single command)
```powershell
pip install esptool
esptool.py --chip esp32s3 --port COM5 write_flash 0x0 ShadowLink-T-Pager-Firmware.bin
```

### Option 2: Using the Flash Script
```powershell
# 1. Connect T-Pager via USB-C
# 2. Put in download mode: Hold BOOT button, press RESET, release both
# 3. Run:
.\scripts\flash_firmware.ps1 -Port COM5
```
(Replace `COM5` with your actual COM port - check Device Manager)

### Option 2: Manual Flash via Arduino CLI
```powershell
$cli = ".\.tools\arduino-cli\arduino-cli.exe"
& $cli upload -p COM5 --fqbn esp32:esp32:esp32s3 .\arduino_sketch\ShadowLink_T_Pager
```

### Option 3: Using esptool.py directly
```powershell
pip install esptool
esptool.py --chip esp32s3 --port COM5 --baud 921600 write_flash -z `
  0x0000 build_arduino/ShadowLink_T_Pager.ino.bootloader.bin `
  0x8000 build_arduino/ShadowLink_T_Pager.ino.partitions.bin `
  0x10000 build_arduino/ShadowLink_T_Pager.ino.bin
```

---

## 🔧 Firmware Features

- **Hardware:** ESP32-S3 + SX1262 LoRa (915 MHz)
- **LoRa Pins:**
  - SPI: SCK=5, MISO=19, MOSI=27
  - LoRa: CS=18, RST=23, DIO1=33, BUSY=32
- **Features:**
  - Receives LoRa packets and prints to Serial (RSSI/SNR)
  - Sends heartbeat every 10 seconds
  - Node ID: `T-Pager-001`
  - Frequency: 915 MHz (US band)

---

## 📡 Serial Monitor

After flashing, open Serial Monitor at **115200 baud** to see:
```
ShadowLink T-Pager Initializing...
ShadowLink Node Ready!
Node ID: T-Pager-001
Frequency: 915.0 MHz
TX: T-Pager-001|HEARTBEAT|12345
TX Success
RX [RSSI:-45 dBm, SNR:9.5 dB]: Hello from another node
```

To monitor via Arduino CLI:
```powershell
$cli = ".\.tools\arduino-cli\arduino-cli.exe"
& $cli monitor -p COM5 -c baudrate=115200
```

---

## 🛠️ Rebuild Commands

**Quick rebuild:**
```powershell
.\scripts\build_with_portable_arduino_cli.ps1
```

**Manual compile:**
```powershell
$cli = ".\.tools\arduino-cli\arduino-cli.exe"
& $cli compile --fqbn esp32:esp32:esp32s3 --output-dir build_arduino arduino_sketch/ShadowLink_T_Pager
```

---

## 📝 Customization

Edit `arduino_sketch/ShadowLink_T_Pager/ShadowLink_T_Pager.ino`:

- **Change frequency:** `#define LORA_FREQ 868.0` (for EU)
- **Change Node ID:** `#define NODE_ID "MyNode"`
- **Adjust LoRa params:** `setSpreadingFactor()`, `setBandwidth()`, `setOutputPower()`

Then rebuild with the scripts above.

---

## 🎯 Next Steps

1. Flash firmware to T-Pager
2. Open Serial Monitor (115200 baud)
3. You should see heartbeats every 10 seconds
4. Add more nodes to test mesh communication!

**Firmware location:** `build_arduino/ShadowLink_T_Pager.ino.bin`
