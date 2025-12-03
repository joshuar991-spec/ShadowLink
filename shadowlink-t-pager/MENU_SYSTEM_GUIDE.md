# ShadowLink Hierarchical Menu System

## Quick Implementation Guide

### What Was Created

A complete tactical-style web interface with hierarchical navigation inspired by professional communication systems, but completely original and non-infringing.

### File Created

**`WebServer_Menu.h`** - Complete menu system implementation

### Menu Structure

```
MAIN MENU (/)
├── 📡 COMMUNICATIONS
│   ├── ⬆️ TRANSMIT - Send messages
│   ├── 📊 MONITOR - Real-time traffic
│   └── 📜 MESSAGE LOG - History
│
├── 🗺️ MAPPING & GPS
│   ├── 📍 POSITION - Current coordinates
│   ├── 🛤️ EXPORT TRACK - Download GPX
│   └── 🗂️ MAP CACHE - View cached tiles
│
├── 🔗 MESH NETWORK
│   └── Network status & radio config
│
├── ⚙️ SETTINGS
│   ├── 📻 RADIO CONFIG - Frequency, power
│   ├── 📶 WIFI SETUP - Network config
│   └── 🆔 NODE ID - Identifier info
│
├── 💾 DATA STORAGE
│   ├── 📁 FILE BROWSER - View files
│   ├── 📋 SYSTEM LOGS - View logs
│   └── ℹ️ STORAGE INFO - SD card details
│
└── 🔧 DIAGNOSTICS
    └── System test & performance
```

### How to Use

**Option 1: Replace existing web server (Recommended)**

1. Open `ShadowLink_T_Pager.ino`
2. Add at the top with other includes:
   ```cpp
   #include "WebServer_Menu.h"
   ```
3. In `setup()` function, replace:
   ```cpp
   setupWebServer();
   ```
   with:
   ```cpp
   setupWebServerWithMenu();
   ```
4. Comment out or remove the old `setupWebServer()` function

**Option 2: Test alongside existing (Temporary)**

1. Include the header file
2. Call `setupWebServerWithMenu()` instead of `setupWebServer()`
3. Keep old code for fallback

### Features

**Design:**
- ✓ Tactical dark theme (green on black)
- ✓ Animated pulse effects on borders
- ✓ Scan line animations
- ✓ Glowing text shadows
- ✓ Responsive grid layout
- ✓ Mobile-friendly navigation

**Navigation:**
- ✓ Large clickable cards with icons
- ✓ Clear section descriptions
- ✓ Consistent BACK buttons
- ✓ Breadcrumb-style flow

**Functionality:**
- ✓ Real-time message monitoring
- ✓ Message transmission interface
- ✓ GPS position display
- ✓ Map cache viewer
- ✓ System diagnostics
- ✓ File browser integration
- ✓ Settings displays

**Status Bar:**
- NODE ID
- FREQUENCY (915.0 MHz)
- SD CARD STATUS (◉/◯)
- GPS STATUS (◉/◯)

### Routes Added

| Path | Description |
|------|-------------|
| `/` | Main menu with 6 sections |
| `/comms` | Communications submenu |
| `/comms/send` | Message transmission |
| `/comms/monitor` | Real-time traffic monitor |
| `/comms/history` | Full message log |
| `/mapping` | Mapping submenu |
| `/mapping/position` | GPS coordinates display |
| `/mapping/cache` | Map tile cache info |
| `/network` | LoRa network status |
| `/settings` | Settings submenu |
| `/settings/radio` | Radio configuration |
| `/settings/wifi` | WiFi configuration |
| `/settings/node` | Node ID information |
| `/storage` | Storage submenu |
| `/storage/info` | SD card details |
| `/storage/logs` | View log files |
| `/diagnostics` | System diagnostics |

### Color Scheme

- **Primary**: #0f0 (Terminal green)
- **Secondary**: #0a0 (Dark green)
- **Background**: #000 (Black)
- **Panel BG**: #001a00 (Very dark green)
- **Warning**: #ff0 (Yellow)
- **Error**: #f00 (Red)

### Helper Function

`String getPageHeader(String title)` - Generates consistent page structure with:
- HTML boilerplate
- Complete CSS styling
- Tactical header with title
- Navigation framework

### Integration with Existing Code

The new menu system works with your existing endpoints:
- `/api/status` - JSON status API
- `/api/messages` - Message list API
- `/send?msg=` - Send LoRa message
- `/gps/track` - Download GPX file
- `/files` - File browser (existing)

### Original Design Elements

This interface is completely original:
- Custom grid-based layout
- Unique navigation card style
- Original icon combinations
- ShadowLink-specific branding
- Custom tactical aesthetic
- Generic professional terminology

**No copyright infringement** - inspired by tactical UI design principles but completely independent implementation.

### Next Steps

1. Include `WebServer_Menu.h` in main .ino file
2. Replace `setupWebServer()` call with `setupWebServerWithMenu()`
3. Compile and flash firmware
4. Access web interface at device IP or `shadowlink.local`
5. Navigate through hierarchical menu system

### Testing Checklist

- [ ] Main menu loads and displays 6 sections
- [ ] Communications submenu accessible
- [ ] Message send function works
- [ ] Network monitor updates real-time
- [ ] GPS position displays correctly
- [ ] Settings pages show current config
- [ ] Storage info shows SD card status
- [ ] Diagnostics shows system info
- [ ] All BACK buttons return to proper menu
- [ ] Mobile responsive design works

The system provides a professional, user-friendly tactical interface for your LoRa mesh network!
