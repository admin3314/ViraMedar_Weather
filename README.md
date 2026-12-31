# ViraMedar Weather 1.1.0

ESP8266 weather display library for Wemos D1 mini, with an OLED interface and an editable web dashboard.

**Author:** Mostafa MirMousavi (ViraMedar)
**Project:** ViraMedar — [@viramedar](https://github.com/admin3314)  
**Target:** ESP8266  
**Release:** 1.1.0  

## Features

- SH1106 128×64 OLED interface with configurable I2C pins and address.
- Optional SHT31 indoor temperature and humidity monitoring.
- Wi-Fi setup and device configuration through the web dashboard.
- OpenWeatherMap current weather and forecast retrieval.
- 24-hour temperature forecast chart.
- Configurable OLED pages, order, duration and start page.
- City selection from the built-in catalogue and manual coordinate entry.
- API key management and device settings reset from the dashboard.
- Custom HTML, CSS and JavaScript extensions through `CustomWeb.h`.
- Dashboard resources embedded in program memory; no LittleFS setup required.
- Chunked dashboard delivery to reduce temporary heap allocations on ESP8266.

## Installation

1. Install the ZIP through Arduino IDE → Sketch → Include Library → Add .ZIP Library.
2. Install the dependencies listed in `library.properties`.
3. Select an ESP8266 board such as Wemos D1 mini.
4. Open **File → Examples → ViraMedar Weather → SmartWeatherDisplay**.
5. Configure Wi-Fi through the device setup flow, then enter the OpenWeatherMap API key and location in the dashboard.

## Hardware

- ESP8266 Wemos D1 mini
- SH1106 128×64 I2C OLED (default address `0x3C`)
- SHT31 sensor (optional, default address `0x44`)

The default Wemos D1 mini I2C pins are SDA `D2` and SCL `D1`. The library owns its OLED, SHT31, Wi-Fi and web-server objects. Do not create duplicate driver objects for the same hardware.

## Dependencies

See `library.properties` for the Arduino dependency list. The Wi-Fi dependency must provide the `ViraWC.h` interface used by this library.

## Custom dashboard content

Edit `examples/SmartWeatherDisplay/CustomWeb.h`. The extension provides three independent fields:

- `CUSTOM_WEB_HTML` for additional dashboard markup.
- `CUSTOM_WEB_CSS` for styles.
- `CUSTOM_WEB_JS` for browser-side behavior.

The library retains control of its branded page shell, system API routes and footer. Keep system element IDs and `/api/...` endpoints unchanged when extending the dashboard. Each extension field can be disabled independently by setting its pointer to `nullptr` in `VIRA_CUSTOM_WEB`.

## Example configuration

The `SmartWeatherDisplay` sketch exposes the I2C pins, OLED and SHT31 addresses, time zone, weather update interval, library object and optional web extension. Apply configuration before calling `weather.begin()`. Call `weather.update()` continuously from `loop()`.

## Release notes

### 1.1.0

- Prepared source and examples for public repository distribution.
- Removed obsolete commented-out code and nonessential source comments.
- Added ViraMedar author attribution to project source and examples.
- Updated Arduino library metadata and release documentation.
- Removed personal Wi-Fi credentials, API key and coordinates from the basic example.
- Preserved the 1.0.8 runtime implementation and dashboard chunked-response behavior.

No feature removal is intended in this release.

## Third-party notices and licensing

Third-party code retains its original notices. ThingPulse-derived files include their MIT license text, and `THIRD_PARTY_NOTICES.txt` records the relevant attribution. The license for ViraMedar-authored portions should be selected by the repository owner before publishing a public source license.

## Repository release

Use the Git tag `v1.1.0` for this release. Review the dependency versions and run a clean Arduino CLI or Arduino IDE compile for the ESP8266 Wemos D1 mini before publishing the GitHub release.
