# Shadowlink T-Pager

## Overview
The Shadowlink T-Pager project is designed to facilitate communication between devices using LoRa technology. This project implements a robust packet handling system and provides a framework for building applications that require reliable data transmission over long distances.

## Features
- **LoRa Communication**: Utilizes LoRa technology for long-range communication.
- **End-to-End Encryption**: Secure messaging with Curve25519 key exchange and onion routing.
- **Onion Routing**: Route private messages through untrusted intermediate nodes without exposing payload.
- **Multi-Protocol Support**: Interoperates with Meshtastic and Meshcore networks using public key routing.
- **Packet Serialization**: Efficiently serializes and deserializes packets for transmission.
- **Node Management**: Supports adding and removing neighbors (shadows), as well as managing packet queues.
- **Heartbeat Mechanism**: Implements a heartbeat system to maintain active connections.
- **Configurable Settings**: Allows customization of frequency, timeouts, and other parameters.
- **Cross-Protocol Bridging**: Automatic packet translation between ShadowLink, Meshtastic, and Meshcore.

## Project Structure
```
shadowlink-t-pager
├── src
│   ├── main.cpp               # Entry point of the application
│   ├── ShadowLink.h           # Header for packet and node definitions
│   ├── ShadowLink.cpp         # Implementation of Shadowlink functionalities
│   ├── LoRaDriver.cpp         # LoRa driver implementation
│   ├── TimeProvider.cpp       # Time provider implementation
│   ├── Logger.cpp             # Logger implementation
│   ├── board_config.h         # Board-specific configurations
│   └── app_config.h           # Application-specific configurations
├── include
│   └── ShadowLink.h           # Public API exposure for ShadowLink
├── lib
│   └── lora_driver
│       ├── src
│       │   └── LoRaDriver.cpp # LoRa driver source
│       └── include
│           └── LoRaDriver.h   # LoRa driver header
├── test
│   └── test_shadowlink.cpp    # Unit tests for Shadowlink functionalities
├── scripts
│   ├── build_and_generate_bin.sh # Script to build and generate binary
│   └── flash_bin.sh           # Script to flash binary onto T-Pager
├── platformio.ini             # PlatformIO configuration
├── CMakeLists.txt             # CMake build instructions
├── Makefile                   # Make build instructions
├── docs
│   └── wiring.md              # Wiring instructions for T-Pager
└── README.md                  # Project documentation
```

## Getting Started

### Prerequisites
- Install PlatformIO or CMake for building the project.
- Ensure you have the necessary libraries for LoRa communication.

### Building the Project
1. Navigate to the project directory.
2. Run the build script:
   ```bash
   ./scripts/build_and_generate_bin.sh
   ```

