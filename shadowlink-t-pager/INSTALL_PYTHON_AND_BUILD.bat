@echo off
echo ================================================================
echo    Installing Python and Building Firmware
echo ================================================================
echo.

REM Check if winget is available
where winget >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: winget not found!
    echo Please install Python manually from python.org
    pause
    exit /b 1
)

echo Step 1: Installing Python 3.12...
winget install -e --id Python.Python.3.12 --silent

echo.
echo Step 2: Refreshing environment...
echo Please close this window and open a NEW Command Prompt
echo Then run: BUILD_BIN.bat
echo.
pause
