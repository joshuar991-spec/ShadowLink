# Changelog

## 2025-12-03 — Pause & Streamline
- Streamlined repository for Windows firmware workflow:
  - Removed desktop-only build files: `CMakeLists.txt`, `Makefile`
  - Removed bash scripts: `scripts/build_and_generate_bin.sh`, `scripts/flash_bin.sh`
  - Removed desktop unit test: `test/test_shadowlink.cpp`
- Added Windows PowerShell flash helper: `scripts/flash_esptool.ps1`
- Created Python serial monitor: `scripts/monitor.py` (auto COM detection; `--port` override)
- Updated `README.md` with Windows build/flash/monitor steps
- Added AI handoff document: `docs/AI_HANDOFF.md` (context, commands, next steps)

### Current Status
- Serial monitor opens `COM6`; awaiting consistent firmware logs.
- Minimal heartbeat firmware in `src/main.cpp` enabling power rails and backlight PWM.
- PlatformIO env `[env:esp32s3]` configured in `platformio.ini`.

### Next Steps (when resuming)
1. Build `.pio/build/esp32s3/firmware.bin` via PlatformIO and flash using `flash_esptool.ps1`.
2. Confirm serial output ("UART test starting…", periodic "Tick").
3. Iterate display (RM67162) QSPI pin mappings and BBQ10 keyboard I2C pairs; bring up visual test and keyboard backlight.
4. Re-enable LoRa + higher-level app features incrementally once hardware baseline is confirmed.

---
Tag suggestion: `pause-2025-12-03` after committing these changes.