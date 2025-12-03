# ShadowLink Encryption Demo
# Demonstrates end-to-end encryption with multi-hop routing

Write-Host "======================================" -ForegroundColor Cyan
Write-Host "ShadowLink Encryption Demo" -ForegroundColor Cyan
Write-Host "End-to-End Encryption with Onion Routing" -ForegroundColor Cyan
Write-Host "======================================" -ForegroundColor Cyan
Write-Host ""

$cli_path = ".\build\shadowlink_cli.exe"

if (-not (Test-Path $cli_path)) {
    Write-Host "Error: shadowlink_cli.exe not found. Build first." -ForegroundColor Red
    exit 1
}

Write-Host "Scenario: Alice sends encrypted message to Bob via 2 relays" -ForegroundColor Yellow
Write-Host "Network: Alice -> Relay1 -> Relay2 -> Bob" -ForegroundColor Green
Write-Host ""

# Commands for Alice
$alice_commands = @"
generate_keys
show_my_key
add_shadow Relay1 1.0
add_shadow Relay2 1.0
add_shadow Bob 1.0
import_key Relay1 c3d4e5f6a7b8c9d0e1f2a3b4c5d6e7f8a9b0c1d2e3f4a5b6c7d8e9f0a1b2c3d4 shadowlink
import_key Relay2 d5e6f7a8b9c0d1e2f3a4b5c6d7e8f9a0b1c2d3e4f5a6b7c8d9e0f1a2b3c4d5e6 shadowlink
import_key Bob b1c2d3e4f5a6b7c8d9e0f1a2b3c4d5e6f7a8b9c0d1e2f3a4b5c6d7e8f9a0b1c2 shadowlink
show_keys
send_secure Bob Hello_Bob Relay1 Relay2 Bob
bridge_stats
quit
"@

Write-Host "=== Executing Demo ===" -ForegroundColor Cyan
$alice_commands | & $cli_path 2>&1 | Select-Object -First 50

Write-Host ""
Write-Host "=== Demo Complete ===" -ForegroundColor Green
Write-Host ""
Write-Host "What happened:" -ForegroundColor Yellow
Write-Host "1. Alice generated Curve25519 keypair" -ForegroundColor White
Write-Host "2. Alice imported public keys for relays and Bob" -ForegroundColor White
Write-Host "3. Alice created onion packet with 3 layers" -ForegroundColor White
Write-Host "4. Each relay can only decrypt its layer" -ForegroundColor White
Write-Host "5. Only Bob can read the message" -ForegroundColor White
Write-Host ""
Write-Host "Security: Relays cannot read payload or see full path" -ForegroundColor Green
Write-Host ""
Write-Host "Try it: Run .\build\shadowlink_cli.exe" -ForegroundColor Cyan
Write-Host "Commands: generate_keys, show_my_key, send_secure" -ForegroundColor Cyan
Write-Host ""
Write-Host "NOTE: Current crypto is MOCK (demo only)" -ForegroundColor Red
Write-Host "Production requires libsodium integration" -ForegroundColor Red
Write-Host ""
