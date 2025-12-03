# ShadowLink Web Menu System - Implementation Guide

## Complete Hierarchical Menu Structure

This document describes the menu system inspired by tactical communication interfaces without copyright infringement.

### Menu Hierarchy

```
MAIN MENU (/)
├── COMMUNICATIONS (/comms)
│   ├── TRANSMIT (/comms/send)
│   ├── MONITOR (/comms/monitor)
│   └── MESSAGE LOG (/comms/history)
│
├── MAPPING & GPS (/mapping)
│   ├── POSITION (/mapping/position)
│   ├── EXPORT TRACK (/gps/track - already exists)
│   └── MAP CACHE (/mapping/cache)
│
├── MESH NETWORK (/network)
│   └── Status display (single page)
│
├── SETTINGS (/settings)
│   ├── RADIO CONFIG (/settings/radio)
│   ├── WIFI SETUP (/settings/wifi)
│   └── NODE ID (/settings/node)
│
├── DATA STORAGE (/storage)
│   ├── FILE BROWSER (/files - already exists)
│   ├── SYSTEM LOGS (/storage/logs)
│   └── STORAGE INFO (/storage/info)
│
└── DIAGNOSTICS (/diagnostics)
    └── System test & status (single page)
```

### Design Elements (Non-Infringing)

**Visual Style:**
- Tactical dark theme: Black background (#000) with terminal green (#0f0)
- Monospace font: Courier New
- Grid-based card layout for navigation
- Pulse animations on borders
- Scan line effects
- Glowing text shadows

**UI Components:**
- Large clickable navigation cards with icons
- Status bar showing: NODE ID, FREQUENCY, SD STATUS, GPS STATUS
- Consistent "BACK" buttons for navigation
- Terminal-style message displays

**Functionality:**
- Real-time message monitoring
- Message transmission interface
- GPS position display
- System diagnostics
- File browser
- Configuration viewers

### Key Differences from Blackout Comms

1. **Layout**: Uses CSS Grid instead of specific proprietary layouts
2. **Navigation**: Card-based menu system with icons and descriptions
3. **Terminology**: Uses "ShadowLink" branding and generic tactical terms
4. **Iconography**: Standard Unicode/emoji icons
5. **Color scheme**: Terminal green (#0f0) on black - common tactical aesthetic
6. **Features**: Tailored for LoRa mesh networking, not satellite comms

### Implementation Notes

The menu system is implemented in `setupWebServer()` with these routes:

**Main Navigation:**
- `/` - Main menu with 6 primary sections
- Each section links to submenu or detail page

**Communications Section:**
- `/comms` - Communications submenu
- `/comms/send` - Message transmission form
- `/comms/monitor` - Real-time traffic monitor
- `/comms/history` - Full message log viewer

**Mapping Section:**
- `/mapping` - Mapping submenu
- `/mapping/position` - Current GPS coordinates
- `/mapping/cache` - View cached map tiles
- `/gps/track` - Download GPX (existing)

**Network Section:**
- `/network` - LoRa radio status and configuration display

**Settings Section:**
- `/settings` - Settings submenu
- `/settings/radio` - Radio parameters
- `/settings/wifi` - WiFi configuration
- `/settings/node` - Node ID information

**Storage Section:**
- `/storage` - Storage submenu
- `/storage/info` - SD card information
- `/storage/logs` - View log files
- `/files` - File browser (existing)

**Diagnostics Section:**
- `/diagnostics` - System test page with radio check button

### Helper Function

`String getPageHeader(String title)` - Generates consistent page headers with:
- HTML structure
- Complete CSS styling
- Navigation framework
- Title display

This creates a professional, user-friendly tactical interface that is original and non-infringing.
