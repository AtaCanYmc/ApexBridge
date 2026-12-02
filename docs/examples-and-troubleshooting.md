# Examples and Troubleshooting

[Back to docs index](README.md) | [Repository root](../README.md)

## Board Examples

The repository provides ready-to-compile sketches for both supported platforms:

- [`examples/ESP8266/basic-read-time.ino`](../examples/ESP8266/basic-read-time.ino)
- [`examples/ESP32/basic-read-time.ino`](../examples/ESP32/basic-read-time.ino)

Both sketches use the root certificate defined in [`src/OracleApexCertificate.h`](../src/OracleApexCertificate.h) to verify `apex.oracle.com` over TLS.

## Enabling Debug Output

`ApexBridge` suppresses internal diagnostic logs unless `BRIDGE_DEBUG` is defined. To enable debug output on `Serial`, add `-DBRIDGE_DEBUG=1` to `build_flags` in `platformio.ini` or uncomment `#define BRIDGE_DEBUG 1` in `src/ApexBridge.h`.

## Common Failure Modes

| Symptom | Likely Cause | Resolution |
| --- | --- | --- |
| `sendRequest()` returns an empty `DynamicJsonDocument` | TLS certificate validation failed or `WiFiClientSecure` is not configured. | Verify `setTrustAnchors` (ESP8266) or `setCACert` (ESP32) is called with `ORACLE_APEX_ROOT_CA` before `sendRequest()`. |
| `sendRequest()` returns an empty document on valid endpoint | Response exceeded `MAX_RESPONSE_TIME` (5000 ms) or 1024-byte JSON capacity. | Enable `BRIDGE_DEBUG` to inspect raw response bodies and timeout messages on `Serial`. |
| `Authorization` header is missing | Token length is 1 character or less. | Ensure `setToken()` is called with the full Bearer token string. |
| Method is ignored and returns empty document | Lowercase method string passed (for example `"get"`). | Pass uppercase `"GET"` or `"POST"`. |
