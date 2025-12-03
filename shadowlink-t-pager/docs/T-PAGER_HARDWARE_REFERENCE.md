# LilyGo T-Pager Hardware Reference

Complete GPIO pinout and hardware specifications for the LilyGo T-Pager (ESP32-S3 variant).

---

## Features / Params

- SOC: Espressif ESP32-S3
- Flash: 16MB (QSPI)
- PSRAM: 8MB (QSPI)
- GNSS: u-blox MIA-M10Q (see "GPS Module" in GPIO Pinout)
- LoRa: Semtech SX1262 (see "LoRa (SX1262) - SPI Interface")
- NFC: STMicroelectronics ST25R3916 (see "NFC - SPI Interface")
- Smart sensor (IMU): Bosch BHI260AP (see "Additional Sensors & ICs")
- Real-Time Clock: NXP PCF85063A (see "Additional Sensors & ICs")
- Battery Charger: Texas Instruments BQ25896 (see "Additional Sensors & ICs")
- Battery Gauge: Texas Instruments BQ27220 (see "Additional Sensors & ICs")
- Haptic Driver: Texas Instruments DRV2605 (see "Additional Sensors & ICs")
- Audio Codec: Everest Semi ES8311 (see "Audio Codec - I2S Interface")
- GPIO Expander: XINLUDA XL9555 (see "Additional Sensors & ICs")
- I2C Keyboard Controller: Texas Instruments TCA8418 (see "Keyboard (BBQ10 QWERTY) - I2C Interface")
- Audio Power Amplifier: Nsiway NS4150B (3W Class D) (see "Audio Codec - I2S Interface")
- Display Backlight Driver: AW9364 (16-level LED driver) (see "Display (ST7796)" section)
- SD Card Socket: Supported, up to 32GB (FAT32) (see "External Interfaces")
- External Low-Speed Clock Crystal: Present

**Important Notes:**
- SD Card Format: Only FAT format is supported; select FAT/FAT32 accordingly.
- NFC (ST25R3916): No integrated capacitive presence sensor; reader must be powered to read cards.
- ESP32-S3 Memory: Uses external QSPI Flash and PSRAM (not built-in).

---

## Core Hardware

### Microcontroller
- **Chip:** ESP32-S3 (Dual-core Xtensa LX7)
- **Flash:** 8MB (typical)
- **PSRAM:** 2MB (typical)
- **USB:** Native USB-CDC (no CP2102 needed)
- **Operating Voltage:** 3.3V
- **Input Voltage:** 5V via USB-C or battery

### LoRa Module
- **Chip:** Semtech SX1262
- **Frequency:** 915 MHz (US) / 868 MHz (EU) / 433 MHz (other)
- **Max Output Power:** +22 dBm
- **Sensitivity:** -148 dBm @ SF12 BW125
- **Range:** Up to 15km line-of-sight

**SX126x Capabilities & Features:**
- Supports LoRa and Long Range FHSS modulations for LPWAN, and (G)FSK for legacy use cases
- Designed for LoRaWAN physical layer compliance (LoRa Alliance)
- Continuous frequency coverage: 150 MHz – 960 MHz (major sub‑GHz ISM bands)
- Typical RX current: ~4.6 mA (low‑power receive)
- Integrated DC‑DC converter and LDO for efficiency
- Programmable bit rate: up to 62.5 kbps (LoRa), 300 kbps (FSK)
- High sensitivity down to −148 dBm; 170 dB maximum link budget (SX1262/68)
- 88 dB blocking immunity at 1 MHz offset; 19 dB co‑channel rejection in LoRa mode
- Modulations: FSK, GFSK, MSK, GMSK, LoRa, Long Range FHSS
- Built‑in bit synchronizer for clock recovery
- Automatic Channel Activity Detection (CAD) with ultra‑fast AFC
- Regulatory targets: ETSI EN 300 220, FCC Part 15, ARIB T‑108, China requirements

**SX126x Block Diagram (Overview):**
The radio architecture consists of:
- Analog Front End & Data Conversion: Matching + LPF, LNA, Mixer, ADC, PA, PLL, OSC
- Digital Modems: LoRa Modem and FSK Modem
- Protocol/Buffer: Protocol Engine and Data Buffer
- Power Blocks: DC‑DC and LDO regulators
- Interface: SPI host interface

