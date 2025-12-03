# ShadowLink T-Pager Firmware with SD Card Support 🎉

## ✅ Ready-to-Flash Firmware

**Single-file firmware:** `ShadowLink-T-Pager-Firmware.bin` (4 MB)

This firmware includes SD card support for storing maps, logs, and persistent data without filling the pager's internal memory.

---

## 📱 Installation Method 1: SD Card (Easiest - No USB Cable)

### Step 1: Prepare SD Card
Format your SD card as **FAT32**, then copy the firmware:

**Windows:**
```powershell
copy ShadowLink-T-Pager-Firmware.bin E:\firmware\shadowlink.bin
```

**Linux/Mac:**
```bash
cp ShadowLink-T-Pager-Firmware.bin /media/sdcard/firmware/shadowlink.bin
```

### Step 2: Flash on T-Pager
1. Insert SD card into T-Pager
2. Long press center button (access launcher menu)
3. Navigate to: **Install Firmware** → **shadowlink.bin**
4. Confirm installation
5. Wait for flash to complete (~30 seconds)
6. Device auto-reboots with new firmware

---

## 🔌 Installation Method 2: USB Flash

### Option A: Using esptool (recommended)
```powershell
pip install esptool
esptool.py --chip esp32s3 --port COM5 write_flash 0x0 ShadowLink-T-Pager-Firmware.bin
```

### Option B: Using Arduino CLI
```powershell
$cli = ".\.tools\arduino-cli\arduino-cli.exe"
& $cli upload -p COM5 --fqbn esp32:esp32:esp32s3 .\arduino_sketch\ShadowLink_T_Pager
```

### Option C: Flash Script
```powershell
# Put T-Pager in download mode: Hold BOOT, press RESET, release both
.\scripts\flash_firmware.ps1 -Port COM5
```

*(Replace COM5 with your actual port from Device Manager)*

---

## 💾 SD Card Storage Features

### Automatic Data Management

When you insert an SD card (FAT32), the firmware automatically:
- Creates folder structure on first boot
- Saves all received messages with metadata
- Logs system events
- Stores persistent configuration

### SD Card Layout
```
SD:/
└── shadowlink/
    ├── maps/                  # Store offline map tiles/data
    ├── logs/
    │   └── activity.log       # Timestamped system events
    ├── data/
    │   └── messages.txt       # All RX messages (timestamp,RSSI,SNR,message)
    └── config.txt             # Node settings (optional)
```

### Data Examples

**activity.log:**
```
0,System boot
5234,LoRa initialized at 915.0 MHz
10567,TX: T-Pager-001|HEARTBEAT|10567
```

**messages.txt:**
```
15234,-78.5,9.25,Node-002|HEARTBEAT|87654
23456,-65.0,12.5,Hello mesh network!
```

**config.txt (optional - create this to customize node ID):**
```
T-Pager-MyName
```

### Benefits
- **No memory limits:** Use full SD capacity (supports up to 32GB FAT32)
- **Persistent storage:** Data survives reboots and firmware updates
- **Offline maps:** Store map tiles for GPS tracking
- **Message history:** Keep archive of all communications
- **Easy data access:** Remove SD card, read files on PC
- **Graceful degradation:** Firmware works without SD (features disabled)

### Requirements
- **Format:** FAT32 (exFAT not supported)
- **Size:** 128MB - 32GB recommended
- **Speed:** Class 10 or higher for best performance
- **Insert before boot:** Hot-swap not supported (reboot after inserting)

---

## 🔧 Firmware Specifications

### Hardware Configuration
- **Microcontroller:** ESP32-S3
- **LoRa Module:** SX1262
- **Frequency:** 915 MHz (US) - Change `LORA_FREQ` for other regions
- **SPI Pins (shared LoRa + SD):**
  - SCK: GPIO 5
  - MISO: GPIO 19
  - MOSI: GPIO 27
- **LoRa Pins:**
  - CS: GPIO 18
  - RST: GPIO 23
  - DIO1: GPIO 33
  - BUSY: GPIO 32
- **SD Card:**
  - CS: GPIO 21

### Features
✅ LoRa mesh networking (RX/TX)  
✅ Automatic message logging to SD  
✅ System event logging  
✅ Persistent node configuration  
✅ RSSI/SNR monitoring  
✅ 10-second heartbeat broadcasts  
✅ Serial debug output (115200 baud)  
✅ Offline map storage support  
✅ Graceful SD card failure handling  

---

## 📡 Serial Monitor Output

Connect at **115200 baud** to see:

