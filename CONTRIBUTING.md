# Contributing

Contributions to ApexBridge should keep the Arduino library usable on ESP8266 and ESP32 boards.

## Before opening a pull request

1. Keep changes focused on one bug or feature.
2. Check that the library metadata in `library.properties` and `library.json` remains consistent when changing package details or dependencies.
3. Do not commit Wi-Fi credentials, access tokens, private endpoints, or other secrets. Use placeholders in examples.
4. Describe behavior changes and any compatibility impact in the pull request.

## Verify changes

Run the PlatformIO checks from the repository root:

```sh
pio test -e native
pio run -e esp8266
pio run -e esp32
```

The native tests cover URL construction and simulated GET and POST request handling. The board environments compile the library for each supported target. They do not upload firmware.

The example sketches can also be compiled in the Arduino IDE with ArduinoJson 6 installed and the corresponding board selected. Running the examples requires valid Wi-Fi credentials, an APEX schema with the `time/now` resource, and a network client configured to validate the server certificate. Do not include real credentials in a pull request.

## Pull requests

Use a descriptive Conventional Commit title, such as `fix: correct ESP32 certificate setup`. Include:

- The behavior changed and why.
- The boards and example sketches compiled.
- Any hardware or endpoint checks performed.
- Known limitations or compatibility changes.

If a check could not be performed, state that in the pull request instead of implying it passed.

## Releases

The Release Please workflow opens or updates a release pull request after changes reach `main`. Use Conventional Commit prefixes such as `fix:` and `feat:` so the workflow can determine the version increment. The release pull request synchronizes the version in `library.json` and `library.properties` with `.release-please-manifest.json`.

GitHub Actions must be allowed to create pull requests in the repository settings. The workflow uses `GITHUB_TOKEN` by default. Set a `RELEASE_PLEASE_TOKEN` repository secret if release pull requests should trigger other workflows, such as CI.
