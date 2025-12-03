# setup_dev_env.ps1
# Windows PowerShell script to install CMake, MSYS2 (MinGW), and configure PATH and VS Code IntelliSense

param (
    [switch]$SkipConfirm
)

function Write-Log($msg) { Write-Host "[setup_dev_env] $msg" }

# Detect winget
$winget = Get-Command winget -ErrorAction SilentlyContinue
if (-not $winget) {
    Write-Log "winget not found. Please install winget, Chocolatey, or Scoop and re-run this script."; exit 1
}

# Install CMake using winget
if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    Write-Log "Installing CMake via winget..."
    try {
        winget install --id Kitware.CMake -e --accept-package-agreements --accept-source-agreements -h
    } catch {
        Write-Log "winget install for CMake returned non-zero; continuing and attempting to find CMake anyway."
    }
} else {
    Write-Log "CMake already on PATH. Skipping CMake install."
}

# Try to find cmake after install
$cmakeCmd = Get-Command cmake -ErrorAction SilentlyContinue
if ($cmakeCmd) { Write-Log "CMake found: $($cmakeCmd.Source)" } else { Write-Log "CMake not found on PATH after install. You may need to add it to PATH manually." }

# Install MSYS2 using winget
$msys2Installed = Test-Path "C:\msys64"
if (-not $msys2Installed) {
    Write-Log "Installing MSYS2 via winget..."
    try {
        winget install --id MSYS2.MSYS2 -e --accept-package-agreements --accept-source-agreements -h
    } catch { Write-Log "winget install for MSYS2 returned non-zero; please install manually if needed." }
} else { Write-Log "MSYS2 already installed at C:\msys64" }

# If we have msys2, install mingw-w64-x86_64-toolchain via pacman
if (Test-Path "C:\msys64\usr\bin\bash.exe") {
    Write-Log "Bootstrapping MSYS2 pacman update and installing mingw toolchain (this may take time)..."
    & "C:\msys64\usr\bin\bash.exe" -lc "pacman -Syu --noconfirm --needed" | Write-Host
    & "C:\msys64\usr\bin\bash.exe" -lc "pacman -S --noconfirm --needed mingw-w64-x86_64-toolchain" | Write-Host
    # Add mingw64 to user PATH
    $mingwPath = 'C:\msys64\mingw64\bin'
    if (Test-Path $mingwPath) {
        Write-Log "Adding $mingwPath to user PATH environment variable"
        $oldPath = [Environment]::GetEnvironmentVariable('PATH', 'User')
        if ($oldPath -notlike "*$mingwPath*") {
            [Environment]::SetEnvironmentVariable('PATH', "$oldPath;$mingwPath", 'User')
            Write-Log "User PATH updated to include mingw64 bin"
        } else { Write-Log "mingw64 already in PATH" }
    }
}

# Add CMake to PATH if installed under Program Files
$commonCMakePath = "C:\Program Files\CMake\bin"
if (Test-Path "$commonCMakePath\cmake.exe") {
    Write-Log "Adding $commonCMakePath to user PATH"
    $oldPath = [Environment]::GetEnvironmentVariable('PATH', 'User')
    if ($oldPath -notlike "*$commonCMakePath*") {
        [Environment]::SetEnvironmentVariable('PATH', "$oldPath;$commonCMakePath", 'User')
    } else { Write-Log "CMake bin already in PATH" }
}

# Add VS Code bin to PATH for 'code' if it exists
$codeBin = "C:\Program Files\Microsoft VS Code\bin"
if (Test-Path "$codeBin\code.cmd") {
    Write-Log "Adding VS Code bin to user PATH"
    $oldPath = [Environment]::GetEnvironmentVariable('PATH', 'User')
    if ($oldPath -notlike "*$codeBin*") {
        [Environment]::SetEnvironmentVariable('PATH', "$oldPath;$codeBin", 'User')
    }
}

Write-Log "Attempting to run CMake configure to generate compile_commands.json if cmake is available"
if (Get-Command cmake -ErrorAction SilentlyContinue) {
    & cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
} else {
    Write-Log "cmake not available in this shell -- you may need to restart PowerShell for PATH changes to take effect or re-open the terminal." 
}

Write-Log "Setup complete. If you want me to update .vscode/c_cpp_properties.json to use installed tools, say which toolchain was installed (MSVC, MSYS2/MSYS2 mingw64, or other)." 
