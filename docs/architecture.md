# Architecture

[Back to docs index](README.md) | [Repository root](../README.md)

ApexBridge is a single-class Arduino C++ library (`ApexBridge` in `src/ApexBridge.h` and `src/ApexBridge.cpp`) that communicates with Oracle APEX RESTful Services over HTTPS.

## Design Boundaries

- **Transport delegation**: `ApexBridge` accepts a caller-owned `Client&` reference. It does not instantiate Wi-Fi connections or configure TLS certificates internally.
- **Fixed target host**: `APEX_HOST` (`"apex.oracle.com"`) and `APEX_PORT` (`443`) are fixed at compile time in `src/ApexBridge.h`.
- **Single-request connections**: Each `sendRequest` call opens a connection via `connectApexClient()`, sends `Connection: close`, reads the response, and closes the connection via `closeApexClient()`.

## Request and Response Lifecycle

```mermaid
sequenceDiagram
    participant Sketch as Caller Sketch
    participant Bridge as ApexBridge
    participant Client as Arduino Client (TLS)
    participant APEX as apex.oracle.com:443

    Sketch->>Bridge: prepareURL(module, resource)
    Sketch->>Bridge: addParameter / addPath (optional)
    Sketch->>Bridge: sendRequest(payload, method)
    Bridge->>Client: connect("apex.oracle.com", 443)
    Client->>APEX: TLS Handshake
    Bridge->>Client: HTTP/1.1 GET or POST + Headers + Body
    Client->>APEX: Send Request
    APEX-->>Client: HTTP Response
    Bridge->>Client: readHTTP(body, headers) (5000 ms timeout)
    Bridge->>Bridge: deserializeJson(doc, body)
    Bridge->>Client: stop()
    Bridge-->>Sketch: DynamicJsonDocument(1024)
```

## Memory and Buffer Constraints

- **JSON document capacity**: `sendRequest` allocates a `DynamicJsonDocument doc(1024)` for the parsed response. Payloads or responses larger than 1024 bytes will be truncated or fail deserialization.
- **Response timeout**: `MAX_RESPONSE_TIME` is `5000` ms. If no bytes arrive within 5 seconds while waiting for the response, `readHTTP` aborts and `sendRequest` returns an empty `DynamicJsonDocument`.
- **Bearer token check**: `sendGet` and `sendPost` include the `Authorization: Bearer <token>` header only when `app.token.length() > 1`.
