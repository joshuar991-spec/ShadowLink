# Download and prepare world maps for ShadowLink T-Pager
# Copies map tiles directly to SD card

param(
    [string]$SDDrive = "E:",
    [string]$Preset = "world-overview",
    [double]$Lat,
    [double]$Lon,
    [int]$Zoom = 12,
    [int]$Radius = 2
)

$ErrorActionPreference = "Stop"

Write-Host "================================================================" -ForegroundColor Cyan
Write-Host "   ShadowLink Map Downloader for T-Pager" -ForegroundColor Cyan
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""

# Check if Python is available
if (-not (Get-Command python -ErrorAction SilentlyContinue)) {
    Write-Host "ERROR: Python not found!" -ForegroundColor Red
    Write-Host "Install Python from: https://www.python.org/downloads/" -ForegroundColor Yellow
    exit 1
}

# Check if SD card is accessible
if (-not (Test-Path $SDDrive)) {
    Write-Host "ERROR: SD card not found at $SDDrive" -ForegroundColor Red
    Write-Host "Please insert SD card and update `$SDDrive parameter" -ForegroundColor Yellow
    exit 1
}

Write-Host "SD Card: $SDDrive" -ForegroundColor Green
Write-Host ""

$scriptDir = $PSScriptRoot
$downloader = Join-Path $scriptDir "download_maps.py"

if ($Lat -and $Lon) {
    Write-Host "Downloading custom area..." -ForegroundColor Yellow
    Write-Host "  Location: $Lat, $Lon" -ForegroundColor White
    Write-Host "  Zoom: $Zoom" -ForegroundColor White
    Write-Host "  Radius: $Radius tiles" -ForegroundColor White
    Write-Host ""
    
    python $downloader --lat $Lat --lon $Lon --zoom $Zoom --radius $Radius --output $SDDrive
} else {
    Write-Host "Downloading preset: $Preset" -ForegroundColor Yellow
    Write-Host ""
    
    python $downloader --preset $Preset --output $SDDrive
}

if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: Download failed!" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host "   Maps Ready on SD Card!" -ForegroundColor Green
Write-Host "================================================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Map location: $SDDrive\shadowlink\maps\" -ForegroundColor Cyan
Write-Host ""
Write-Host "Next steps:" -ForegroundColor Yellow
Write-Host "  1. Safely eject SD card" -ForegroundColor White
Write-Host "  2. Insert SD into T-Pager" -ForegroundColor White
Write-Host "  3. Power on with GPS enabled" -ForegroundColor White
Write-Host "  4. Firmware will cache nearby tiles automatically" -ForegroundColor White
Write-Host ""

# Show downloaded tile count
$mapPath = Join-Path $SDDrive "shadowlink\maps"
if (Test-Path $mapPath) {
    $tileCount = (Get-ChildItem -Path $mapPath -Recurse -Filter "*.png" | Measure-Object).Count
    Write-Host "Total tiles downloaded: $tileCount" -ForegroundColor Cyan
    
    $totalSize = (Get-ChildItem -Path $mapPath -Recurse -Filter "*.png" | 
                  Measure-Object -Property Length -Sum).Sum
    Write-Host "Total size: $([math]::Round($totalSize/1MB, 2)) MB" -ForegroundColor Cyan
}

Write-Host ""
Write-Host "================================================================" -ForegroundColor Cyan
