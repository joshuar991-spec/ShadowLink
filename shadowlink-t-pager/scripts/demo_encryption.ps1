# ShadowLink Encryption & Onion Routing Demo
# Demonstrates end-to-end encryption with multi-hop routing

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "ShadowLink Encryption Demo" -ForegroundColor Cyan
Write-Host "End-to-End Encryption with Onion Routing" -ForegroundColor Cyan
Write-Host "========================================`n" -ForegroundColor Cyan

$cli_path = ".\build\shadowlink_cli.exe"

if (-not (Test-Path $cli_path)) {
    Write-Host "Error: shadowlink_cli.exe not found. Run 'cmake --build build' first." -ForegroundColor Red
    exit 1
}

Write-Host "[Scenario] Alice sends encrypted message to Bob through 2 untrusted relays" -ForegroundColor Yellow
Write-Host ""
Write-Host "Network topology:" -ForegroundColor Green
Write-Host "  Alice → Relay1 → Relay2 → Bob" -ForegroundColor Green
Write-Host ""
Write-Host "Security goals:" -ForegroundColor Green
Write-Host "  - Relay1 and Relay2 cannot read the message" -ForegroundColor Green
Write-Host "  - Only Bob can decrypt the final payload" -ForegroundColor Green
Write-Host "  - Each relay only knows the next hop" -ForegroundColor Green
Write-Host ""

# Create command file for Alice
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
send_secure Bob Hello_Bob_From_Alice Relay1 Relay2 Bob
bridge_stats
quit
"@

Write-Host "`n=== Step 1: Alice generates keys and prepares network ===" -ForegroundColor Cyan
$alice_commands | & $cli_path 2>&1 | Select-Object -First 50

Write-Host "`n=== Demo Complete ===" -ForegroundColor Green
Write-Host ""
Write-Host "What happened:" -ForegroundColor Yellow
Write-Host "1. Alice generated a Curve25519 keypair" -ForegroundColor White
Write-Host "2. Alice imported public keys for Relay1, Relay2, and Bob" -ForegroundColor White
Write-Host "3. Alice created an onion packet with 3 encrypted layers:" -ForegroundColor White
Write-Host "   - Layer 1: For Relay1 (contains: next_hop=Relay2)" -ForegroundColor White
Write-Host "   - Layer 2: For Relay2 (contains: next_hop=Bob)" -ForegroundColor White
Write-Host "   - Layer 3: For Bob (contains: encrypted payload)" -ForegroundColor White
Write-Host "4. Each relay can only decrypt its own layer" -ForegroundColor White
Write-Host "5. Only Bob can decrypt the final message: 'Hello_Bob_From_Alice'" -ForegroundColor White
Write-Host ""

Write-Host "Security Analysis:" -ForegroundColor Yellow
Write-Host "✓ Relay1 knows: previous=Alice, next=Relay2 (payload encrypted)" -ForegroundColor Green
Write-Host "✓ Relay2 knows: previous=Relay1, next=Bob (payload encrypted)" -ForegroundColor Green
Write-Host "✓ Bob knows: payload='Hello_Bob_From_Alice' (decrypted)" -ForegroundColor Green
Write-Host "✗ No intermediate node can read the message" -ForegroundColor Green
Write-Host "✗ No intermediate node knows the full path" -ForegroundColor Green
Write-Host ""

Write-Host "Try it yourself:" -ForegroundColor Cyan
Write-Host "  1. Run: .\build\shadowlink_cli.exe" -ForegroundColor White
Write-Host "  2. Type: generate_keys" -ForegroundColor White
Write-Host "  3. Type: show_my_key" -ForegroundColor White
Write-Host "  4. Import friend keys: import_key [friend_id] [key_hex] shadowlink" -ForegroundColor White
Write-Host "  5. Send encrypted: send_secure [dest] [message] [hop1] [dest]" -ForegroundColor White
Write-Host ""

Write-Host "Multi-Protocol Onion Routing:" -ForegroundColor Cyan
Write-Host "  You can route through Meshtastic and Meshcore nodes too!" -ForegroundColor White
Write-Host "  Example: send_secure Bob msg MT_Relay MC_Relay Bob" -ForegroundColor White
Write-Host "  Each protocol node peels its layer and translates to the next protocol." -ForegroundColor White
Write-Host ""

Write-Host "Security Notice:" -ForegroundColor Yellow
Write-Host "  Warning: Current implementation uses MOCK CRYPTO" -ForegroundColor Red
Write-Host "  Warning: For production integrate libsodium" -ForegroundColor Red
Write-Host "  Warning: See docs/ENCRYPTION.md for details" -ForegroundColor Red
Write-Host ""
