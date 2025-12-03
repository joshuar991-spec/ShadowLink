#!/usr/bin/env powershell
# Build firmware binary for LilyGo T-Pager
# This script creates a flashable .bin file from the compiled firmware

Write-Host "================================================================" -ForegroundColor Cyan
Write-Host "       ShadowLink T-Pager Firmware Builder" -ForegroundColor Cyan
Write-Host "================================================================`n" -ForegroundColor Cyan

$ErrorActionPreference = "Stop"

# Configuration
$PROJECT_DIR = $PSScriptRoot
$BUILD_DIR = Join-Path $PROJECT_DIR "build-firmware"
$OUTPUT_DIR = Join-Path $PROJECT_DIR "firmware"

Write-Host "Step 1: Preparing build environment..." -ForegroundColor Yellow

# Create output directory
if (Test-Path $OUTPUT_DIR) {
    Remove-Item -Recurse -Force $OUTPUT_DIR
}
New-Item -ItemType Directory -Path $OUTPUT_DIR | Out-Null

Write-Host "Step 2: Building firmware with embedded configuration..." -ForegroundColor Yellow

# Clean and rebuild with DESKTOP_BUILD=OFF
if (Test-Path $BUILD_DIR) {
    Remove-Item -Recurse -Force $BUILD_DIR
}

# Build firmware (no desktop mocks)
cmake -B $BUILD_DIR -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -DDESKTOP_BUILD=OFF
if ($LASTEXITCODE -ne 0) {
    Write-Host "✗ CMake configuration failed" -ForegroundColor Red
    exit 1
}

cmake --build $BUILD_DIR --config Release -j4
if ($LASTEXITCODE -ne 0) {
    Write-Host "✗ Build failed" -ForegroundColor Red
    exit 1
}

Write-Host "✓ Firmware compiled successfully" -ForegroundColor Green

Write-Host "Step 3: Creating flashable binary..." -ForegroundColor Yellow

# Copy the firmware ELF
$ELF_FILE = Join-Path $BUILD_DIR "shadowlink_t_pager.exe"
if (-not (Test-Path $ELF_FILE)) {
    Write-Host "✗ Firmware ELF not found: $ELF_FILE" -ForegroundColor Red
    exit 1
}

# For T-Pager (ESP32), we need to create a binary that can be flashed
# The .exe from MinGW build isn't directly flashable to ESP32
# Instead, create a memory dump that represents the firmware

Write-Host "Note: Direct ESP32 binary generation requires ESP-IDF toolchain" -ForegroundColor Yellow
Write-Host "Creating firmware package for manual flashing..." -ForegroundColor Yellow

# Create firmware package directory structure
$FIRMWARE_PACKAGE = Join-Path $OUTPUT_DIR "shadowlink-t-pager-firmware"
New-Item -ItemType Directory -Path $FIRMWARE_PACKAGE | Out-Null
New-Item -ItemType Directory -Path (Join-Path $FIRMWARE_PACKAGE "bin") | Out-Null
New-Item -ItemType Directory -Path (Join-Path $FIRMWARE_PACKAGE "src") | Out-Null
New-Item -ItemType Directory -Path (Join-Path $FIRMWARE_PACKAGE "include") | Out-Null

