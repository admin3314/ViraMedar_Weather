<div align="center">

<img src="assets/ViraMedar_Weather_Banner.png" alt="ViraMedar Weather — Smart Weather Display Library" width="100%">

# ViraMedar Weather

### A flexible weather display and web dashboard library for ESP8266

<p>
  <a href="https://github.com/admin3314/ViraMedar_Weather"><img src="https://img.shields.io/badge/Platform-ESP8266-0A84FF?style=for-the-badge&logo=esphome&logoColor=white" alt="ESP8266"></a>
  <a href="https://github.com/admin3314/ViraMedar_Weather/blob/main/library.properties"><img src="https://img.shields.io/badge/Version-1.1.0-00B8D9?style=for-the-badge" alt="Version 1.1.0"></a>
  <a href="https://github.com/admin3314/ViraMedar_Weather/blob/main/LICENSE"><img src="https://img.shields.io/badge/License-MIT-18A058?style=for-the-badge" alt="MIT License"></a>
  <a href="https://github.com/admin3314/ViraMedar_Weather"><img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++"></a>
</p>

**Live weather. Local sensing. A dashboard you can extend.**

[English](README.md) · [فارسی](README_FA.md) · [Examples](examples/SmartWeatherDisplay)

</div>

---

## Overview

**ViraMedar Weather** is an ESP8266 library for building a connected weather station around a Wemos D1 mini. It combines an OLED interface, optional indoor sensing, online weather data and a configurable web dashboard—while keeping the application sketch clear and approachable.

The library handles its internal display, sensor, Wi-Fi and web-server components. Your sketch remains the place to configure the hardware and application settings.

## At a glance

| <img src="https://img.shields.io/badge/01-Weather-0A84FF?style=flat-square" alt="Weather"> | <img src="https://img.shields.io/badge/02-Display-00B8D9?style=flat-square" alt="Display"> | <img src="https://img.shields.io/badge/03-Web%20UI-7C5CFC?style=flat-square" alt="Web UI"> |
|:---:|:---:|:---:|
| Current conditions and forecasts from OpenWeatherMap | SH1106 128×64 OLED pages with configurable rotation | Browser dashboard for setup, settings and live data |
| <img src="https://img.shields.io/badge/04-Sensors-18A058?style=flat-square" alt="Sensors"> | <img src="https://img.shields.io/badge/05-Customization-FF9F0A?style=flat-square" alt="Customization"> | <img src="https://img.shields.io/badge/06-Memory%20Aware-64748B?style=flat-square" alt="Memory aware"> |
| Optional SHT31 indoor temperature and humidity | Add your own HTML, CSS and JavaScript | PROGMEM web assets and chunked dashboard delivery |

## Features

- **Online weather:** current conditions and forecast data from OpenWeatherMap.
- **OLED interface:** SH1106 128×64 display with configurable I2C pins and address.
- **Indoor monitoring:** optional SHT31 temperature and humidity sensor.
- **Forecast visualization:** 24-hour temperature chart.
- **Configurable pages:** choose OLED page order, duration and startup page.
- **Location setup:** select a city from the built-in catalogue or enter coordinates manually.
- **Web configuration:** manage Wi-Fi setup, API key, location and device settings from the dashboard.
- **Custom dashboard extensions:** inject your own HTML, CSS and JavaScript through `CustomWeb.h`.
- **No LittleFS requirement:** dashboard resources are embedded in program memory.
- **ESP8266-conscious delivery:** dashboard content is sent in chunks to reduce temporary heap allocations.

## Hardware

| Component | Requirement / default |
|---|---|
| Controller | ESP8266 — Wemos D1 mini |
| OLED | SH1106, 128×64, I²C |
| OLED address | `0x3C` |
| I²C SDA | `D2` |
| I²C SCL | `D1` |
| Indoor sensor | SHT31 (optional) |
| SHT31 address | `0x44` |