### Flashing the Binary
1. Connect your T-Pager device to your computer.
2. Run the flash script:
   ```bash
   ./scripts/flash_bin.sh
   ```

   ## Running Unit Tests (Desktop)

   This repository includes a lightweight, header-only test harness for running unit tests on your host machine (desktop).

   Prerequisites:
   - CMake 3.10 or newer
   - A C++ compiler (GCC/Clang on Linux/macOS, MSVC or Mingw64 on Windows)

   Build and run tests (Linux/macOS):
   ```bash
   cmake -S . -B build -DDESKTOP_BUILD=ON
   cmake --build build --config Release
   ctest --test-dir build --verbose
   # or run the test executable directly
   ./build/shadowlink_tests
   ```

   Build and run tests (Windows - MinGW/MSYS2):
   ```powershell
   cmake -G "MinGW Makefiles" -S . -B build -DDESKTOP_BUILD=ON
   mingw32-make -C build -j
   .\build\shadowlink_tests.exe
   ```

   The tests use mock drivers and a micro unit-test harness defined in `test/mini_test.h`. They are executed as the `shadowlink_tests` executable and will exit with a non-zero code on failures.

   ## CLI (Desktop / DESKTOP_BUILD)

   A minimal interactive CLI is provided when building with `-DDESKTOP_BUILD=ON`. This is useful for quickly exercising node behavior and testing simple operations using the host mock drivers.

   Build and run (Linux/macOS):
   ```bash
   cmake -S . -B build -DDESKTOP_BUILD=ON
   cmake --build build --config Release
   ./build/shadowlink_cli
   ```

   Build and run (Windows - MinGW/MSYS2):
   ```powershell
   cmake -G "MinGW Makefiles" -S . -B build -DDESKTOP_BUILD=ON
   mingw32-make -C build -j
   .\build\shadowlink_cli.exe
   ```

   Alternatively, a convenience helper script is available for Windows:
   ```powershell
   .\scripts\run_cli.ps1
   ```

   CLI commands (type `help` in the CLI for details):
   - `help` - show help
   - `shadows` - list shadows
   - `add_shadow <id> <quality>` - add shadow with link quality (float)
   - `remove_shadow <id>` - remove shadow
   - `send <dest> <payload>` - enqueue payload for the dest
   - `receive` - poll for a packet from the radio and handle it
   - `process` - process the transmission queue
   - `heartbeat` - send a heartbeat
   - `time` - show the TimeProvider's current ms
   - `paths` - show cached paths
   - `check_timeouts` - check pending ack and neighbor timeouts
   
   **Multi-Protocol Commands:**
   - `enable_protocol <MT|MC|SL>` - enable Meshtastic/Meshcore/ShadowLink
   - `import_key <id> <hex> <protocol>` - import public key (MT/MC/SL)
   - `show_keys` - display registered public keys
   - `send_multi <dest> <payload>` - send with auto protocol selection
   - `bridge_stats` - show protocol bridging statistics
   
   **Encryption Commands:**
   - `generate_keys` - generate new Curve25519 keypair
   - `show_my_key` - display this node's public key
   - `send_secure <dest> <payload> <hop1> [hop2] ...` - send onion-routed encrypted message
   
   - `exit|quit` - exit the CLI

4. **Run Encryption Demo:**

   ```powershell
   # Windows
   powershell -ExecutionPolicy Bypass -File .\scripts\demo_encryption_simple.ps1
   
   # Linux/macOS
   ./scripts/demo_encryption_simple.sh
   ```

   This demonstrates end-to-end encryption with onion routing through untrusted intermediate nodes.

