# AI Handoff: ShadowLink T-Pager (ESP32-S3)

## Context Snapshot
- Hardware: LilyGo T-Pager (ESP32-S3), RM67162 AMOLED, SX1262 LoRa, BBQ10 QWERTY keyboard, rotary encoder.
- OS: Windows; Shell: PowerShell 5.1.
- Tooling: Python 3.11, `pyserial`, `esptool`; PlatformIO Core optional.
- Repo focus: Minimal UART heartbeat, power rails enable, and incremental display/keyboard bring-up.

## Workspace Layout (trimmed)
- `src/main.cpp`: Minimal heartbeat firmware (Serial @ 115200; power rails GPIO 38/45/46 high; backlight PWM on GPIO 15).
- `platformio.ini`: `[env:esp32s3]` Arduino build with USB CDC enabled.
- `scripts/monitor.py`: Python serial monitor; auto-selects COM or `--port COMx`.
- `scripts/flash_esptool.ps1`: Windows helper to flash `.pio\build\esp32s3\firmware.bin` via esptool.
- `README.md`: Windows-focused build/flash/monitor instructions.
- Removed desktop-only files: `CMakeLists.txt`, `Makefile`, bash scripts, and desktop unit test.

## What’s Done
- Streamlined repo for Windows workflow; added PowerShell flash script.
- Serial monitor script created and tested opening `COM6`.
- Minimal firmware prepared to validate UART and power rails.

## What’s Pending
- Confirm serial logs after flash ("UART test starting…", periodic "Tick").
- Build `.bin` via PlatformIO and flash to device, or flash an existing `.bin`.
- Iterate and lock pin mappings for display (RM67162 via QSPI) and BBQ10 keyboard (I2C), then re-enable higher-level features.

## Known Pin Candidates
- Power/backlight: `DISPLAY_PWR=38`, `DISPLAY_BL=15`, alternates `ALT_PWR1=45`, `ALT_PWR2=46`.
- I2C pairs to probe: `(SDA,SCL) = (6,7), (8,9), (1,2), (10,11), (20,21), (17,18)`; keyboard addr `0x1F`.
- Encoder: `A=3`, `B=4`, `SW=5`.
- Display QSPI candidates:
  - Set A: `SCK=47, CS=6, D0=18, D1=7, D2=48, D3=5, RST=17`
  - Set B: `SCK=36, CS=6, D0=35, D1=37, D2=38, D3=5, RST=17`
  - Set C: `SCK=47, CS=10, D0=11, D1=9, D2=13, D3=12, RST=17`

## Commands Cheatsheet
- List COM ports:
  ```powershell
  & "$Env:LocalAppData\Programs\Python\Python311\python.exe" -c "from serial.tools import list_ports; print([f'{p.device} | {p.description}' for p in list_ports.comports()])"
  ```
- Build (PlatformIO):
  ```powershell
  & "$Env:LocalAppData\Programs\Python\Python311\python.exe" -m pip install platformio --upgrade
  & "$Env:LocalAppData\Programs\Python\Python311\python.exe" -m platformio run -e esp32s3
  ```
- Flash (PowerShell helper):
  ```powershell
  powershell -ExecutionPolicy Bypass -File .\scripts\flash_esptool.ps1 -Port COM6 -Baud 921600 -BinPath ".pio\build\esp32s3\firmware.bin" -Erase
  ```
- Flash (esptool directly):
  ```powershell
  & "$Env:LocalAppData\Programs\Python\Python311\python.exe" -m esptool --port COM6 --chip esp32s3 --baud 921600 write_flash 0x0 ".pio\build\esp32s3\firmware.bin"
  ```
- Monitor:
  ```powershell
  & "$Env:LocalAppData\Programs\Python\Python311\python.exe" .\scripts\monitor.py
  ```

## Next Recommended Steps for AI
1. Ensure `.pio\build\esp32s3\firmware.bin` exists; if not, fix PlatformIO build (check `platformio.ini` and Arduino core version).
2. Flash and confirm serial output via `scripts/monitor.py`.
3. Reintroduce I2C scan + BBQ10 keyboard init; light keyboard backlight on detection.
4. Iterate Arduino_GFX RM67162 init across QSPI candidate mappings; draw color test on success.
5. Once display and keyboard work, re-enable LoRa stack and app logic incrementally.

## Gotchas
- If flashing fails (“Failed to connect”), enter download mode (hold BOOT, press RESET, release BOOT), lower baud (e.g., 460800), or try `erase_flash` first.
- COM port may change post-reset; re-run the monitor with `--port` explicitly.
- USB CDC flags in `platformio.ini` should match the Arduino-ESP32 core version; adjust if build errors reference USB.

## Status Signal
- Success criteria to advance: monitor shows boot log and periodic "Tick"; backlight toggles every ~2s.

---
This document is a focused handoff for rapid continuation. Prior broader desktop/test scaffolding was removed to simplify the firmware workflow on Windows.