This illustrates the RF signal path (LNA→Mixer→ADC) feeding the selected modem (LoRa/FSK), with control and buffering handled by the protocol engine, and on‑chip power management (DC‑DC/LDO) for efficiency.

### Display
- **Type:** LCD (ST7796 controller)
- **Size:** 2.33" diagonal
- **Resolution:** 480×222 pixels
- **Interface:** SPI
- **Colors:** 65K (16-bit RGB565)
- **Brightness Control:** PWM backlight

### Keyboard
- **Model:** Solder Party BBQ10 Keyboard
- **Interface:** I2C
- **Address:** 0x1F
- **Features:** QWERTY layout, integrated trackpad, RGB backlight
- **Firmware:** Microchip PIC16F1847

### Rotary Encoder
- **Type:** Quadrature encoder with push button
- **Detents:** 20 per revolution (typical)
- **Interface:** Direct GPIO (digital)

### GPS (Optional)
- **Interface:** UART (Serial2)
- **Baud Rate:** 9600 (NMEA standard)
- **Protocol:** NMEA 0183
- **Supported Modules:** u-blox NEO-6M/7M/8M, Quectel L76, etc.

### SD Card
- **Interface:** SPI (shared with LoRa)
- **Format:** FAT32 recommended
- **Max Size:** 32GB (FAT32 limit), higher with exFAT
- **Speed Class:** Class 10 or UHS-1 recommended

### Battery
- **Type:** Li-Po single cell
- **Voltage:** 3.7V nominal (4.2V max, 3.0V cutoff)
- **Capacity:** 1000-2000mAh typical
- **Charging:** Onboard USB-C charging circuit
- **Protection:** Over-charge, over-discharge, over-current

---

## Complete GPIO Pinout

### LoRa (SX1262) - SPI Interface
```
Pin Function  | GPIO  | Description
------------- | ----- | ------------------------------------
MOSI          | IO34  | Master Out Slave In (data to LoRa)
MISO          | IO33  | Master In Slave Out (data from LoRa)
SCK           | IO35  | SPI Clock (shared with NFC)
CS/NSS        | IO36  | Chip Select (active low)
RESET         | IO47  | Reset (active low)
INT/DIO1      | IO14  | Digital I/O 1 (IRQ)
BUSY          | IO48  | Busy indicator (LoRa processing)
```

**Notes:**
- SPI bus shared with NFC module
- DIO1 triggers interrupts for TX/RX events
- BUSY must be LOW before sending commands
- 2.4GHz LoRa antenna (LR1121 Version only)
- Sub-GHz antenna: 433/868/915/920MHz

### NFC - SPI Interface
```
Pin Function  | GPIO  | Description
------------- | ----- | ------------------------------------
MOSI          | IO34  | Data In (shared with LoRa)
MISO          | IO33  | Data Out (shared with LoRa)
SCK           | IO35  | SPI Clock (shared with LoRa)
CS            | IO39  | Chip Select (active low)
INT           | IO05  | Interrupt
```

**Notes:**
- Shares SPI bus with LoRa via separate CS
- Near Field Communication for contactless

### GPS Module (GN55 MIA-M10Q) - UART Interface
```
Pin Function  | GPIO  | Description
------------- | ----- | ------------------------------------
TX (from GPS) | IO12  | Transmit data from GPS
RX (to GPS)   | IO04  | Receive data to GPS
PPS           | IO13  | Pulse Per Second timing signal
```

**Notes:**
- Connected to UART (Serial or Serial1)
- 9600 baud, 8N1 (NMEA standard)
- PPS for precise timing synchronization
- 3.3V logic level

### Display (ST7796 LCD 2.33\" 480×222) - SPI Interface
```
Pin Function  | GPIO  | Description
------------- | ----- | ------------------------------------
MOSI          | IO34  | SPI Data (shared with LoRa/NFC)
MISO          | IO33  | SPI Data (shared with LoRa/NFC)
SCK           | IO35  | SPI Clock (shared with LoRa/NFC)
DC            | IO37  | Data/Command select
CS            | IO38  | Chip Select (REQUIRED)
BL            | IO42  | Backlight PWM control (AW9364 driver)
RST           | N/C   | Reset (not connected on hardware)
```