5. **Documentation:**

   - [Multi-Protocol Support](docs/MULTIPROTOCOL.md) - Comprehensive guide to Meshtastic/Meshcore integration
   - [Encryption & Onion Routing](docs/ENCRYPTION.md) - End-to-end encryption architecture and usage
   - [CLI Usage Examples](docs/CLI_PREVIEW.md) - Real-world CLI scenarios
   - [Hardware Wiring](docs/wiring.md) - T-Pager hardware setup

   ## Using Sanitizers (AddressSanitizer / UndefinedBehaviorSanitizer)

   Sanitizers are a valuable tool for catching memory errors and undefined behavior during development. The CMake build offers a `SANITIZE` option that enables ASan/UBSan on GCC/Clang on supported platforms (typically Linux/macOS).

   Note: Sanitizers are not generally available for MinGW on Windows and will be skipped if detected.

   Build and run tests with sanitizers enabled (Linux/macOS):
   ```bash
   # Create a clean build directory
   cmake -S . -B build-sanitize -DDESKTOP_BUILD=ON -DSANITIZE=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=RelWithDebInfo
   cmake --build build-sanitize --config RelWithDebInfo -- -j2
   ASAN_OPTIONS=symbolize=1:detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ctest --test-dir build-sanitize --verbose
   ```

   If you use a different environment (e.g., CI), set `ASAN_OPTIONS` and `UBSAN_OPTIONS` as environment variables for clearer diagnostics.

   If the build fails on Windows with "cannot find -lasan" or similar, skip enabling `SANITIZE` on Windows or run sanitizers on a Linux/macOS runner.

   ## Static Analysis (clang-tidy / cppcheck)

   The CI job performs static analysis using `cppcheck` and `clang-tidy`. You can run these locally using the following commands:

   Using `cppcheck`:
   ```bash
   sudo apt-get install cppcheck
   cppcheck --enable=all --inconclusive --std=c++17 --force -I include src 2> cppcheck.txt
   ```

   Using `clang-tidy` (requires compile_commands.json generated by CMake):
   ```bash
   sudo apt-get install clang-tidy
   cmake -S . -B build-static -DDESKTOP_BUILD=ON -DSTRICT_WARNINGS=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
   clang-tidy -p build-static src/*.cpp
   ```

   Review `cppcheck.txt` and `clang-tidy` output to find issues; many will be warnings you can address incrementally. In CI, these tools run and upload results as artifacts called `static-analysis-logs`.

   ### Converting clang-tidy output to SARIF

   You can export clang-tidy diagnostics in YAML and convert them to SARIF (for GitHub Code Scanning) using the included script.

   ```bash
   # Ensure compile_commands.json exists
   cmake -S . -B build-static -DDESKTOP_BUILD=ON -DSTRICT_WARNINGS=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

   # Run clang-tidy to export fixes (Safer to run per file or per path)
   clang-tidy -p build-static -export-fixes=clang-tidy-fixes.yml $(find src include -name '*.cpp' -o -name '*.c' -o -name '*.h' -o -name '*.hpp') || true

   # Convert YAML -> SARIF
   python3 scripts/clang_tidy_yaml_to_sarif.py clang-tidy-fixes.yml clang-tidy.sarif

   # You can then upload `clang-tidy.sarif` via GitHub's CodeQL SARIF upload action or review locally.
   ```


   ## Code Formatting (clang-format)

   Use `clang-format` from the repo root to either check or fix formatting.

   Check formatting (fails if any file is not formatted to config):
   ```bash
   sudo apt-get install clang-format
   clang-format -style=file -output-replacements-xml $(git ls-files 'src/*' 'include/*' 'test/*') | grep -q '<replacement ' && echo "Formatting differs" && exit 1 || echo "Formatting OK"
   ```

   Fix formatting for files under `src/`, `include/`, and `test/`:
   ```bash
   ./scripts/format.sh
   git add --all
   git commit -m "Apply clang-format"
   ```

   Set up pre-commit hooks to automatically format and lint changed files:
   ```bash
   python -m pip install pre-commit
   pre-commit install
   pre-commit run --all-files
   ```

   Developers: run this to setup your local environment for formatting and linting:
   ```bash
   make setup-dev
   ```

   CI / GitHub Actions
   -------------------

   This repo uses GitHub Actions with multiple jobs:
   - `build-linux` / `build-windows-mingw` — main builds and test runs
   - `sanitize-linux` / `sanitize-macos` — runs ASan/UBSan on Linux and macOS runners; uploads sanitizer logs
   - `static-analysis` — runs `cppcheck` and `clang-tidy` and uploads logs
   - `format-check` — confirms code follows `.clang-format` style (fails if not)
   - `codeql-analysis` — runs CodeQL scanning for security/bug patterns
   - `format-autofix` — scheduled/manual workflow that applies `clang-format` changes and opens a PR with the formatted results

   `format-autofix` details: this workflow runs on scheduled intervals and on pull request events. If the runner has permission to push to the PR branch (PR from same repo), it will push a formatting commit back to the PR branch; otherwise it will create a draft PR named `format-auto` with the formatting changes so maintainers can review.

   On PRs, `reviewdog` is configured to annotate clang-tidy findings inline so you can review lint warnings directly in the PR.




### Usage
You can also enable stricter warnings at build time by passing `-DSTRICT_WARNINGS=ON`; this will enable `-Werror` and convert warnings to errors under `DESKTOP_BUILD`.

- After flashing, the T-Pager will start the main loop and handle communication as defined in the `main.cpp` file.
- You can customize the behavior by modifying the configuration files in the `src` directory.

## Contributing
Contributions are welcome! Please fork the repository and submit a pull request for any enhancements or bug fixes.

## License
This project is licensed under the MIT License. See the LICENSE file for more details.