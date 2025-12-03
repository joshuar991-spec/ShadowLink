# Build ShadowLink firmware and prepare for SD card installation
# Auto-copies to SD card for T-Pager launcher firmware

param(
    [string]$SDDrive = "E:",  # Change to your SD card drive letter
    [string]$FirmwareName = "shadowlink.bin"
)

Write-Host "================================================================" -ForegroundColor Cyan
Write-Host "   ShadowLink Firmware - SD Card Builder" -ForegroundColor Cyan
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""

# Check if PlatformIO is available
if (-not (Get-Command pio -ErrorAction SilentlyContinue)) {
    Write-Host "ERROR: PlatformIO not found!" -ForegroundColor Red
    Write-Host "Install with: pip install platformio" -ForegroundColor Yellow
    exit 1
}

Write-Host "Step 1: Building firmware..." -ForegroundColor Yellow
pio run --environment release

if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: Build failed!" -ForegroundColor Red
    exit 1
}

Write-Host "OK Firmware built successfully" -ForegroundColor Green

$BinSource = ".pio\build\release\firmware.bin"

if (-not (Test-Path $BinSource)) {
    Write-Host "ERROR: Firmware binary not found at $BinSource" -ForegroundColor Red
    exit 1
}

$BinSize = (Get-Item $BinSource).Length
Write-Host "Firmware size: $([math]::Round($BinSize/1KB, 2)) KB" -ForegroundColor Cyan

Write-Host ""
Write-Host "Step 2: Preparing SD card..." -ForegroundColor Yellow

# Check if SD card exists
if (-not (Test-Path $SDDrive)) {
    Write-Host "WARNING: SD card not found at $SDDrive" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "Manual steps:" -ForegroundColor Cyan
    Write-Host "  1. Insert SD card" -ForegroundColor White
    Write-Host "  2. Copy $BinSource" -ForegroundColor White
    Write-Host "     to SD:\firmware\$FirmwareName" -ForegroundColor White
    Write-Host ""
    
    # Save to local firmware folder instead
    $LocalFirmware = "firmware-sd-card"
    if (-not (Test-Path $LocalFirmware)) {
        New-Item -ItemType Directory -Path $LocalFirmware | Out-Null
    }
    
    Copy-Item $BinSource "$LocalFirmware\$FirmwareName"
    Write-Host "Firmware saved locally:" -ForegroundColor Green
    Write-Host "  $LocalFirmware\$FirmwareName" -ForegroundColor White
    Write-Host ""
    Write-Host "Copy this file to SD card: /firmware/$FirmwareName" -ForegroundColor Yellow
    exit 0
}

# Create firmware folder on SD
$SDFirmwareDir = Join-Path $SDDrive "firmware"
if (-not (Test-Path $SDFirmwareDir)) {
    New-Item -ItemType Directory -Path $SDFirmwareDir | Out-Null
    Write-Host "Created folder: $SDFirmwareDir" -ForegroundColor Cyan
}

# Copy firmware to SD card
$SDDestination = Join-Path $SDFirmwareDir $FirmwareName
Copy-Item $BinSource $SDDestination -Force

Write-Host "OK Firmware copied to SD card" -ForegroundColor Green
Write-Host "Location: $SDDestination" -ForegroundColor Cyan

# Verify copy
$CopiedSize = (Get-Item $SDDestination).Length
if ($CopiedSize -eq $BinSize) {
    Write-Host "OK Verification passed" -ForegroundColor Green
} else {
    Write-Host "WARNING: File size mismatch!" -ForegroundColor Yellow
    Write-Host "Original: $BinSize bytes" -ForegroundColor White
    Write-Host "Copied: $CopiedSize bytes" -ForegroundColor White
}

Write-Host ""
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host "   Firmware Ready for T-Pager Installation!" -ForegroundColor Green
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Next steps:" -ForegroundColor Yellow
Write-Host "  1. Safely eject SD card" -ForegroundColor White
Write-Host "  2. Insert SD into T-Pager" -ForegroundColor White
Write-Host "  3. Access launcher firmware" -ForegroundColor White
Write-Host "     (Usually: Long press center button)" -ForegroundColor Gray
Write-Host "  4. Select: Install Firmware" -ForegroundColor White
Write-Host "  5. Choose: /firmware/$FirmwareName" -ForegroundColor White
Write-Host "  6. Confirm and wait for flash to complete" -ForegroundColor White
Write-Host "  7. Device will auto-reboot" -ForegroundColor White
Write-Host ""
Write-Host "File location on SD: /firmware/$FirmwareName" -ForegroundColor Cyan
Write-Host "File size: $([math]::Round($BinSize/1KB, 2)) KB" -ForegroundColor Cyan
Write-Host ""
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""
