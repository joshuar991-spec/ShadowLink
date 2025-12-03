# Build firmware binary for LilyGo T-Pager
$ErrorActionPreference = "Stop"

Write-Host "================================================================" -ForegroundColor Cyan
Write-Host "       ShadowLink T-Pager Firmware Builder" -ForegroundColor Cyan
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""

# Configuration
$PROJECT_DIR = Split-Path $PSScriptRoot -Parent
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
    Write-Host "X CMake configuration failed" -ForegroundColor Red
    exit 1
}

cmake --build $BUILD_DIR --config Release -j4
if ($LASTEXITCODE -ne 0) {
    Write-Host "X Build failed" -ForegroundColor Red
    exit 1
}

Write-Host "OK Firmware compiled successfully" -ForegroundColor Green

Write-Host "Step 3: Creating flashable firmware package..." -ForegroundColor Yellow

# Create firmware package directory structure
$FIRMWARE_PACKAGE = Join-Path $OUTPUT_DIR "shadowlink-t-pager-firmware"
New-Item -ItemType Directory -Path $FIRMWARE_PACKAGE | Out-Null
New-Item -ItemType Directory -Path (Join-Path $FIRMWARE_PACKAGE "bin") | Out-Null
New-Item -ItemType Directory -Path (Join-Path $FIRMWARE_PACKAGE "src") | Out-Null
New-Item -ItemType Directory -Path (Join-Path $FIRMWARE_PACKAGE "include") | Out-Null

# Copy source files
$srcFiles = @("main.cpp", "ShadowLink.cpp", "MeshProtocol.cpp", "LoRaDriver.cpp", "Logger.cpp", "TimeProvider.cpp", "board_config.h", "app_config.h")
foreach ($file in $srcFiles) {
    $srcPath = Join-Path $PROJECT_DIR "src\$file"
    if (Test-Path $srcPath) {
        Copy-Item $srcPath (Join-Path $FIRMWARE_PACKAGE "src\")
    }
}

# Copy headers
$headerFiles = @("ShadowLink.h", "MeshProtocol.h")
foreach ($file in $headerFiles) {
    $headerPath = Join-Path $PROJECT_DIR "include\$file"
    if (Test-Path $headerPath) {
        Copy-Item $headerPath (Join-Path $FIRMWARE_PACKAGE "include\")
    }
}

# Copy PlatformIO config
$pioIni = Join-Path $PROJECT_DIR "platformio.ini"
if (Test-Path $pioIni) {
    Copy-Item $pioIni $FIRMWARE_PACKAGE
}

Write-Host "OK Source files copied" -ForegroundColor Green

# Create flash instructions
$instructions = "ShadowLink T-Pager - Firmware Flash Instructions

OPTION 1: Flash using PlatformIO (Recommended)

Prerequisites: Python 3.7+, PlatformIO CLI

Steps:
  1. Install PlatformIO: pip install platformio
  2. Connect LilyGo T-Pager via USB
  3. Build and flash: pio run --target upload
  4. Monitor output: pio device monitor

OPTION 2: Flash using Arduino IDE

Steps:
  1. Open Arduino IDE
  2. Install ESP32 board support
  3. Copy source files to Arduino project
  4. Select Board: ESP32 Dev Module
  5. Connect T-Pager and upload

T-Pager Configuration:
  Frequency: 915 MHz (US) / 868 MHz (EU) / 433 MHz (Asia)
  Edit platformio.ini to change: LORA_FREQUENCY=915000000

Troubleshooting:
  - Port not found: Install CP210x USB driver
  - Upload failed: Hold BOOT button while uploading
  - LoRa init failed: Check antenna connection and frequency

For complete documentation see project docs/ folder"

Set-Content -Path (Join-Path $FIRMWARE_PACKAGE "FLASH_INSTRUCTIONS.txt") -Value $instructions

# Create build script
$buildScript = "Write-Host 'Building ShadowLink firmware...' -ForegroundColor Cyan
pio run
Write-Host 'To flash: pio run --target upload' -ForegroundColor Yellow"

Set-Content -Path (Join-Path $FIRMWARE_PACKAGE "build.ps1") -Value $buildScript

# Create README
$readme = "ShadowLink T-Pager Firmware Package
Build Date: $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')
Version: 1.0.0
Target: LilyGo T-Pager (ESP32)

Quick Start:
1. Install PlatformIO: pip install platformio
2. cd shadowlink-t-pager-firmware
3. pio run --target upload

See FLASH_INSTRUCTIONS.txt for detailed steps."

Set-Content -Path (Join-Path $OUTPUT_DIR "README.txt") -Value $readme

Write-Host "OK Firmware package created" -ForegroundColor Green
Write-Host ""
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host "       Firmware Build Complete!" -ForegroundColor Green
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Output Location:" -ForegroundColor Yellow
Write-Host "  $OUTPUT_DIR"
Write-Host ""
Write-Host "Package Contents:" -ForegroundColor Yellow
Write-Host "  - shadowlink-t-pager-firmware/"
Write-Host "    - src/ (source code)"
Write-Host "    - include/ (headers)"
Write-Host "    - platformio.ini (build config)"
Write-Host "    - FLASH_INSTRUCTIONS.txt"
Write-Host "    - build.ps1"
Write-Host ""
Write-Host "Next Steps:" -ForegroundColor Yellow
Write-Host "  1. Install PlatformIO: pip install platformio"
Write-Host "  2. Flash firmware:"
Write-Host "     cd firmware\shadowlink-t-pager-firmware"
Write-Host "     pio run --target upload"
Write-Host "  3. Monitor: pio device monitor"
Write-Host ""
Write-Host "See FLASH_INSTRUCTIONS.txt for complete guide" -ForegroundColor Yellow
Write-Host ""
Write-Host "================================================================" -ForegroundColor Cyan
