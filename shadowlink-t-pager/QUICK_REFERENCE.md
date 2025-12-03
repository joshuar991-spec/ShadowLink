# ShadowLink T-Pager Quick Reference Card

## 🎯 Download World Maps

### Quick Commands

**World Overview (1 MB):**
```powershell
.\scripts\download_maps_to_sd.ps1 -SDDrive E: -Preset world-overview
```

**US Cities (12 MB):**
```powershell
.\scripts\download_maps_to_sd.ps1 -SDDrive E: -Preset us-cities
```

**Your Location:**
```powershell
.\scripts\download_maps_to_sd.ps1 -Lat YOUR_LAT -Lon YOUR_LON -Zoom 12 -Radius 3
```

## 📍 Major City Coordinates

```
New York:     40.7128, -74.0060
Los Angeles:  34.0522, -118.2437
Chicago:      41.8781, -87.6298
Houston:      29.7604, -95.3698
Phoenix:      33.4484, -112.0740
London:       51.5074, -0.1278
Paris:        48.8566, 2.3522
Tokyo:        35.6762, 139.6503
Sydney:       -33.8688, 151.2093
```

## 🗺️ Zoom Level Guide

- **3-5:** World/continent (use for long-distance travel)
- **8-10:** Country/state (regional overview)
- **12:** City detail ⭐ RECOMMENDED
- **14:** Street detail (large files)

## 💾 Storage Requirements

- Small city (5km): ~500 KB
- Large city (20km): ~8 MB
- Regional (100km): ~2 MB
- World overview: ~1 MB

## 🛰️ GPS Pins

- RX: GPIO 16
- TX: GPIO 17
- Baud: 9600

## 📁 SD Card Structure

```
SD:/shadowlink/
├── maps/          # Map tiles (auto-cached)
├── gps/
│   └── track.gpx  # Your route
├── logs/
│   └── activity.log
├── data/
│   └── messages.txt
└── config.txt
```

## 🔌 Flash Firmware

**SD Card (easiest):**
1. Copy `ShadowLink-T-Pager-Firmware.bin` to `E:\firmware\shadowlink.bin`
2. Insert SD in T-Pager
3. Long press center button → Install Firmware

**USB:**
```powershell
esptool.py --chip esp32s3 --port COM5 write_flash 0x0 ShadowLink-T-Pager-Firmware.bin
```

## 📡 Serial Monitor

**Connect:** 115200 baud

**Output:**
```
GPS: 37.774900, -122.419400 (8 sats)
Cached tile: 12/655/1583
TX: T-Pager-001|HEARTBEAT|15234|GPS:37.774900,-122.419400,15.2m,8sat
```

## 🎛️ Customization

**Change Node ID:** Create `SD:/shadowlink/config.txt`:
```
My-Custom-Name
```

**Change Frequency:** Edit `.ino` line:
```cpp
#define LORA_FREQ 868.0  // EU
```

**Change Zoom:** Edit `.ino` line:
```cpp
#define MAP_ZOOM_LEVEL 12
```

---

**Complete guides:**
- `GPS_MAPS_GUIDE.md` - Full GPS and maps documentation
- `SD_CARD_GUIDE.md` - SD card features
- `FIRMWARE_READY.md` - Flash instructions
