param(
  [string]$SketchPath = "arduino_sketch/ShadowLink_T_Pager",
  [string]$FQBN = "esp32:esp32:esp32s3:PartitionScheme=huge_app,PSRAM=opi",
  [string]$OutDir = "build_out",
  [string]$DistDir = "dist",
  [string]$FirmwareName = "shadowlinktest-v1.2.bin"
)

Write-Host "Compiling $SketchPath for $FQBN..." -ForegroundColor Cyan
arduino-cli compile --fqbn $FQBN --output-dir $OutDir $SketchPath
if ($LASTEXITCODE -ne 0) {
  Write-Host "Compile failed." -ForegroundColor Red
  exit 1
}

$bin = Get-ChildItem $OutDir -Filter *.bin | Select-Object -First 1
if (-not $bin) {
  Write-Host "No .bin produced in $OutDir" -ForegroundColor Yellow
  exit 2
}

New-Item -ItemType Directory -Path $DistDir -Force | Out-Null
$dest = Join-Path $DistDir $FirmwareName
Copy-Item $bin.FullName $dest -Force
Write-Host "Firmware packaged:" -ForegroundColor Green
Get-Item $dest | Format-List FullName, Length
