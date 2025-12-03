param(
    [string]$Baud = "115200"
)

function Get-UARTPort {
    $ports = [System.IO.Ports.SerialPort]::GetPortNames() | Sort-Object
    $candidates = @()
    foreach ($p in $ports) {
        try {
            $wmi = Get-WmiObject Win32_PnPEntity | Where-Object { $_.Name -like "*($p)*" }
            $desc = $wmi.Name
        } catch { $desc = $null }
        if ($desc -match "USB" -or $desc -match "CP210" -or $desc -match "CH340" -or $desc -match "CDC") {
            $candidates += [PSCustomObject]@{ Port = $p; Description = $desc }
        }
    }
    if ($candidates.Count -eq 0) {
        Write-Host "No USB UART ports found. Available: $ports" -ForegroundColor Yellow
        return $ports | Select-Object -First 1
    }
    # Prefer non-JTAG
    $preferred = $candidates | Where-Object { $_.Description -notmatch "JTAG" } | Select-Object -First 1
    if (-not $preferred) { $preferred = $candidates | Select-Object -First 1 }
    return $preferred.Port
}

$port = Get-UARTPort
Write-Host "Using port: $port" -ForegroundColor Cyan

Push-Location "$PSScriptRoot\.."

# Build
pio run
if ($LASTEXITCODE -ne 0) { Write-Error "Build failed"; Pop-Location; exit 1 }

# Flash
pio run -t upload --upload-port $port
if ($LASTEXITCODE -ne 0) { Write-Error "Upload failed"; Pop-Location; exit 1 }

Start-Sleep -Seconds 2

# Monitor
pio device monitor -b $Baud --port $port

Pop-Location
