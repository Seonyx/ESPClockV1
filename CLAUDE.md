# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Hardware Target

Both sketches run on **ESP8266 (Wemos D1 Mini)**. Target board in Arduino IDE: `LOLIN(WEMOS) D1 R2 & mini`.

## Sketches

### `sketch_nov25aclock/`
NTP clock using the **Adafruit** library stack (Adafruit_GFX + Adafruit_SSD1306_Wemos_Mini_OLED). Initializes display at I2C address `0x3C`, shows a startup sequence during WiFi connect and NTP sync, then polls every second.

- `daylightOffset_sec = 3600` handles CEST (summer) offset; `gmtOffset_sec = 3600` is the base CET offset.
- Display updates unconditionally every 1 s via `delay(1000)`.

### `sketch_nov25aScanner/`
NTP clock using the **U8g2** library. Uses non-default I2C pins: `Wire.begin(14, 12)` (D5=SDA, D6=SCL). Uses `U8G2_SSD1306_128X64_NONAME_F_HW_I2C` constructor even though the physical display may be SH1106 — this was intentional to suppress a left-side garbage band artifact.

- Display updates only when the epoch second changes (avoids unnecessary redraws).
- `gmtOffset_sec = 3600`, `daylightOffset_sec = 0` — DST label is derived from `tm_isdst` at display time rather than via the NTP offset.

## Build & Upload

There is no CLI build system. Use **Arduino IDE** with the ESP8266 board package installed. No Makefile or `arduino-cli` configuration is present.

To flash a sketch: open the `.ino` file in Arduino IDE, select the board, select the serial port, and click Upload.

## Libraries (under `libraries/`)

| Library | Purpose |
|---|---|
| `Adafruit_BusIO` | I2C/SPI abstraction; required by Adafruit_SSD1306 |
| `Adafruit_GFX_Library` | Graphics primitives and fonts for Adafruit drivers |
| `Adafruit_SSD1306_Wemos_Mini_OLED` | SSD1306 OLED driver (Wemos variant) |
| `U8g2` | Alternative graphics library; used by the Scanner sketch |
| `U8g2_for_Adafruit_GFX` | Adapter that lets U8g2 fonts work with Adafruit_GFX |

## WiFi / NTP

Both sketches hardcode SSID/password (`Tenda_2B2AB0`) and NTP server (`pool.ntp.org`). There is no secrets file or header abstraction — credentials live directly in the `.ino` files.
