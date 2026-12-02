# API Reference

[Back to docs index](README.md) | [Repository root](../README.md)

All public symbols are declared in [`src/ApexBridge.h`](../src/ApexBridge.h).

## Compile-Time Macros

| Macro | Default | Description |
| --- | --- | --- |
| `APEX_HOST` | `"apex.oracle.com"` | Target hostname for `client->connect()`. |
| `APEX_PORT` | `443` | Target port for `client->connect()`. |
| `MAX_RESPONSE_TIME` | `5000` | Maximum wait time in milliseconds for HTTP response data. |
| `BRIDGE_DEBUG` | Commented out | Uncomment in `src/ApexBridge.h` or define via build flags to print debug logs to `Serial`. |

## Constructor

### `ApexBridge(String schema, String base_path, Client &client)`

Initializes an `ApexBridge` instance.

- `schema`: Oracle APEX workspace schema name.
- `base_path`: Base URL prefix (typically `"/pls/apex"`).
- `client`: Reference to a configured `Client` (for example, `WiFiClientSecure`).

## Methods

### `void setToken(String token)`

Stores the Bearer token used in the `Authorization` header for subsequent requests.

### `String prepareURL(String module, String resource)`

Builds `<base_path>/<schema>/<module>/<resource>`, stores it as the internal `last_endpoint`, and returns the resulting `String`.

### `String prepareURL(String schema, String module, String resource)`

Builds `<base_path>/<schema>/<module>/<resource>` using the provided `schema` instead of the constructor default, stores it as `last_endpoint`, and returns it.

### `void addParameter(String param, String value)`

Appends `?param=value` (or `&param=value` if `?` is already present) to `last_endpoint`. Values are appended raw without URL encoding.

### `void addParameter(String &url, String param, String value)`

Appends `?param=value` (or `&param=value`) to the supplied `url` string.

### `void addPath(String path)`

Appends `/<path>` to `last_endpoint`.

### `void addPath(String &url, String path)`

Appends `/<path>` to the supplied `url` string.

### `DynamicJsonDocument sendRequest(const char* method = "GET")`

Sends a request to `last_endpoint` with an empty JSON payload. Supported `method` values are `"GET"` and `"POST"`.

### `DynamicJsonDocument sendRequest(DynamicJsonDocument payload, const char* method = "GET")`

Sends a request to `last_endpoint` with the given `payload`.

### `DynamicJsonDocument sendRequest(const char* url, DynamicJsonDocument payload, const char* method = "GET")`

Sends a request to the explicit `url` with the given `payload`. Returns a `DynamicJsonDocument(1024)` containing the parsed JSON response, or an empty document on connection, timeout, or deserialization failure.
