# ShadowLink GPS and World Maps Guide 🗺️

## Overview

Your T-Pager firmware now includes:
- **GPS tracking** with automatic position logging
- **World map support** using OpenStreetMap tiles
- **Automatic map caching** - downloads tiles around your location
- **GPX track recording** for navigation and route history
- **Position sharing** via LoRa mesh network

---

## 🛰️ GPS Features

### Hardware Setup
- **GPS Module:** Connect to UART2 (GPIO16 RX, GPIO17 TX)
- **Baud Rate:** 9600 (standard NMEA)
- **Supported:** Any NMEA-compatible GPS (u-blox, Quectel, etc.)

### What Gets Tracked
- Latitude/Longitude (6 decimal precision)
- Altitude (meters)
- Speed (km/h)
- Satellite count
- Automatic GPX track file creation

### GPS Data Storage
All GPS data saved to SD card:
```
SD:/shadowlink/gps/
└── track.gpx          # Standard GPX format for import to mapping software
```

---

## 🗺️ World Map System

### How It Works
1. **Map tiles** use OpenStreetMap's tile system (zoom levels 0-18)
2. **Automatic caching:** When GPS location changes, firmware caches 3×3 tile grid around you
3. **Offline access:** Tiles stored on SD card, no internet needed on device
4. **Web Mercator projection:** Standard mapping format compatible with most GIS tools

### Map Storage Structure
```
SD:/shadowlink/maps/
├── 3/                 # Zoom level 3 (world overview)
│   └── 4/             # X coordinate
│       └── 2.png      # Y coordinate tile
├── 8/                 # Zoom level 8 (regional)
│   └── 41/
│       └── 98.png
└── 12/                # Zoom level 12 (city detail)
    └── 655/
        └── 1583.png
```

### Zoom Levels Guide
- **0-4:** World/continental view
- **5-9:** Country/state view
- **10-13:** City/town detail (recommended for T-Pager)
- **14-18:** Street-level detail (large storage requirement)

**Recommended:** Zoom 12 provides good balance of detail and storage (~20KB per tile)

---

## 📥 Downloading Maps

### Method 1: Download to SD Card (Easiest)

**Download world overview:**
```powershell
.\scripts\download_maps_to_sd.ps1 -SDDrive E: -Preset world-overview
```

**Download major US cities:**
```powershell
.\scripts\download_maps_to_sd.ps1 -SDDrive E: -Preset us-cities
```

**Download custom area (e.g., San Francisco):**
```powershell
.\scripts\download_maps_to_sd.ps1 -SDDrive E: -Lat 37.7749 -Lon -122.4194 -Zoom 12 -Radius 3
```

### Method 2: Python Script Directly

**Download specific location:**
```bash
python scripts/download_maps.py --lat 37.7749 --lon -122.4194 --zoom 12 --radius 3 --output E:
```

**Download preset areas:**
```bash
# World overview
python scripts/download_maps.py --preset world-overview --output E:

# North America
python scripts/download_maps.py --preset north-america --output E:

# Major US cities
python scripts/download_maps.py --preset us-cities --output E:
```

### Custom Locations Examples

```powershell
# New York City
.\scripts\download_maps_to_sd.ps1 -Lat 40.7128 -Lon -74.0060 -Zoom 12 -Radius 4

# Los Angeles
.\scripts\download_maps_to_sd.ps1 -Lat 34.0522 -Lon -118.2437 -Zoom 12 -Radius 4

# London
.\scripts\download_maps_to_sd.ps1 -Lat 51.5074 -Lon -0.1278 -Zoom 12 -Radius 4

# Tokyo
.\scripts\download_maps_to_sd.ps1 -Lat 35.6762 -Lon 139.6503 -Zoom 12 -Radius 4

# Hiking area (larger radius for trails)
.\scripts\download_maps_to_sd.ps1 -Lat 46.8523 -Lon -121.7603 -Zoom 13 -Radius 10
```

---

## 🎯 Using GPS on T-Pager

### Firmware Behavior

