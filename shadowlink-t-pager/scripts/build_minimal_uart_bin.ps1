param(
    [string]$FQBN = "esp32:esp32:esp32s3",
    [string]$OutDir = "dist",
    [string]$OutName = "shadowlink-minimal-uart.bin",
    [string]$Port = "COM6",
    [switch]$Upload
)

# Ensure output directory
$workspace = Split-Path -Parent $PSScriptRoot
$distPath = Join-Path $workspace $OutDir
if (-not (Test-Path $distPath)) { New-Item -ItemType Directory -Path $distPath | Out-Null }

Push-Location $workspace

# Compile using Arduino CLI
arduino-cli compile --fqbn $FQBN . --output-dir $OutDir
if ($LASTEXITCODE -ne 0) { Write-Error "Arduino CLI compile failed"; Pop-Location; exit 1 }

# Find the produced .bin
$bin = Get-ChildItem -Path $distPath -Filter *.bin | Sort-Object LastWriteTime -Descending | Select-Object -First 1
if (-not $bin) { Write-Error "No .bin found in $distPath"; Pop-Location; exit 1 }

# Copy/rename to a stable filename
$target = Join-Path $distPath $OutName
Copy-Item -Path $bin.FullName -Destination $target -Force
Write-Host "Binary ready: $target" -ForegroundColor Green

if ($Upload) {
    arduino-cli upload -p $Port --fqbn $FQBN .
    if ($LASTEXITCODE -ne 0) { Write-Error "Upload failed"; Pop-Location; exit 1 }
    Start-Sleep -Seconds 2
    arduino-cli monitor -p $Port -b 115200
}

Pop-Location
