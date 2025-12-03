# ShadowLink T-Pager (Arduino IDE)

This folder contains an Arduino sketch to build a minimal firmware for the LilyGo T-Pager (ESP32-S3 + SX1262) using RadioLib.

## Hardware Pins (T-Pager)
- SPI SCK: 5
- SPI MISO: 19
- SPI MOSI: 27
- LoRa CS/NSS: 18
- LoRa RST: 23
- LoRa DIO1: 33
- LoRa BUSY: 32
- Frequency: 915 MHz (adjust `LORA_FREQ` if needed)

## Arduino IDE Setup
1. Install Arduino IDE 2.x.
2. Boards Manager → Install "esp32" by Espressif Systems (2.0.14+ recommended).
3. Library Manager → Install "RadioLib" by Jan Gromeš.
4. File → Open → `arduino_sketch/ShadowLink_T_Pager/ShadowLink_T_Pager.ino`.
5. Tools → Board: select `ESP32S3 Dev Module`.
6. Tools suggested options (if available):
   - USB CDC On Boot: Enabled
   - USB Mode: Hardware CDC and JTAG
   - PSRAM: OPI PSRAM
   - Flash Size: 16MB (or your device's size)
   - CPU Speed: 240MHz (or default)
7. Connect the T-Pager via USB-C; select the COM port.
8. Sketch → Verify/Compile to test.
9. Upload to flash, or use Sketch → Export Compiled Binary to get a `.bin` in the sketch folder.

## Notes
- The sketch sends a heartbeat every 10s and prints received packets with RSSI/SNR.
- If you're outside the US, set `#define LORA_FREQ` to your regional frequency (e.g., 868.0 in EU).
- If you prefer PlatformIO, start a fresh ESP32-S3 Arduino project and copy this sketch’s logic into `src/main.cpp` with the same pins.
