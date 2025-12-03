param(
    [string]$Port = "COM6",
    [string]$Baud = "921600",
    [string]$BinPath = ".pio\build\esp32s3\firmware.bin",
    [switch]$Erase
)

$python = "$Env:LocalAppData\Programs\Python\Python311\python.exe"
if (-not (Test-Path $python)) {
    Write-Host "Python 3.11 not found at $python" -ForegroundColor Red
    exit 1
}

# Ensure esptool is available
& $python -m pip show esptool | Out-Null
if ($LASTEXITCODE -ne 0) { & $python -m pip install esptool }

if ($Erase) {
    & $python -m esptool --port $Port --chip esp32s3 erase_flash
}

if (-not (Test-Path $BinPath)) {
    Write-Host "Firmware bin not found: $BinPath" -ForegroundColor Red
    exit 2
}

Write-Host "Flashing $BinPath to $Port at $Baud" -ForegroundColor Cyan
& $python -m esptool --port $Port --chip esp32s3 --baud $Baud write_flash 0x0 $BinPath