**On Boot:**
- Initializes GPS module
- Waits 2 seconds for initial fix
- Continues in background if no immediate fix

**During Operation:**
- Updates GPS position continuously
- Caches 3×3 map tile grid when location changes >0.01° (~1km)
- Logs position to GPX track file
- Broadcasts position in LoRa heartbeat messages

**Heartbeat with GPS:**
```
T-Pager-001|HEARTBEAT|12345|GPS:37.774900,-122.419400,15.2m,8sat
```

### Serial Monitor Output
```
ShadowLink T-Pager Initializing...
Initializing SD card... OK (16384 MB)
Initializing GPS... OK
ShadowLink Node Ready!
Node ID: T-Pager-001
Frequency: 915.0 MHz
SD Card: Available
GPS: Initialized

GPS: 37.774900, -122.419400 (8 sats)
Cached tile: 12/655/1583
Cached tile: 12/656/1583
Cached tile: 12/655/1584
TX: T-Pager-001|HEARTBEAT|15234|GPS:37.774900,-122.419400,15.2m,8sat
TX Success
```

---

## 📊 Map Storage Requirements

### Tile Size
- Average PNG tile: **15-25 KB**
- Coverage: 256×256 pixels per tile

### Example Storage Calculations

**Small city (5km radius, zoom 12):**
- Tiles: ~25 (5×5 grid)
- Storage: ~500 KB

**Large city (20km radius, zoom 12):**
- Tiles: ~400 (20×20 grid)
- Storage: ~8 MB

**Regional area (100km, zoom 10):**
- Tiles: ~100
- Storage: ~2 MB

**World overview (zoom 3):**
- Tiles: ~64 (8×8 grid)
- Storage: ~1 MB

**US cities preset:**
- Tiles: ~625 (5 cities × 5×5 grids × 5 zoom levels)
- Storage: ~12 MB

### SD Card Recommendations
- **4GB:** Good for several cities or regional coverage
- **8GB:** Ideal for nationwide coverage at zoom 10-12
- **16GB+:** Store multiple zoom levels and worldwide coverage

---

## 🔧 Advanced Map Usage

### Manual Tile Download (for offline prep)

**Using QGIS or other GIS tools:**
1. Export map region as tiles
2. Follow OpenStreetMap tile naming: `zoom/x/y.png`
3. Copy to SD card: `shadowlink/maps/`

**Using Mobile Atlas Creator:**
1. Select region and zoom levels
2. Export as "OSM Tile Format"
3. Copy folder structure to SD

### Pre-loading Routes

**Hiking/cycling routes:**
```bash
# Download trail corridor (narrow but long)
for lat in $(seq 46.80 0.01 46.90); do
  python scripts/download_maps.py --lat $lat --lon -121.76 --zoom 13 --radius 1 --output E:
done
```

**Road trip:**
```bash
# Download interstate corridor
python scripts/download_maps.py --lat 34.05 --lon -118.24 --zoom 10 --radius 15 --output E:
```

### Multiple Zoom Levels

Download same area at different zoom levels for detail:
```powershell
# Regional overview
.\scripts\download_maps_to_sd.ps1 -Lat 37.7749 -Lon -122.4194 -Zoom 10 -Radius 5

# City detail
.\scripts\download_maps_to_sd.ps1 -Lat 37.7749 -Lon -122.4194 -Zoom 12 -Radius 3

# Street detail
.\scripts\download_maps_to_sd.ps1 -Lat 37.7749 -Lon -122.4194 -Zoom 14 -Radius 2
```

---

## 📍 GPX Track Files

### Format
Standard GPX 1.1 format, compatible with:
- Google Earth
- Garmin BaseCamp
- GAIA GPS
- komoot
- Strava
- Any GPX viewer

### Example GPX Content
```xml
<?xml version="1.0"?>
<gpx version="1.1" creator="ShadowLink">
<trk><name>ShadowLink Track</name><trkseg>
<trkpt lat="37.774900" lon="-122.419400"><ele>15.2</ele><time>15234</time></trkpt>
<trkpt lat="37.775100" lon="-122.419600"><ele>15.8</ele><time>25456</time></trkpt>
</trkseg></trk>
</gpx>
```

