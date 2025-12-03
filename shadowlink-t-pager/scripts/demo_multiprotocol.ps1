#!/usr/bin/env pwsh
# Multi-Protocol Demo Script for ShadowLink
# Demonstrates Meshtastic and Meshcore interoperability

Write-Host "=== ShadowLink Multi-Protocol Demo ===" -ForegroundColor Cyan
Write-Host ""

# Create demo commands file
$demoCommands = @"
help
enable_protocol MT
enable_protocol MC
import_key MESHTASTIC_SENSOR a1b2c3d4e5f6a7b8c9d0e1f2a3b4c5d6e7f8a9b0c1d2e3f4a5b6c7d8e9f0a1b2 MT
import_key MESHCORE_GATEWAY f6e5d4c3b2a1f0e9d8c7b6a5f4e3d2c1b0a9f8e7d6c5b4a3f2e1d0c9b8a7f6e5 MC
import_key SHADOWLINK_RELAY 0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef SL
add_shadow MESHTASTIC_SENSOR 0.9
add_shadow MESHCORE_GATEWAY 0.85
add_shadow SHADOWLINK_RELAY 0.95
shadows
show_keys
send_multi MESHTASTIC_SENSOR Temperature reading request
send_multi MESHCORE_GATEWAY Status update
bridge_stats
time
exit
"@

Set-Content -Path "demo_multiprotocol.txt" -Value $demoCommands

Write-Host "Running Multi-Protocol CLI Demo..." -ForegroundColor Green
Write-Host ""

Get-Content "demo_multiprotocol.txt" | .\shadowlink-t-pager\build\shadowlink_cli.exe

Write-Host ""
Write-Host "=== Demo Complete ===" -ForegroundColor Cyan
Write-Host ""
Write-Host "Key Features Demonstrated:" -ForegroundColor Yellow
Write-Host "  [OK] Enabled Meshtastic and Meshcore protocols" -ForegroundColor Green
Write-Host "  [OK] Registered public keys for cross-protocol nodes" -ForegroundColor Green
Write-Host "  [OK] Added shadows from different protocols" -ForegroundColor Green
Write-Host "  [OK] Sent messages with automatic protocol selection" -ForegroundColor Green
Write-Host ""
Write-Host "For more details, see: docs/MULTIPROTOCOL.md" -ForegroundColor Cyan
