# Copilot instructions

## Build, test, and lint

Run commands from the repository root. PlatformIO is the build and test tool; no lint command is configured.

| Purpose | Command |
| --- | --- |
| Run native unit tests | `pio test -e native` |
| Run the `test_apexbridge` suite | `pio test -e native -f test_apexbridge` |
| Build for ESP8266 | `pio run -e esp8266` |
| Build for ESP32 | `pio run -e esp32` |
| Run tests and both board builds | `make check` |

The native suite is in `test/test_apexbridge/test_main.cpp`. The filter selects a PlatformIO test suite, not an individual Unity `RUN_TEST` case; all cases in that file run together.

## Architecture

ApexBridge is an Arduino C++ library for ESP8266 and ESP32. `src/ApexBridge.h` defines the public API and request state; `src/ApexBridge.cpp` builds endpoint paths, writes HTTP GET or POST requests through the supplied Arduino `Client`, reads the response body, and parses JSON with ArduinoJson. The host and port are fixed to `apex.oracle.com:443`.

The caller owns network and TLS setup. The library receives a `Client` reference and does not configure certificate validation. The board examples in `examples/ESP8266/` and `examples/ESP32/` show Wi-Fi and secure-client setup; `src/OracleApexCertificate.h` provides the certificate used by those examples.

`platformio.ini` defines two Arduino board environments and a native Unity test environment. Native tests compile the same library source against Arduino and `Client` fakes from `test/fakes/`, so request behavior can be checked without hardware or an APEX endpoint. `test/firmware/main.cpp` supplies the firmware entry points needed by the embedded builds.

## Repository conventions

- Keep the board-specific TLS setup in the examples or caller code. Do not move certificate validation assumptions into `ApexBridge`.
- Native tests use Unity `RUN_TEST` cases in `test/test_apexbridge/test_main.cpp` and inspect HTTP requests through a fake `Client`.
- Keep dependency and package metadata aligned across `platformio.ini`, `library.json`, and `library.properties` when changing dependencies or package details.
- Release Please uses Conventional Commit prefixes such as `fix:` and `feat:` and synchronizes versions across the release manifest and library metadata.
- Keep credentials and tokens as placeholders in examples and tests. Do not commit real Wi-Fi credentials, access tokens, or private endpoint details.
- Preserve the current API conventions: Arduino `String`, `Client` injection by reference, and `DynamicJsonDocument` for JSON request and response data.
