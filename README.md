# Smart Home v3 | ESP32

**Embedded systems · IoT prototype · Local web dashboard**

A multi-sensor home-automation prototype that explores how one ESP32 can coordinate distributed I/O, sensor acquisition and relay-state management through a local browser interface.

[Open the interactive browser preview →](https://boodybo.github.io/esp32-smart-home-prototype/) · [Firmware](smart_home/smart_home.ino) · [Hardware configuration](smart_home/config.h)

> **Scope:** Educational prototype for isolated low-voltage bench use only. The browser demo is an offline interface preview, not the controller. This project is not a certified appliance, security system, gas or smoke detector.

## System at a glance

| Layer | Implementation |
| --- | --- |
| Controller | ESP32, Arduino-ESP32 core |
| I²C expansion | TCA9548A multiplexer, PCF8574 I/O, ADS1115 ADC |
| Inputs | MQ5, DHT22, LDR and ultrasonic channels |
| Output | 14 relay channels, automatic and manual states |
| Interface | ESPAsyncWebServer, AsyncTCP and local WebSocket dashboard |
| Settings | Non-volatile storage using Preferences |
| Concurrency | Separate FreeRTOS sensor, automation and broadcast tasks |

```mermaid
flowchart LR
    A[Sensor inputs] --> B[Sensor acquisition task]
    B --> C[Shared state]
    C --> D[Automation task]
    D --> E[Relay manager]
    C --> F[Broadcast task]
    F --> G[Local web dashboard]
    G --> H[Command handler]
    H --> E
    H --> I[Preferences]
```

## Explore the interface

The standalone preview contains overview, relays, sensors, settings and voice tabs. It lets visitors explore the layout without connecting to an ESP32, requesting camera or microphone access, capturing data, sending commands or operating any relay. Relay and sensor cards deliberately display offline status; settings and voice interaction are disabled.

Open `docs/index.html` locally in a browser. No internet service or hardware is required for the preview.

## Repository structure

| Path | Purpose |
| --- | --- |
| [smart_home/smart_home.ino](smart_home/smart_home.ino) | Main firmware, tasks, relay manager and local web services |
| [smart_home/config.h](smart_home/config.h) | Pin definitions, I²C map and demo configuration |
| [smart_home/web_page.h](smart_home/web_page.h) | Embedded dashboard served by the firmware |
| [docs/index.html](docs/index.html) | Self-contained, offline educational browser preview |

## Build and review

1. Open `smart_home/smart_home.ino` in Arduino IDE.
2. Select the ESP32 board target `esp32:esp32:esp32`.
3. Install compatible ESPAsyncWebServer, AsyncTCP, Adafruit ADS1X15 and Adafruit DHT libraries.
4. Review the I²C addresses, GPIO definitions and local network configuration in `config.h`. The shipped AP password is only a placeholder.
5. Compile the sketch. No physical device is required for the build verification.

The compatible build used Arduino-ESP32 **3.3.8**, ESP Async WebServer **3.12.0** and official ESP32Async AsyncTCP **3.5.0** (tag `v3.5.0`, commit `5bd9e2dbde8de5d0652e8e69565b8b561d866f18`). An older preinstalled AsyncTCP 1.1.4 was incompatible. The verified version was isolated to the build environment, not bundled or installed over existing libraries.

## Verification and limitations

| Check | Result |
| --- | --- |
| ESP32 firmware compilation | Passed |
| Flash usage | 1,103,019 bytes (84%) |
| Static RAM usage | 47,928 bytes (14%) |
| Offline JavaScript syntax and tab interaction | Passed |
| Hardware, relay loading and sensor calibration | Not verified in this pass |

Firmware is intended for controlled, isolated low-voltage learning experiments, not production deployment or live building systems. No physical device was flashed or tested in this preparation pass. The local release excludes personal data, private settings, measurement history and assets.
