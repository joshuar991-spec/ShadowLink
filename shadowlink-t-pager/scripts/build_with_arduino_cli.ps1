# One-click build using Arduino CLI for T-Pager (ESP32-S3)
# Requires Windows PowerShell 5.1+

$ErrorActionPreference = "Stop"

function Ensure-Tool {
  param(
    [string]$Cmd,
    [string]$WingetId,
    [string]$Display
  )
  if (-not (Get-Command $Cmd -ErrorAction SilentlyContinue)) {
    Write-Host "Installing $Display via winget..."
    winget install --id $WingetId --silent --accept-package-agreements --accept-source-agreements | Out-Null
  }
}

# 1) Ensure arduino-cli
Ensure-Tool -Cmd "arduino-cli" -WingetId "ArduinoSA.arduino-cli" -Display "Arduino CLI"

# 2) Update core index and install ESP32 core
arduino-cli core update-index
arduino-cli core install esp32:esp32

# 3) Install RadioLib library
arduino-cli lib install RadioLib

# 4) Compile sketch
$SketchPath = Join-Path $PSScriptRoot "..\arduino_sketch\ShadowLink_T_Pager"
$OutDir = Join-Path $PSScriptRoot "..\build_arduino"
if (-not (Test-Path $OutDir)) { New-Item -ItemType Directory -Path $OutDir | Out-Null }

# Default FQBN for ESP32-S3 Dev Module
$FQBN = "esp32:esp32:esp32s3"

arduino-cli compile --fqbn $FQBN --output-dir $OutDir $SketchPath

Write-Host "Build complete. Check output in: $OutDir"
Get-ChildItem -Path $OutDir -Filter "*.bin" | Format-List -Property Name, FullName, Length

# Optional: to upload, uncomment and set the COM port
# $Port = "COM5"
# arduino-cli upload -p $Port --fqbn $FQBN $SketchPath