### Connection reference

```text
Wemos D1 mini          SH1106 OLED
---------------------------------
3V3                    VCC
GND                    GND
D2                     SDA
D1                     SCL

Wemos D1 mini          SHT31 (optional)
---------------------------------------
3V3                    VIN
GND                    GND
D2                     SDA
D1                     SCL
```

The library manages its own OLED, SHT31, Wi-Fi and web-server objects. **Do not create duplicate driver objects for the same hardware.**

## Quick start

1. Install the library ZIP using **Arduino IDE → Sketch → Include Library → Add .ZIP Library**.
2. Install the dependencies listed in [`library.properties`](library.properties).
3. Select **Wemos D1 mini** (ESP8266) as the target board.
4. Open **File → Examples → ViraMedar Weather → SmartWeatherDisplay**.
5. Configure the hardware and application settings in the example.
6. Upload the sketch, connect to the device setup flow, then configure the OpenWeatherMap API key and location in the dashboard.

> Start with the supplied example. It exposes the hardware pins, addresses, time-zone setting, update interval, library object and optional web extension.

## Customize the web dashboard

Open:

```text
examples/SmartWeatherDisplay/CustomWeb.h
```

The extension is divided into three independent sections:

| Definition | Purpose |
|---|---|
| `CUSTOM_WEB_HTML` | Additional dashboard markup |
| `CUSTOM_WEB_CSS` | Custom styles |
| `CUSTOM_WEB_JS` | Browser-side behavior |

The library retains control of the branded page shell, system API routes and footer. Keep system element IDs and `/api/...` endpoints unchanged when extending the dashboard. Each custom section can be disabled independently by setting its pointer to `nullptr` in `VIRA_CUSTOM_WEB`.

## Application flow

```text
Your sketch
    │
    ├── Configure hardware and application settings
    │
    └── weather.begin()
             │
             ├── Wi-Fi / device setup
             ├── OLED and optional SHT31
             ├── Weather service
             └── Web dashboard
                      │
                      └── CustomWeb.h extensions

loop()
    └── weather.update()
```

Apply configuration before calling `weather.begin()`. Call `weather.update()` continuously from `loop()`.

## Dependencies

Install the dependencies declared in [`library.properties`](library.properties). The Wi-Fi dependency must provide the `ViraWC.h` interface used by this library.

## Repository layout

```text
ViraMedar_Weather/
├── examples/
│   └── SmartWeatherDisplay/
│       ├── CustomWeb.h
│       └── SmartWeatherDisplay.ino
├── src/
├── assets/
├── CHANGELOG.md
├── LICENSE
├── LICENSE_THINGPULSE.txt
├── THIRD_PARTY_NOTICES.txt
├── library.properties
├── README.md
└── README_FA.md
```

## Release

### Version 1.1.0

- Prepared the library source, examples and metadata for public distribution.
- Removed obsolete commented-out code and nonessential source comments.
- Added ViraMedar author attribution throughout project-owned source and examples.
- Updated Arduino library metadata and release documentation.
- Replaced personal credentials and location values in the example sketch with setup placeholders.
- Preserved the 1.0.8 runtime behavior, including chunked dashboard delivery.

See [`CHANGELOG.md`](CHANGELOG.md) for the version history.

## License and third-party notices

ViraMedar-authored portions are distributed under the [MIT License](LICENSE). Third-party code retains its original notices. ThingPulse-derived files include their original MIT license text; see [`LICENSE_THINGPULSE.txt`](LICENSE_THINGPULSE.txt) and [`THIRD_PARTY_NOTICES.txt`](THIRD_PARTY_NOTICES.txt).

---

<div align="center">

**Designed and developed by Mostafa MirMousavi (ViraMedar)**

[GitHub](https://github.com/admin3314) · [ViraMedar](https://github.com/admin3314/ViraMedar_Weather)

**Build Smarter. Live Better.**

</div>
