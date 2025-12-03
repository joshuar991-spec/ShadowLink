# Downloads a portable Arduino CLI to .tools\arduino-cli\arduino-cli.exe
# Safe for repeated runs; skips download if present.

$ErrorActionPreference = "Stop"

$ToolsDir = Join-Path $PSScriptRoot "..\.tools\arduino-cli"
$ExePath  = Join-Path $ToolsDir "arduino-cli.exe"
$ZipPath  = Join-Path $env:TEMP "arduino-cli_latest_Windows_64bit.zip"
$Url      = "https://downloads.arduino.cc/arduino-cli/arduino-cli_latest_Windows_64bit.zip"

if (Test-Path $ExePath) {
  Write-Host "arduino-cli already present at: $ExePath"
  return
}

if (-not (Test-Path $ToolsDir)) {
  New-Item -ItemType Directory -Path $ToolsDir | Out-Null
}

try {
  [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
} catch {}

Write-Host "Downloading Arduino CLI from $Url ..."
Invoke-WebRequest -Uri $Url -OutFile $ZipPath -UseBasicParsing

Write-Host "Extracting to $ToolsDir ..."
Expand-Archive -Path $ZipPath -DestinationPath $ToolsDir -Force

# The archive typically contains arduino-cli.exe at the root
# Ensure the exe is placed directly at $ExePath
$FoundExe = Get-ChildItem -Path $ToolsDir -Recurse -Filter "arduino-cli.exe" | Select-Object -First 1
if ($null -eq $FoundExe) {
  throw "arduino-cli.exe not found after extraction."
}

if ($FoundExe.FullName -ne $ExePath) {
  Move-Item -Force -Path $FoundExe.FullName -Destination $ExePath
}

Write-Host "Arduino CLI installed at: $ExePath"
