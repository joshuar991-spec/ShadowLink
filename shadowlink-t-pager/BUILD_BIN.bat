@echo off
REM Quick installer for PlatformIO and firmware builder

echo ================================================================
echo    ShadowLink T-Pager - One-Click .bin Generator
echo ================================================================
echo.

REM Check if Python is installed
python --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: Python not found!
    echo.
    echo Please install Python 3.7+ from python.org
    echo Then run this script again.
    pause
    exit /b 1
)

echo Step 1: Installing PlatformIO...
pip install -U platformio
if errorlevel 1 (
    echo ERROR: Failed to install PlatformIO
    pause
    exit /b 1
)

echo.
echo Step 2: Building firmware...
pio run --environment release
if errorlevel 1 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

echo.
echo ================================================================
echo    Firmware Built Successfully!
echo ================================================================
echo.
echo .bin file location:
echo   .pio\build\release\firmware.bin
echo.
echo File size: 
dir .pio\build\release\firmware.bin | find "firmware.bin"
echo.
echo Copy this file to your SD card:
echo   SD:\firmware\shadowlink.bin
echo.
echo Then flash via T-Pager launcher!
echo ================================================================
pause