```
ShadowLink T-Pager Initializing...
Initializing SD card... OK (16384 MB)
ShadowLink Node Ready!
Node ID: T-Pager-001
Frequency: 915.0 MHz
SD Card: Available
TX: T-Pager-001|HEARTBEAT|10234
TX Success
RX [RSSI:-67 dBm, SNR:8.5 dB]: Node-002|HEARTBEAT|87654
```

**Monitor via Arduino CLI:**
```powershell
$cli = ".\.tools\arduino-cli\arduino-cli.exe"
& $cli monitor -p COM5 -c baudrate=115200
```

---

## 🛠️ Customization

### Change Node ID
**Method 1:** Edit SD card file `shadowlink/config.txt`:
```
MyCustomNodeName
```

**Method 2:** Edit source code `ShadowLink_T_Pager.ino`:
```cpp
#define NODE_ID   "My-Node-Name"
```
Then rebuild with:
```powershell
.\scripts\build_with_portable_arduino_cli.ps1
```

### Change Frequency
Edit `ShadowLink_T_Pager.ino`:
```cpp
#define LORA_FREQ 868.0  // EU: 868 MHz
// #define LORA_FREQ 433.0  // Asia: 433 MHz
// #define LORA_FREQ 915.0  // US: 915 MHz (default)
```

### Adjust LoRa Parameters
In `setup()` function:
```cpp
radio.setSpreadingFactor(7);   // 7-12 (higher = longer range, slower)
radio.setBandwidth(125.0);     // 125, 250, 500 kHz
radio.setCodingRate(5);        // 5-8 (higher = more error correction)
radio.setOutputPower(22);      // 2-22 dBm
```

---

## 🗺️ Using SD Card for Maps

### Example: Store Offline Map Tiles

1. Create map tile folder structure:
```
SD:/shadowlink/maps/tiles/
├── zoom_level/
│   ├── x_coordinate/
│   │   └── y_coordinate.png
```

2. Download map tiles to PC (using tools like Mobile Atlas Creator)

3. Copy to SD card under `shadowlink/maps/`

4. Access tiles from custom firmware code:
```cpp
File mapTile = SD.open("/shadowlink/maps/tiles/12/2048/1536.png", FILE_READ);
// Process map tile...
```

### Map Data Ideas
- OpenStreetMap tiles for offline navigation
- Topographic maps for hiking/emergency use
- Custom POI (points of interest) databases
- Waypoint coordinates
- Trail GPX data

---

## 🔄 Rebuild Firmware

**Quick rebuild after code changes:**
```powershell
.\scripts\build_with_portable_arduino_cli.ps1
```

**Manual compile:**
```powershell
$cli = ".\.tools\arduino-cli\arduino-cli.exe"
& $cli compile --fqbn esp32:esp32:esp32s3 --output-dir build_arduino arduino_sketch/ShadowLink_T_Pager
```

**Recreate merged .bin:**
```powershell
.\scripts\create_merged_firmware.ps1
```

---

## 📝 SD Card Best Practices

### Do's
✅ Format as FAT32 before first use  
✅ Safely eject SD before removing  
✅ Keep firmware .bin on SD for future re-flashing  
✅ Backup SD card periodically  
✅ Use quality SD cards (SanDisk, Samsung)  

### Don'ts
❌ Don't use exFAT or NTFS  
❌ Don't hot-swap SD while running  
❌ Don't fill SD to 100% capacity  
❌ Don't use damaged/corrupted cards  
❌ Don't store sensitive data unencrypted  

---

## 🎯 Next Steps

1. **Flash firmware** using SD card or USB method
2. **Insert SD card** (optional, FAT32 formatted)
3. **Power on** and check Serial Monitor (115200 baud)
4. **Verify SD detection:** Should show "SD Card: Available"
5. **Test messaging:** Send LoRa packets from another node
6. **Check SD logs:** Remove SD and inspect `shadowlink/data/messages.txt`
7. **Add maps:** Copy offline map data to `shadowlink/maps/`
8. **Deploy mesh:** Flash multiple T-Pagers for mesh network

---

## 📚 Files Reference

- **Firmware:** `ShadowLink-T-Pager-Firmware.bin` (4 MB merged image)
- **Source:** `arduino_sketch/ShadowLink_T_Pager/ShadowLink_T_Pager.ino`
- **Builder:** `scripts/build_with_portable_arduino_cli.ps1`
- **Flasher:** `scripts/flash_firmware.ps1`
- **Merger:** `scripts/create_merged_firmware.ps1`
- **This guide:** `FIRMWARE_READY.md`

---

**Ready to deploy! 🚀** Copy `ShadowLink-T-Pager-Firmware.bin` to your SD card and flash via T-Pager launcher.