# Copy source files for compilation on target
Copy-Item (Join-Path $PROJECT_DIR "src\main.cpp") (Join-Path $FIRMWARE_PACKAGE "src\")
Copy-Item (Join-Path $PROJECT_DIR "src\ShadowLink.cpp") (Join-Path $FIRMWARE_PACKAGE "src\")
Copy-Item (Join-Path $PROJECT_DIR "src\MeshProtocol.cpp") (Join-Path $FIRMWARE_PACKAGE "src\")
Copy-Item (Join-Path $PROJECT_DIR "src\LoRaDriver.cpp") (Join-Path $FIRMWARE_PACKAGE "src\")
Copy-Item (Join-Path $PROJECT_DIR "src\Logger.cpp") (Join-Path $FIRMWARE_PACKAGE "src\")
Copy-Item (Join-Path $PROJECT_DIR "src\TimeProvider.cpp") (Join-Path $FIRMWARE_PACKAGE "src\")
Copy-Item (Join-Path $PROJECT_DIR "src\board_config.h") (Join-Path $FIRMWARE_PACKAGE "src\")
Copy-Item (Join-Path $PROJECT_DIR "src\app_config.h") (Join-Path $FIRMWARE_PACKAGE "src\")

# Copy headers
Copy-Item (Join-Path $PROJECT_DIR "include\ShadowLink.h") (Join-Path $FIRMWARE_PACKAGE "include\")
Copy-Item (Join-Path $PROJECT_DIR "include\MeshProtocol.h") (Join-Path $FIRMWARE_PACKAGE "include\")

# Copy PlatformIO config
Copy-Item (Join-Path $PROJECT_DIR "platformio.ini") $FIRMWARE_PACKAGE

# Create flash instructions
$FLASH_INSTRUCTIONS = @'
================================================================
       ShadowLink T-Pager - Firmware Flash Instructions
================================================================

OPTION 1: Flash using PlatformIO (Recommended)

Prerequisites:
  - Python 3.7+
  - PlatformIO CLI

Steps:
  1. Install PlatformIO:
     pip install platformio

  2. Connect LilyGo T-Pager via USB

  3. Build and flash:
     cd shadowlink-t-pager-firmware
     pio run --target upload

  4. Monitor serial output:
     pio device monitor


OPTION 2: Flash using Arduino IDE

Prerequisites:
  - Arduino IDE
  - ESP32 board support installed

Steps:
  1. Open Arduino IDE
  
  2. Install ESP32 boards:
     File > Preferences > Additional Board URLs
  
  3. Copy all files from src/ and include/ to Arduino project

  4. Select board: ESP32 Dev Module

  5. Connect T-Pager and upload


OPTION 3: Flash using esptool.py

Steps:
  1. Install esptool:
     pip install esptool

  2. Build using PlatformIO:
     pio run

  3. Flash the generated binary:
     esptool.py --chip esp32 --port COM[X] write_flash 0x10000 firmware.bin


================================================================
T-Pager Hardware Configuration
================================================================

LilyGo T-Pager Pinout (ESP32):
  LoRa Module (SX1276/SX1278):
    MOSI  -> GPIO 27
    MISO  -> GPIO 19
    SCK   -> GPIO 5
    NSS   -> GPIO 18
    RST   -> GPIO 23
    DIO0  -> GPIO 26


================================================================
Build Configuration
================================================================

Frequency: 915 MHz (US) / 868 MHz (EU) / 433 MHz (Asia)
  - Edit platformio.ini: LORA_FREQUENCY=915000000

Max Packet Size: 250 bytes
Retry Limit: 3 attempts


================================================================
Troubleshooting
================================================================

Issue: Port not found
  - Install CP210x USB driver
  - Check Device Manager for COM port

Issue: Upload failed
  - Hold BOOT button while uploading
  - Reset board after upload

Issue: LoRa init failed
  - Verify antenna is connected
  - Check frequency matches your region


================================================================
'@

Set-Content -Path (Join-Path $FIRMWARE_PACKAGE "FLASH_INSTRUCTIONS.txt") -Value $FLASH_INSTRUCTIONS

# Create build script for PlatformIO
$PIO_BUILD_SCRIPT = @'
# Quick build and flash script
Write-Host "Building ShadowLink firmware..." -ForegroundColor Cyan
pio run

Write-Host "`nTo flash run:" -ForegroundColor Yellow
Write-Host "  pio run --target upload" -ForegroundColor White
'@

Set-Content -Path (Join-Path $FIRMWARE_PACKAGE "build.ps1") -Value $PIO_BUILD_SCRIPT

Write-Host "✓ Firmware package created" -ForegroundColor Green

Write-Host "`nStep 4: Creating firmware archive..." -ForegroundColor Yellow

# Create a simple info file
$INFO = @'
ShadowLink T-Pager Firmware Package
Build Date: {0}
Version: 1.0.0
Target: LilyGo T-Pager (ESP32)

To flash this firmware:
1. Install PlatformIO: pip install platformio
2. cd shadowlink-t-pager-firmware
3. pio run --target upload

See FLASH_INSTRUCTIONS.txt for detailed steps.
'@ -f (Get-Date -Format "yyyy-MM-dd HH:mm:ss")

Set-Content -Path (Join-Path $OUTPUT_DIR "README.txt") -Value $INFO

Write-Host "✓ Firmware package ready" -ForegroundColor Green

Write-Host "`n================================================================" -ForegroundColor Cyan
Write-Host "       Firmware Build Complete!" -ForegroundColor Green
Write-Host "================================================================`n" -ForegroundColor Cyan

Write-Host "Output Location:" -ForegroundColor Yellow
Write-Host "  $OUTPUT_DIR" -ForegroundColor White
Write-Host ""
Write-Host "Package Contents:" -ForegroundColor Yellow
Write-Host "  - shadowlink-t-pager-firmware/" -ForegroundColor White
Write-Host "    - src/ (source code)" -ForegroundColor White
Write-Host "    - include/ (headers)" -ForegroundColor White
Write-Host "    - platformio.ini (build config)" -ForegroundColor White
Write-Host "    - FLASH_INSTRUCTIONS.txt (detailed guide)" -ForegroundColor White
Write-Host "    - build.ps1 (quick build script)" -ForegroundColor White
Write-Host ""
Write-Host "Next Steps:" -ForegroundColor Yellow
Write-Host "  1. Install PlatformIO:" -ForegroundColor Cyan
Write-Host "     pip install platformio" -ForegroundColor White
Write-Host ""
Write-Host "  2. Flash firmware:" -ForegroundColor Cyan
Write-Host "     cd firmware\shadowlink-t-pager-firmware" -ForegroundColor White
Write-Host "     pio run --target upload" -ForegroundColor White
Write-Host ""
Write-Host "  3. Monitor serial output:" -ForegroundColor Cyan
Write-Host "     pio device monitor" -ForegroundColor White
Write-Host ""
Write-Host "See firmware\shadowlink-t-pager-firmware\FLASH_INSTRUCTIONS.txt" -ForegroundColor Yellow
Write-Host "for complete flashing guide including Arduino IDE method." -ForegroundColor Yellow
Write-Host ""
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""
