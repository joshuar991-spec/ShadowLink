Param()
$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$projectRoot = Resolve-Path (Join-Path $scriptDir "..")
Set-Location $projectRoot

Write-Host "Configuring CMake for DESKTOP_BUILD..."
cmake -G "MinGW Makefiles" -S . -B build -DDESKTOP_BUILD=ON
Write-Host "Building CLI..."
mingw32-make -C build -j
Write-Host "Running shadowlink_cli.exe..."
& .\build\shadowlink_cli.exe