**Verified Working Configuration:**
- **Resolution:** 480×222 pixels (landscape)
- **Color:** RGB565 16-bit, big-endian (high byte first)
- **SPI Speed:** 40 MHz, MODE0
- **MADCTL:** `0x68` (MX=0, MY=1, MV=1, BGR=1) for landscape + BGR order
- **Row Offset:** 50 (add to RASET start address)
- **Active Display Area:** X: 0-479, Y: 0-220 (use these bounds for all drawing)
- **CS Control:** GPIO38 is CRITICAL - must be controlled manually (not tied low)

**Init Sequence:**
```cpp
SLPOUT (0x11) + 120ms delay       // Exit sleep mode
COLMOD (0x3A, 0x55)               // RGB565 16-bit color
MADCTL (0x36, 0x68)               // Landscape BGR orientation
INVOFF (0x20)                     // Inversion off
DISPON (0x29) + 50ms delay        // Display on
```

**Important Notes:**
- CS=GPIO38 is REQUIRED and must be controlled via GPIO (not SPI hardware CS)
- All RASET window coordinates must add row offset 50
- TFT_eSPI library init conflicts with this config - use raw SPI only
- Shares SPI bus with LoRa/NFC; ensure proper CS control for all devices
- Backlight controlled via GPIO42 PWM (0-255), no XL9555 enable needed

### Keyboard (BBQ10 QWERTY) - I2C Interface
```
Pin Function  | GPIO  | Description
------------- | ----- | ------------------------------------
SDA           | IO03  | I2C Data
SCL           | IO02  | I2C Clock
INT           | IO06  | Interrupt (key press detection)
```

**I2C Address:** `0x1F`

**Notes:**
- Confirmed pins from official pinmap
- 100kHz or 400kHz I2C speed
- INT triggers on key press for efficient polling
- Integrated RGB backlight via I2C commands

### Rotary Encoder - Direct GPIO
```
Pin Function  | GPIO  | Description
------------- | ----- | ------------------------------------
A             | IO40  | Encoder phase A (with interrupt)
B             | IO41  | Encoder phase B (with interrupt)
Center        | IO07  | Push button switch (active low)
```

**Notes:**
- Configure as INPUT_PULLUP
- Attach interrupts to A and B for quadrature decoding
- Center button (LOW when pressed)
- Typical detent spacing: 20 per rotation

### Audio Codec - I2S Interface
```
Pin Function  | GPIO  | Description
------------- | ----- | ------------------------------------
WS            | IO18  | Word Select (LRCLK)
SCK           | IO11  | Bit Clock (BCLK)
MCLK          | IO10  | Master Clock
D-OUT         | IO45  | Data Out (from codec)
D-IN          | IO17  | Data In (to codec)
```

**Notes:**
- Audio codec for voice/sound features
- Standard I2S digital audio interface

### Additional Sensors & ICs
```
Device/IC              | Interface | Address/Pins
--------------------- | --------- | --------------------------------
Battery Gauge         | I2C       | BQ27220 @ SDA:IO03, SCL:IO02
Battery Charger       | I2C       | BQ25896 @ SDA:IO03, SCL:IO02
Haptic Motor Driver   | I2C       | DRV2605 @ SDA:IO03, SCL:IO02
Real-Time Clock       | I2C       | RTC INT: IO01
IMU (6-axis)          | SPI/I2C   | BHI260 INT: IO08
```

**Notes:**
- Battery management ICs share I2C bus with keyboard
- Haptic driver provides vibration feedback
- RTC for timekeeping when powered off
- IMU for motion sensing (accelerometer + gyroscope)

---

## Pin Mapping Candidates (Unverified)

### Display SPI Pins (ST7796)
```
Standard SPI interface requires: MOSI, SCK, CS, DC, RST
Power/Backlight: PWR=38, BL=15 (confirmed)
Data pins: To be determined via testing
```

### I2C Keyboard - Alternate Pairs
```
Primary: SDA=6, SCL=7
Alt 1:   SDA=8, SCL=9
Alt 2:   SDA=1, SCL=2
Alt 3:   SDA=10, SCL=11
Alt 4:   SDA=20, SCL=21
Alt 5:   SDA=17, SCL=18
```

**Strategy:**
- Probe each I2C pair with bus scan (address 0x1F)
- Test display SPI pins with ST7796 driver (TFT_eSPI or Arduino_GFX)
- Lock confirmed pins in board_config.h

