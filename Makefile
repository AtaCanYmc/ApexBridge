PIO ?= pio
MAKE ?= make

.PHONY: all build build-esp8266 build-esp32 test test-native check clean help

all: check

build: build-esp8266 build-esp32

build-esp8266:
	$(PIO) run -e esp8266

build-esp32:
	$(PIO) run -e esp32

test: test-native

test-native:
	$(PIO) test -e native

check: test
	$(MAKE) build

clean:
	$(PIO) run -t clean -e native -e esp8266 -e esp32

help:
	@printf '%s\n' \
		'Usage: make [target]' \
		'' \
		'Targets:' \
		'  all            Run native tests and build both ESP targets (default)' \
		'  build          Build ESP8266 and ESP32 firmware targets' \
		'  build-esp8266  Build the ESP8266 target' \
		'  build-esp32    Build the ESP32 target' \
		'  test           Run native unit tests' \
		'  test-native    Run native unit tests without hardware' \
		'  check          Run native tests, then build both ESP targets' \
		'  clean          Remove PlatformIO build output' \
		'  help           Show this target list' \
		'' \
		'Override the PlatformIO executable with: make PIO=/path/to/pio <target>'