### Exporting Tracks
1. Remove SD card from T-Pager
2. Copy `shadowlink/gps/track.gpx` to PC
3. Import to any mapping software

---

## 🛰️ Position Sharing via Mesh

### Automatic Broadcasting
- GPS coordinates included in heartbeat every 10 seconds
- Other nodes receive your position
- Build real-time mesh network map

### Message Format
```
NodeID|HEARTBEAT|timestamp|GPS:lat,lon,alt,sats
```

### Building Location-Aware Apps
Parse received messages to:
- Track all mesh nodes on map
- Calculate distances between nodes
- Route messages via nearest nodes
- Emergency location beacon

---

## 🔋 Power Considerations

### GPS Power Usage
- **Continuous:** ~40-60 mA
- **Sleep mode:** ~5-10 mA (if GPS supports)

### Optimization Tips
1. **Periodic updates:** Sample GPS every 30-60 seconds instead of continuous
2. **Movement detection:** Only update when accelerometer detects motion
3. **Power cycling:** Turn off GPS when stationary for >10 minutes

### Battery Life Estimates (2000mAh battery)
- **GPS + LoRa continuous:** ~20-30 hours
- **GPS periodic (1/min):** ~40-50 hours
- **GPS only when moving:** ~60-80 hours

---

## 🗂️ File Management

### Automatic Cleanup
Firmware creates placeholder tiles (60 bytes each) as it caches. To replace with real tiles:
1. Download full map data using scripts
2. Copy to SD card, overwrite placeholders
3. Firmware will use full tiles on next boot

### SD Card Maintenance
```powershell
# Check tile count
Get-ChildItem E:\shadowlink\maps -Recurse -Filter "*.png" | Measure-Object

# Check total map storage
Get-ChildItem E:\shadowlink\maps -Recurse | 
  Measure-Object -Property Length -Sum | 
  Select-Object @{Name="MB";Expression={[math]::Round($_.Sum/1MB,2)}}

# Find placeholder tiles (small files)
Get-ChildItem E:\shadowlink\maps -Recurse -Filter "*.png" | 
  Where-Object Length -lt 100 | 
  Select-Object FullName, Length
```

---

## 🌍 Map Sources and Licensing

### OpenStreetMap
- **Default source** in download scripts
- **License:** Open Database License (ODbL)
- **Usage:** Free for any purpose
- **Attribution:** Required for public displays
- **Tile server:** tile.openstreetmap.org

### Alternative Sources

**Custom tile server:**
```bash
python scripts/download_maps.py \
  --lat 37.7749 --lon -122.4194 \
  --server https://your-tile-server.com \
  --output E:
```

**Offline map servers:**
- Set up your own tile server with `tileserver-gl`
- Host locally for faster downloads
- No internet dependency

---

## 🚀 Quick Start Checklist

- [ ] Flash firmware with GPS support to T-Pager
- [ ] Connect GPS module (GPIO16/17) or use built-in GPS
- [ ] Insert FAT32 formatted SD card (4GB+)
- [ ] Download maps to SD card for your area
- [ ] Power on T-Pager outdoors for GPS fix
- [ ] Watch Serial Monitor for GPS coordinates
- [ ] Check SD card for cached tiles and GPX track
- [ ] Share position with other mesh nodes

---

## 📚 Files Reference

**Firmware:** `ShadowLink-T-Pager-Firmware.bin` (391 KB with GPS)  
**Source:** `arduino_sketch/ShadowLink_T_Pager/ShadowLink_T_Pager.ino`  
**Map Downloader:** `scripts/download_maps.py`  
**SD Downloader:** `scripts/download_maps_to_sd.ps1`  
**This Guide:** `GPS_MAPS_GUIDE.md`

---

**Ready to navigate offline! 🧭** Download your world maps and start tracking.