---

## SPI Bus Sharing

The T-Pager shares a single SPI bus between LoRa, NFC, and Display:

```
Shared Pins: SCK (IO35), MOSI (IO34), MISO (IO33)
Device Select: LoRa CS (IO36), NFC CS (IO39), Display DC (IO37)
```

**Best Practices:**
- Initialize SPI once: `SPI.begin(IO35, IO33, IO34)` (SCK, MISO, MOSI)
- Use separate CS pins to multiplex devices
- Set LoRa CS HIGH before NFC operations
- Set NFC CS HIGH before LoRa operations
- Display may not use CS; controlled via DC pin
- RadioLib handles LoRa CS automatically

---

## Initialization Order

Recommended boot sequence:

```
1. Serial.begin(115200)           // Enable debug output
2. delay(100)                     // Let serial stabilize
3. ledcSetup(0, 5000, 8)         // Backlight PWM setup (IO42)
4. ledcAttachPin(42, 0)          // Attach backlight to channel 0
5. ledcWrite(0, 128)             // Set 50% brightness
6. Wire.begin(3, 2)              // I2C for keyboard (SDA=IO03, SCL=IO02)
7. keyboard.begin()              // Init BBQ10 keyboard
8. pinMode(ENCODER_*, INPUT_PULLUP) // Encoder pins (IO40, IO41, IO07)
9. attachInterrupt(...)          // Encoder ISRs
10. SPI.begin(35, 33, 34)         // SPI for LoRa/NFC/Display (SCK, MISO, MOSI)
11. // Init GPS Serial             // GPS on Serial (TX=IO12, RX=IO04, 9600 baud)
12. radio.begin(915.0)            // Init SX1262 LoRa (CS=IO36)
13. // Display init (SPI)          // ST7796 init (DC=IO37, backlight=IO42)
```

## External Interfaces

Top, bottom, and back view features based on the official device photos:

- Expansion Port (2.54mm 2×8, NRF24L01-adapted):
  - Pins labeled: SCL, SDA, MISO, SCK, TX, GND, 5V, CE, GPIO9, MOSI, RX, 3.3V
  - Notes:
    - Provides mixed signal and power rails suitable for add-on modules like NRF24L01.
    - `CE` and `GPIO9` are board-level control lines for RF modules; map usage in firmware as needed.
    - Ensure voltage compatibility: both `5V` and `3.3V` rails are present.
  - Pin-to-GPIO mapping (screen facing up):
    - SCL → ESP32-S3 `GPIO2`
    - SDA → ESP32-S3 `GPIO3`
    - MISO → ESP32-S3 `GPIO33`
    - MOSI → ESP32-S3 `GPIO34`
    - SCK → ESP32-S3 `GPIO35`
    - TX → ESP32-S3 `GPIO43`
    - RX → ESP32-S3 `GPIO44`
    - CE → XL9555 `GPIO9`
    - GND, 5V, 3.3V → Power rails

  - NRF24L01 shield signal mapping and behavior:
    - CE (XL9555 `GPIO9`): Shield Tx/Rx control; LOW = Rx, HIGH = Tx
    - TX (`GPIO43`): Shield CE pin
    - RX (`GPIO44`): Shield CS pin
    - MISO (`GPIO33`): Shield MISO pin
    - MOSI (`GPIO34`): Shield MOSI pin
    - SCK (`GPIO35`): Shield SCK pin
    - SDA (`GPIO3`): No connect on shield
    - SCL (`GPIO2`): No connect on shield

- Bottom Edge:
  - TF (microSD) card slot
  - USB Type‑C port (power, programming)
  - Three buttons: Power, Boot, Reset

  - Button behavior and ports:
    - Reset (RST): Click to reset the device; not programmable or controllable from firmware.
    - Boot (GPIO0): Custom user button; also used to enter download mode when held during reset.
    - Power: Valid only when the device is off; cannot be customized or program-controlled.
    - SD Socket: Supports up to 32GB SD memory card (FAT32).
    - USB‑C: Used for charging and programming. Can be configured to power external devices via the adapter.
    - Device Shutdown: Device can only shut down when USB is not connected.
    - Power (PWR) Behavior: When device is off, press for ~1 second to wake. Not usable for programming or custom control.

- Back View:
  - Dual LoRa antenna mounts
  - 1/4 inch tripod mount
  - M2×2.5 ×4 screw points

