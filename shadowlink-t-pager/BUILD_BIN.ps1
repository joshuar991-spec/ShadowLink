# One-click firmware builder - installs PlatformIO and generates .bin


Write-Host "================================================================" -ForegroundColor Cyan
Write-Host "   ShadowLink T-Pager - One-Click .bin Generator" -ForegroundColor Cyan
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""

# Check if Python is installed
try {
    $pythonVersion = python --version 2>&1
    Write-Host "Python found: $pythonVersion" -ForegroundColor Green
} catch {
    Write-Host "ERROR: Python not found!" -ForegroundColor Red
    Write-Host "Please install Python 3.7+ from python.org" -ForegroundColor Yellow
    Write-Host "Then run this script again." -ForegroundColor Yellow
    pause
    exit 1
}

Write-Host ""
Write-Host "Step 1: Installing/Updating PlatformIO..." -ForegroundColor Yellow
pip install -U platformio

if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: Failed to install PlatformIO" -ForegroundColor Red
    pause
    exit 1
}

Write-Host "OK PlatformIO ready" -ForegroundColor Green
Write-Host ""
Write-Host "Step 2: Building firmware binary..." -ForegroundColor Yellow

pio run --environment release

if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: Build failed" -ForegroundColor Red
    pause
    exit 1
}

Write-Host ""
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host "   Firmware Built Successfully!" -ForegroundColor Green
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""

$binFile = ".pio\build\release\firmware.bin"
if (Test-Path $binFile) {
    $size = (Get-Item $binFile).Length
    Write-Host ".bin file location:" -ForegroundColor Yellow
    Write-Host "  $binFile" -ForegroundColor White
    Write-Host ""
    Write-Host "File size: $([math]::Round($size/1KB, 2)) KB" -ForegroundColor Cyan
    Write-Host ""
    
    # Copy to easy-to-find location
    Copy-Item $binFile "shadowlink.bin" -Force
    Write-Host "Also copied to: .\shadowlink.bin (for easy access)" -ForegroundColor Green
    Write-Host ""
    Write-Host "Next steps:" -ForegroundColor Yellow
    Write-Host "  1. Copy shadowlink.bin to SD card: SD:\firmware\shadowlink.bin" -ForegroundColor White
    Write-Host "  2. Insert SD into T-Pager" -ForegroundColor White
    Write-Host "  3. Access launcher (long press center button)" -ForegroundColor White
    Write-Host "  4. Install Firmware > shadowlink.bin" -ForegroundColor White
} else {
    Write-Host "WARNING: .bin file not found at expected location" -ForegroundColor Yellow
    Write-Host "Check .pio\build\ folder for output" -ForegroundColor Yellow
}

Write-Host ""
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""
pause
