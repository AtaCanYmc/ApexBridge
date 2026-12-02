<p align="center">
  <img src="docs/assets/logo.jpg" alt="ApexBridge logo" width="120" />
</p>

# ApexBridge

[![CI](https://github.com/AtaCanYmc/ApexBridge/actions/workflows/ci.yml/badge.svg)](https://github.com/AtaCanYmc/ApexBridge/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/AtaCanYmc/ApexBridge)](https://github.com/AtaCanYmc/ApexBridge/releases)
[![License: MIT](https://img.shields.io/github/license/AtaCanYmc/ApexBridge)](LICENSE)

ApexBridge is an Arduino C++ library for ESP8266 and ESP32 boards. It sends HTTPS GET and POST requests to Oracle APEX RESTful Service endpoints and parses JSON responses with ArduinoJson.

## Table of contents

- [Features](#features)
- [Requirements](#requirements)
- [Installation](#installation)
- [Quick start](#quick-start)
- [API](#api)
- [Request behavior](#request-behavior)
- [Examples](#examples)
- [PlatformIO](#platformio)
- [Contributing and security](#contributing-and-security)
- [License](#license)

## Features

- Builds endpoint paths from a schema, module, and resource.
- Adds a Bearer authorization header when a token is set.
- Sends GET requests and JSON POST requests.
- Accepts a caller-configured Arduino `Client` for the HTTPS connection.

## Requirements

| Requirement | Details |
| --- | --- |
| Boards | ESP8266 or ESP32 |
| Framework | Arduino |
| Dependency | ArduinoJson 6.19.4 or later in the 6.x series |
| Endpoint host | `apex.oracle.com`, port `443` |

The client passed to `ApexBridge` must establish a TLS connection and validate the server certificate. ApexBridge does not configure TLS verification. The ESP8266 example configures the supplied root certificate with `setTrustAnchors`.

## Installation

Download the repository ZIP, then add it in the Arduino IDE with **Sketch > Include Library > Add .ZIP Library**. Install ArduinoJson 6 from the Arduino Library Manager. Restart the IDE if the library list was already open.

## Quick start

Use the ESP8266 sketch in [`examples/ESP8266/basic-read-time.ino`](examples/ESP8266/basic-read-time.ino):

1. Select an ESP8266 board in the Arduino IDE.
2. Replace `<your-ssid>`, `<your-password>`, and `<your-schema>` with your Wi-Fi credentials and APEX schema.
3. Confirm that the APEX workspace exposes the `time/now` resource used by the sketch.
4. Build and upload the sketch.

The sketch configures certificate validation, connects to Wi-Fi, requests `/pls/apex/<schema>/time/now`, and prints the `full_timestamp` and `year` fields from the JSON response.

The ESP32 example is in [`examples/ESP32/basic-read-time.ino`](examples/ESP32/basic-read-time.ino). Select an ESP32 board and provide the same Wi-Fi and schema values.

## API

| Method | Description |
| --- | --- |
| `ApexBridge(String schema, String base_path, Client &client)` | Constructs a client for the given schema, base path, and caller-configured network client. |
| `void setToken(String token)` | Sets the Bearer token used for subsequent requests. |
| `String prepareURL(String module, String resource)` | Builds and stores `base_path/schema/module/resource`. |
| `String prepareURL(String schema, String module, String resource)` | Builds and stores a URL using the provided schema. |
| `void addParameter(String param, String value)` | Appends a query parameter to the stored URL. |
| `void addParameter(String &url, String param, String value)` | Appends a query parameter to the supplied URL. |
| `void addPath(String path)` | Appends a path segment to the stored URL. |
| `void addPath(String &url, String path)` | Appends a path segment to the supplied URL. |
| `DynamicJsonDocument sendRequest(const char *method = "GET")` | Sends a request to the stored URL without a caller-supplied payload. |
| `DynamicJsonDocument sendRequest(DynamicJsonDocument payload, const char *method = "GET")` | Sends a request with a JSON payload to the stored URL. |
| `DynamicJsonDocument sendRequest(const char *url, DynamicJsonDocument payload, const char *method = "GET")` | Sends a request with a JSON payload to the supplied URL. |

Example request setup:

```cpp
ApexBridge apex("<your-schema>", "/pls/apex", clientApex);
apex.setToken("<your-bearer-token>"); // Omit when the endpoint does not require authentication.
apex.prepareURL("sensor", "data");
apex.addParameter("id", "123");

DynamicJsonDocument response = apex.sendRequest();
Serial.println(response["status"].as<String>());
```

For POST requests, create a `DynamicJsonDocument`, populate it, and pass it to `sendRequest(payload, "POST")`.

See the [full documentation](docs/README.md) for [architecture details](docs/architecture.md), the [API reference](docs/api-reference.md), and [troubleshooting](docs/examples-and-troubleshooting.md).

## Request behavior

- The library connects to `apex.oracle.com` on port `443`.
- Supported method strings are uppercase `GET` and `POST`.
- Query parameter names and values are appended as provided. ApexBridge does not URL-encode them.
- Responses are returned as `DynamicJsonDocument` with a capacity of 1024 bytes.
- ApexBridge does not expose the HTTP status code or JSON deserialization errors. A connection failure or an unusable response can therefore appear as an empty document.
- The response reader waits up to five seconds for data. It prints received response bodies to `Serial`; timeout messages appear only when `BRIDGE_DEBUG` is enabled.

## Examples

The repository includes sketches for both supported board families:

- ESP8266:
  - [basic-read-time.ino](examples/ESP8266/basic-read-time.ino)
  - [post-sensor-data.ino](examples/ESP8266/post-sensor-data.ino)
  - [get-with-params.ino](examples/ESP8266/get-with-params.ino)
- ESP32:
  - [basic-read-time.ino](examples/ESP32/basic-read-time.ino)
  - [post-sensor-data.ino](examples/ESP32/post-sensor-data.ino)
  - [get-with-params.ino](examples/ESP32/get-with-params.ino)

Both sketches use the `time/now` APEX resource and expect the response to contain `full_timestamp` and `year` fields.

## PlatformIO

The PlatformIO configuration builds the library for ESP8266 and ESP32 and provides native unit tests for URL construction, GET authentication and JSON parsing, and POST payload serialization.

```sh
pio run -e esp8266
pio run -e esp32
pio test -e native
```

The native tests use a fake Arduino client and do not require a board, Wi-Fi credentials, or an APEX endpoint.
Run `make help` to see the equivalent Make targets, or `make check` to run the native tests followed by both board builds.

## Contributing and security

See [CONTRIBUTING.md](CONTRIBUTING.md) for verification and pull request guidance. Report vulnerabilities as described in [SECURITY.md](SECURITY.md), not in a public issue.

## License

This project is distributed under the MIT License. See [`LICENSE`](LICENSE).