These external interfaces complement the internal GPIO pinmap documented above. Use the USB‑C for flashing and serial monitoring, the Boot/Reset buttons for entering download mode, and the expansion header for prototyping with compatible modules.

---

## Power Consumption (Typical)

| Mode                     | Current  | Notes                    |
|--------------------------|----------|--------------------------|
| Deep Sleep               | ~10 µA   | RTC + wake sources only  |
| Light Sleep (no WiFi)    | ~800 µA  | CPU halted, peripherals on |
| Idle (WiFi off)          | ~30 mA   | CPU active, no TX        |
| LoRa RX                  | ~15 mA   | Receive mode             |
| LoRa TX (+20 dBm)        | ~120 mA  | Peak transmit current    |
| Display Active           | ~20 mA   | AMOLED at 50% brightness |
| GPS Acquisition          | ~40 mA   | Active satellite search  |
| GPS Tracking             | ~25 mA   | After fix acquired       |

**Battery Life Estimates (1000mAh cell):**
- Continuous RX + display: ~10 hours
- TX every 60s + display: ~12 hours
- Deep sleep with periodic wake: weeks to months

---

### Power Consumption Reference

| Mode       | Wake-Up Mode | Current |
|------------|--------------|---------|
| DeepSleep  | BootButton   | 530 µA  |
| DeepSleep  | Timer        | 530 µA  |
| LightSleep | BootButton   | ~2.26 mA|
| Power OFF  | PowerButton  | 26 µA   |

Notes:
- Power OFF current applies when USB is not connected.
- BootButton refers to the `GPIO0` boot key behavior.
## Peripheral Details

### LoRa (SX1262) Registers & Commands
- **Library:** RadioLib (SX126x class)
- **Modulation:** LoRa, FSK, (G)FSK, OOK
- **Spreading Factor:** 5–12
- **Bandwidth:** 7.8 kHz – 500 kHz
- **Coding Rate:** 4/5, 4/6, 4/7, 4/8
- **Preamble:** Configurable length
- **CRC:** Automatic CRC-16
- **Max Payload:** 255 bytes

**Recommended Settings (Long Range):**
```cpp
radio.begin(915.0);
radio.setSpreadingFactor(12);
radio.setBandwidth(125.0);
radio.setCodingRate(8);
radio.setOutputPower(22);
radio.setSyncWord(0x12); // Private network
```

### BBQ10 Keyboard Commands
- **Library:** Solder Party BBQ10Keyboard
- **I2C Functions:**
  - `keyboard.begin()` - Initialize
  - `keyboard.keyCount()` - Check for keypresses
  - `keyboard.keyGet()` - Read key event
  - `keyboard.setBacklight(0.0–1.0)` - Control RGB backlight

**Key Event Structure:**
```cpp
BBQ10KeyEvent key = keyboard.keyGet();
key.key;    // ASCII character
key.state;  // STATE_PRESS, STATE_RELEASE, STATE_LONG_PRESS
```

### GPS NMEA Sentences
- **Library:** TinyGPSPlus
- **Common Sentences:**
  - `$GPGGA` - Fix data (lat, lon, altitude, satellites)
  - `$GPRMC` - Recommended minimum (position, speed, date/time)
  - `$GPVTG` - Track and ground speed

**Parsing Example:**
```cpp
while (gpsSerial.available()) {
  if (gps.encode(gpsSerial.read())) {
    if (gps.location.isValid()) {
      double lat = gps.location.lat();
      double lon = gps.location.lng();
    }
  }

### 6.5. GPS
- **Chip:** u-blox MIA-M10Q
- **Features:** Low-power GNSS; concurrent multi-constellation tracking (GPS/Galileo/BeiDou/GLONASS)
- **Interface:** UART (TX=IO12, RX=IO04), PPS=IO13
- **Notes:** Use 9600 baud NMEA; leverage PPS for precise timekeeping.

### 6.6. AI Sensor
- **Chip:** Bosch BHI260AP
- **Features:** AI-enabled IMU with embedded sensor fusion and custom algorithms
- **Interface:** I2C (shared bus) or SPI; INT=IO08
- **Notes:** Provides orientation, step counting, activity recognition; configure via Bosch library.

### 6.7. Audio
- **Chip:** Everest Semi ES8311
- **Features:** 24-bit audio, 8kHz–96kHz sample rates, low-power codec
- **Interface:** I2S (WS=IO18, SCK=IO11, MCLK=IO10, D-OUT=IO45, D-IN=IO17)
- **Notes:** Pair with NS4150B 3W Class-D amp for speaker output.

### 6.8. RTC
- **Chip:** NXP PCF85063A
- **Features:** Low-power real-time clock with power switching support
- **Interface:** I2C (shared bus), INT=IO01
- **Notes:** Maintain time during deep sleep; use INT for wake events.
}
```

