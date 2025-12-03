# ShadowLink
ShadowLink is a lightweight, high-performance mesh communication system designed for the **LilyGo T-Pager** (ESP32-S3).  
Inspired by Meshtastic and MeshCore, ShadowLink focuses on:
- Fast peer discovery
- Optimized LoRa routing
- Native support for the T-Pager keyboard + screen
- Optional ATAK plugin support

## Features
- 🚀 Custom LoRa mesh stack (ShadowLinkMesh)
- ⌨️ Full T-Pager keyboard support
- 📡 Auto-routing + link monitoring
- 🔌 Modular architecture for future expansions
- 🛰️ ATAK plugin integration (optional)

## Firmware Options
ShadowLink supports both **PlatformIO** and **Arduino** environments.  
Choose whichever fits your workflow.

### PlatformIO
`/firmware/platformio/`

### Arduino
`/firmware/arduino/`

## Hardware Support
This repository includes:
- T-Pager pinout documentation
- Reverse-engineered keyboard matrix info
- Known firmware and schematic inconsistencies

## License
Licensed under the **MIT License**.
