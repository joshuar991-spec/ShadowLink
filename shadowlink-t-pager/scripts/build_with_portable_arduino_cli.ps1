# Build the T-Pager sketch using a portable Arduino CLI in .tools

$ErrorActionPreference = "Stop"

$RepoRoot = Split-Path -Path $PSScriptRoot -Parent
$ToolsExe = Join-Path $RepoRoot ".tools\arduino-cli\arduino-cli.exe"
$Sketch   = Join-Path $RepoRoot "arduino_sketch\ShadowLink_T_Pager"
$OutDir   = Join-Path $RepoRoot "build_arduino"
$FQBN     = "esp32:esp32:esp32s3"

# Ensure portable CLI exists
& (Join-Path $PSScriptRoot "setup_arduino_cli.ps1")

if (-not (Test-Path $ToolsExe)) { throw "Missing Arduino CLI at $ToolsExe" }

# Make sure output dir exists
if (-not (Test-Path $OutDir)) { New-Item -ItemType Directory -Path $OutDir | Out-Null }

# Accept all and proceed non-interactively (no prompts expected from arduino-cli)

# Install ESP32 core and RadioLib library
& $ToolsExe core update-index
& $ToolsExe core install esp32:esp32
& $ToolsExe lib install RadioLib

# Compile
& $ToolsExe compile --fqbn $FQBN --output-dir $OutDir $Sketch

Write-Host "\nBuild complete. Artifacts in: $OutDir"
Get-ChildItem -Path $OutDir -Filter "*.bin" | Sort-Object Length -Descending | Format-Table Name, Length