### Display (ST7796)
- **Library:** TFT_eSPI or Arduino_GFX (ST7796 driver)
- **Resolution:** 480×222 pixels
- **Color:** RGB565 (16-bit)
- **Orientation:** Landscape via `setRotation()`
- **Commands:**
  - `begin()` - Initialize controller
  - `fillScreen(color)` - Clear to color
  - `drawPixel(x, y, color)` - Set single pixel
  - `drawLine()`, `drawRect()`, `drawCircle()` - Primitives
  - `setCursor()`, `print()` - Text rendering

**Init Example (TFT_eSPI):**
```cpp
#include <TFT_eSPI.h>
TFT_eSPI tft = TFT_eSPI();

void setup() {
  tft.init();
  tft.setRotation(1); // Landscape
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(10, 10);
  tft.setTextColor(TFT_WHITE);
  tft.println("Hello T-Pager!");
}
```

---

## Firmware Configuration Summary

### PlatformIO (platformio.ini)
```ini
[env:esp32s3]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino
upload_speed = 921600
monitor_speed = 115200
lib_deps =
  jgromes/RadioLib@^6.1.0
  tobozo/BBQ10Keyboard@^1.1.0
  Moonlight-Tec/Arduino_GFX@^1.4.8
  mikalhart/TinyGPSPlus@^1.0.3
build_flags =
  -D ARDUINO_USB_MODE=1
  -D ARDUINO_USB_CDC_ON_BOOT=1
```

### Arduino IDE Board Settings
- **Board:** "ESP32S3 Dev Module"
- **USB CDC On Boot:** "Enabled"
- **USB Mode:** "Hardware CDC and JTAG"
- **Flash Size:** "8MB"
- **Partition Scheme:** "Default 4MB with spiffs"
- **Upload Speed:** 921600
- **CPU Frequency:** 240MHz

---

## Debugging & Troubleshooting

### Serial Monitor Not Working
- Ensure USB CDC is enabled in board settings
- Use 115200 baud
- Press RESET after uploading firmware
- Check COM port in Device Manager (Windows)

### LoRa Not Transmitting/Receiving
- Verify SPI pins: SCK=5, MOSI=27, MISO=19
- Check CS=18, RST=23, DIO1=33, BUSY=32
- Confirm frequency matches regional regulations
- Test with RadioLib example sketches first
- Monitor BUSY pin (must be LOW before commands)

### Display Stays Black
- GPIO38 (DISPLAY_PWR) must be HIGH
- GPIO15 (DISPLAY_BL) PWM duty cycle > 0
- Confirm ST7796 SPI pin mapping (MOSI, SCK, CS, DC, RST)
- Check ST7796 init sequence timing
- Try TFT_eSPI with correct User_Setup configuration

### Keyboard Not Detected
- Scan I2C bus: `Wire.beginTransmission(0x1F); Wire.endTransmission()`
- Try alternate SDA/SCL pairs
- Check pull-up resistors (10kΩ typical)
- Verify keyboard module firmware is recent

### SD Card Not Mounting
- Format card as FAT32 (Windows: right-click → Format)
- Check CS=21 is set HIGH during LoRa operations
- Reduce SPI clock speed: `SD.begin(21, SPI, 4000000)`
- Test card in PC first to rule out hardware failure

### GPS No Fix
- Move outdoors with clear sky view
- Wait 30–120 seconds for cold start
- Check NMEA output: `Serial.println(gpsSerial.read())`
- Verify baud rate: 9600 (some modules use 115200)
- Connect GPS VCC to 3.3V or 5V per module spec

### Encoder Not Responding
- Verify INPUT_PULLUP mode on pins 3, 4, 5
- Check interrupt attachment: `attachInterrupt(digitalPinToInterrupt(3), ISR, CHANGE)`
- Use `volatile` variables in ISR
- Debounce in software if needed

