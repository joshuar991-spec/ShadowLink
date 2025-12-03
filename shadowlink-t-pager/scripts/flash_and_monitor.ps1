param(
  [string]$FirmwarePath = "dist/shadowlinktest-v1.2.bin",
  [int]$Baud = 921600,
  [int]$MonitorBaud = 115200
)

function Get-Esp32Port {
  $port = Get-CimInstance Win32_SerialPort |
    Where-Object { $_.Name -match 'USB.*(Serial|JTAG)' -or $_.Name -match 'CP210|CH340' } |
    Select-Object -First 1 -ExpandProperty DeviceID
  if (-not $port) {
    Write-Host "No ESP32 port auto-detected. Run 'arduino-cli board list' to check." -ForegroundColor Yellow
  }
  return $port
}

$port = Get-Esp32Port
if (-not $port) { exit 3 }

Write-Host "Flashing $FirmwarePath to $port at $Baud..." -ForegroundColor Cyan
esptool.py --chip esp32s3 --port $port --baud $Baud --before default_reset --after hard_reset write_flash 0x0 $FirmwarePath
if ($LASTEXITCODE -ne 0) {
  Write-Host "Flash failed at $Baud, retrying at 115200..." -ForegroundColor Yellow
  esptool.py --chip esp32s3 --port $port --baud 115200 --before default_reset --after hard_reset write_flash 0x0 $FirmwarePath
  if ($LASTEXITCODE -ne 0) { Write-Host "Flash failed." -ForegroundColor Red; exit 4 }
}

Write-Host "Opening serial monitor on $port @ $MonitorBaud..." -ForegroundColor Cyan
arduino-cli monitor -p $port -b esp32:esp32:esp32s3 -c baudrate=$MonitorBaud
