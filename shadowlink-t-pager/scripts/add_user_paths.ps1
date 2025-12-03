# add_user_paths.ps1
# Adds common dev paths to the user PATH environment variable and prints changed PATH

$pathsToAdd = @(
    "C:\Program Files\CMake\bin",
    "C:\Program Files (x86)\CMake\bin",
    "C:\msys64\mingw64\bin",
    "C:\Program Files\Microsoft VS Code\bin",
    "$env:USERPROFILE\tools\cmake\bin"
)

$oldPath = [Environment]::GetEnvironmentVariable('PATH', 'User')
$newPath = $oldPath
foreach ($p in $pathsToAdd) {
    if (Test-Path $p) {
        if ($newPath -notlike "*$p*") { $newPath = "$newPath;$p"; Write-Host "Adding $p" } else { Write-Host "$p already in PATH" }
    }
}

if ($newPath -ne $oldPath) {
    [Environment]::SetEnvironmentVariable('PATH', $newPath, 'User')
    Write-Host "User PATH updated"
} else { Write-Host "No changes to user PATH were necessary" }

Write-Host "Current user PATH (truncated):"; $newPath.Split(';') | Select-Object -First 10 | ForEach-Object { Write-Host $_ }