---

## External Resources

- **LilyGo GitHub:** https://github.com/Xinyuan-LilyGO/T-Pager
- **RadioLib Docs:** https://github.com/jgromes/RadioLib
- **BBQ10Keyboard:** https://github.com/solderparty/bbq10kbd_i2c_sw
- **Arduino_GFX:** https://github.com/moononournation/Arduino_GFX
- **TinyGPSPlus:** https://github.com/mikalhart/TinyGPSPlus
- **ESP32-S3 Datasheet:** https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf
- **SX1262 Datasheet:** https://www.semtech.com/products/wireless-rf/lora-core/sx1262

---

## Revision History

- **2025-12-03:** Initial comprehensive reference compiled from existing codebase
- Pin candidates documented for display (QSPI) and keyboard (I2C)
- LoRa, GPS, SD card, encoder pins confirmed from working firmware

---

## Next Steps for Pin Locking

1. **I2C Keyboard Scan:**
   - Probe each candidate SDA/SCL pair
   - Detect BBQ10 at address 0x1F
   - Lock confirmed pair in `board_config.h`

2. **Display SPI Test:**
   - Determine ST7796 SPI pins (MOSI, SCK, CS, DC, RST)
   - Initialize with TFT_eSPI or Arduino_GFX ST7796 driver
   - Draw test pattern; verify visible output
   - Lock confirmed mapping

3. **Encoder Validation:**
   - Attach interrupts to GPIO 3, 4
   - Log rotation events
   - Test button press on GPIO 5

4. **Full Integration:**
   - Combine confirmed pins in single firmware
   - Test all peripherals concurrently
   - Document final pinout in this file

---

**This document serves as the definitive hardware reference for AI agents working on T-Pager firmware.**

---

## Free vs. Reserved GPIO Summary

