# Flash T-Pager firmware via USB
# Place T-Pager in download mode: hold BOOT button, press RESET, release both.
# Then run this script.

param(
  [string]$Port = "COM5"  # Change to your COM port
)

$ErrorActionPreference = "Stop"

$cli = ".\.tools\arduino-cli\arduino-cli.exe"
$sketch = ".\arduino_sketch\ShadowLink_T_Pager"

Write-Host "Uploading to T-Pager on $Port..."
Write-Host "Make sure T-Pager is in download mode (hold BOOT, press RESET)."
Write-Host ""

& $cli upload -p $Port --fqbn esp32:esp32:esp32s3 $sketch

Write-Host ""
Write-Host "Upload complete! Press RESET on T-Pager to start firmware."
