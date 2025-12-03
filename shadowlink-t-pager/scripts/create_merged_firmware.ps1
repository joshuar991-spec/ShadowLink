# Merge ESP32-S3 firmware components into a single flashable .bin for SD card installation
# Creates a combined binary at the correct flash offsets

$ErrorActionPreference = "Stop"

$BuildDir = ".\build_arduino"
$OutputFile = ".\ShadowLink-T-Pager-Firmware.bin"

# ESP32-S3 flash layout
$bootloaderOffset = 0x0000
$partitionsOffset = 0x8000
$appOffset = 0x10000

$bootloaderBin = Join-Path $BuildDir "ShadowLink_T_Pager.ino.bootloader.bin"
$partitionsBin = Join-Path $BuildDir "ShadowLink_T_Pager.ino.partitions.bin"
$appBin = Join-Path $BuildDir "ShadowLink_T_Pager.ino.bin"

# Verify all files exist
if (-not (Test-Path $bootloaderBin)) { throw "Bootloader not found: $bootloaderBin" }
if (-not (Test-Path $partitionsBin)) { throw "Partitions not found: $partitionsBin" }
if (-not (Test-Path $appBin)) { throw "App binary not found: $appBin" }

Write-Host "Merging firmware components into single .bin..."

# Create a 4MB image (can adjust size if needed)
$imageSize = 4 * 1024 * 1024  # 4MB
$image = New-Object byte[] $imageSize

# Fill with 0xFF (erased flash default)
for ($i = 0; $i -lt $imageSize; $i++) {
    $image[$i] = 0xFF
}

# Read and copy bootloader at offset 0x0000
$bootloaderData = [System.IO.File]::ReadAllBytes($bootloaderBin)
[Array]::Copy($bootloaderData, 0, $image, $bootloaderOffset, $bootloaderData.Length)
Write-Host "  Bootloader: $($bootloaderData.Length) bytes at 0x$($bootloaderOffset.ToString('X'))"

# Read and copy partitions at offset 0x8000
$partitionsData = [System.IO.File]::ReadAllBytes($partitionsBin)
[Array]::Copy($partitionsData, 0, $image, $partitionsOffset, $partitionsData.Length)
Write-Host "  Partitions: $($partitionsData.Length) bytes at 0x$($partitionsOffset.ToString('X'))"

# Read and copy app at offset 0x10000
$appData = [System.IO.File]::ReadAllBytes($appBin)
[Array]::Copy($appData, 0, $image, $appOffset, $appData.Length)
Write-Host "  Application: $($appData.Length) bytes at 0x$($appOffset.ToString('X'))"

# Write merged binary
$outputFullPath = Join-Path $PSScriptRoot "..\$OutputFile"
[System.IO.File]::WriteAllBytes($outputFullPath, $image)

$finalSize = (Get-Item $outputFullPath).Length
Write-Host ""
Write-Host "SUCCESS! Merged firmware created:"
Write-Host "  File: $OutputFile"
Write-Host "  Size: $([math]::Round($finalSize/1MB,2)) MB"
Write-Host ""
Write-Host "To flash via SD card or esptool:"
Write-Host "  esptool.py --chip esp32s3 --port COM5 write_flash 0x0 $OutputFile"