| Name | GPIO Num | Free |
|------|----------|------|
| Custom Pin | GPIO9 (External 12-Pin socket) | ✅ |
| UART1 TX | 43 (External 12-Pin socket) | ✅ |
| UART1 RX | 44 (External 12-Pin socket) | ✅ |
| SDA | 3 | ❌ |
| SCL | 2 | ❌ |
| SPI MOSI | 34 | ❌ |
| SPI MISO | 33 | ❌ |
| SPI SCK | 35 | ❌ |
| SD CS | 21 | ❌ |
| SD MOSI | Shared with SPI bus | ❌ |
| SD MISO | Shared with SPI bus | ❌ |
| SD SCK | Shared with SPI bus | ❌ |
| Keyboard (TCA8418) SDA | Shared with I2C bus | ❌ |
| Keyboard (TCA8418) SCL | Shared with I2C bus | ❌ |
| Keyboard (TCA8418) Interrupt | 6 | ❌ |
| Keyboard Backlight | 46 | ❌ |
| Rotary Encoder A | 40 | ❌ |
| Rotary Encoder B | 41 | ❌ |
| Rotary Encoder Center | 7 | ❌ |
| RTC (PCF85063A) SDA | Shared with I2C bus | ❌ |
| RTC (PCF85063A) SCL | Shared with I2C bus | ❌ |
| RTC (PCF85063A) Interrupt | 1 | ❌ |
| NFC (ST25R3916) CS | 39 | ❌ |
| NFC (ST25R3916) Interrupt | 5 | ❌ |
| NFC (ST25R3916) MOSI | Shared with SPI bus | ❌ |
| NFC (ST25R3916) MISO | Shared with SPI bus | ❌ |
| NFC (ST25R3916) SCK | Shared with SPI bus | ❌ |
| Sensor (BHI260) Interrupt | 8 | ❌ |
| Sensor (BHI260) SDA | Shared with I2C bus | ❌ |
| Sensor (BHI260) SCL | Shared with I2C bus | ❌ |
| Audio Codec (ES8311) WS | 18 | ❌ |
| Audio Codec (ES8311) SCK | 11 | ❌ |
| Audio Codec (ES8311) MCLK | 10 | ❌ |
| Audio Codec (ES8311) data out | 45 | ❌ |
| Audio Codec (ES8311) data in | 17 | ❌ |
| Audio Codec (ES8311) SDA | Shared with I2C bus | ❌ |
| Audio Codec (ES8311) SCL | Shared with I2C bus | ❌ |
| GNSS (MIA-M10Q) TX | 12 | ❌ |
| GNSS (MIA-M10Q) RX | 4 | ❌ |
| GNSS (MIA-M10Q) PPS | 13 | ❌ |
| LoRa (SX1262/SX1280) SCK | Shared with SPI bus | ❌ |
| LoRa (SX1262/SX1280) MISO | Shared with SPI bus | ❌ |
| LoRa (SX1262/SX1280) MOSI | Shared with SPI bus | ❌ |
| LoRa (SX1262/SX1280) RESET | 47 | ❌ |
| LoRa (SX1262/SX1280) BUSY | 48 | ❌ |
| LoRa (SX1262/SX1280) CS | 36 | ❌ |
| LoRa (SX1262/SX1280) Interrupt | 14 | ❌ |
| Display CS | 38 | ❌ |
| Display MOSI | Shared with SPI bus | ❌ |
| Display MISO | Shared with SPI bus | ❌ |
| Display SCK | Shared with SPI bus | ❌ |
| Display DC | 37 | ❌ |
| Display RESET | Not Connected | ❌ |
| Display Backlight (16-Level) | 42 | ❌ |
| Gauge (BQ27220) SDA | Shared with I2C bus | ❌ |
| Gauge (BQ27220) SCL | Shared with I2C bus | ❌ |
| Charger (BQ25896) SDA | Shared with I2C bus | ❌ |
| Charger (BQ25896) SCL | Shared with I2C bus | ❌ |
| Haptic Driver (DRV2605) SDA | Shared with I2C bus | ❌ |
| Haptic Driver (DRV2605) SCL | Shared with I2C bus | ❌ |
| Expand (XL9555) SDA | Shared with I2C bus | ❌ |
| Expand (XL9555) SCL | Shared with I2C bus | ❌ |
| Expand (XL9555) GPIO0 | Haptic Driver Enable | ❌ |
| Expand (XL9555) GPIO1 | Audio Power Amplifier Enable | ❌ |
| Expand (XL9555) GPIO2 | Keyboard RESET | ❌ |
| Expand (XL9555) GPIO3 | LoRa Power supply Enable | ❌ |
| Expand (XL9555) GPIO4 | GNSS Power supply Enable | ❌ |
| Expand (XL9555) GPIO5 | NFC Power supply Enable | ❌ |
| Expand (XL9555) GPIO6 | Display RESET (No connect) | ❌ |
| Expand (XL9555) GPIO7 | GNSS RESET | ❌ |
| Expand (XL9555) GPIO10 | Keyboard Power supply Enable | ❌ |
| Expand (XL9555) GPIO11 | External 12-Pin socket | ✅ |
| Expand (XL9555) GPIO12 | SD Insert Detect | ❌ |
| Expand (XL9555) GPIO14 | SD Power supply Enable | ❌ |

---

## I2C Devices Address Map

| Device | 7-Bit Address | Share Bus |
|--------|----------------|-----------|
| Codec ES8311 | 0x18 | ✅ |
| IO Expander XL9555 | 0x20 | ✅ |
| Smart sensor BHI260AP | 0x28 | ✅ |
| Real-Time Clock PCF85063A | 0x51 | ✅ |
| PowerManage BQ25896 | 0x6B | ✅ |
| Gauge BQ27220 | 0x55 | ✅ |
| Keyboard TCA8418 | 0x34 | ✅ |
| Haptic driver DRV2605 | 0x5A | ✅ |

---

## Power Management Channels (XL9555)

| Channel | Peripherals |
|---------|-------------|
| GPIO0 | DRV2605 Enable |
| GPIO1 | Speaker |
| GPIO3 | LoRa |
| GPIO4 | GNSS |
| GPIO5 | NFC |
| GPIO8 | Keyboard |
| GPIO14 | SD Card |

---

## Electrical Parameters

| Feature | Details |
|---------|---------|
| USB-C Input Voltage | 3.9V–6V |
| USB-C Output Voltage | 4.55V–5.55V |
| USB-C Output Current | 0.5–1A |
| Charge Current | 0–3008mA (Programmable) |
| Battery Voltage | 3.7V |
| Battery Capacity | 1500mAh (5.55Wh) |
| Charge Temperature Range | 0–60°C |
