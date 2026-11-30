# AGENTS.md

Single Arduino C++ library (no app) that talks to Oracle APEX over HTTPS from ESP8266/ESP32. `src/ApexBridge.h` is the entire public API.

## Commands

Run from the repo root with PlatformIO 6 installed. There is no lint, formatter, or typecheck config; do not invent one.

| Purpose | Command |
| --- | --- |
| Native unit tests (no hardware) | `pio test -e native` |
| Only test suite (`test_apexbridge`) | `pio test -e native -f test_apexbridge` |
| Compile ESP8266 | `pio run -e esp8266` |
| Compile ESP32 | `pio run -e esp32` |
| Tests, then both board builds | `make check` |

`native` is not in `default_envs`, so `pio test` without `-e native` will not run the host suite.

## Build wiring (easy to break)

- `platformio.ini` sets `src_dir = .` and `build_src_filter` to compile `src/*.cpp` plus `test/firmware/main.cpp`. That firmware file supplies empty `setup()`/`loop()` so board builds link; keep it and the filter intact. New library sources must live in `src/`.
- Native tests compile the real library against minimal fakes in `test/fakes/` (`Arduino.h`, `Client.h`), not the Arduino core. Only use APIs those fakes implement, or extend the fakes too; otherwise `pio test -e native` breaks even though board builds pass.
- Unity tests live in `test/test_apexbridge/test_main.cpp`. Every new test must be added to a `RUN_TEST` line in `main()` — otherwise it silently never runs.
- `examples/ESP8266/` and `examples/ESP32/` are not compiled by CI or `make check`; verify example changes manually in Arduino IDE or PlatformIO.

## Behavior constraints

- Host and port are fixed to `apex.oracle.com:443`. TLS/certificate setup belongs to the caller and examples (`src/OracleApexCertificate.h`), not the library.
- `sendRequest` returns a `DynamicJsonDocument` capped at 1024 bytes. It exposes no HTTP status or deserialization errors, so failures look like an empty document.
- Query parameters and paths are appended raw (no URL encoding); only uppercase `GET` and `POST` are recognized.
- Preserve existing API conventions: Arduino `String`, injected `Client&`, `DynamicJsonDocument` payload/response.
- Debug output is compiled out unless `BRIDGE_DEBUG` is defined.

## Metadata and releases

- PR titles and commits use Conventional Commits (`fix:`, `feat:`). Release Please on `main` updates the version in `.release-please-manifest.json`, `library.json`, and `library.properties`; keep those three in sync.
- Keep the ArduinoJson dependency aligned across `platformio.ini`, `library.json`, and `library.properties`.
- Never commit real Wi-Fi credentials, bearer tokens, or private endpoints; examples use placeholders.

`.github/copilot-instructions.md` covers the same guidance for Copilot; keep both files consistent when conventions change.
