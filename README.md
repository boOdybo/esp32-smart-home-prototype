# Smart Home v3 | ESP32

![Technical overview: ESP32 Smart Home](readme-assets/overview.svg)

**Embedded systems · IoT prototype · Local web dashboard**

A multi-sensor home-automation prototype that explores how one ESP32 can coordinate distributed I/O, sensor acquisition and relay-state management through a local browser interface.

[Open the interactive browser preview →](https://boodybo.github.io/esp32-smart-home-prototype/) · [Firmware](smart_home/smart_home.ino) · [Hardware configuration](smart_home/config.h)

> [!IMPORTANT]
> **Scope:** Educational prototype for isolated low-voltage bench use only. The browser demo is an offline interface preview, not the controller. This project is not a certified appliance, security system, gas or smoke detector.

## 01 · System at a glance

| Layer | Implementation |
| --- | --- |
| Controller | ESP32, Arduino-ESP32 core |
| I²C expansion | TCA9548A multiplexer, PCF8574 I/O, ADS1115 ADC |
| Inputs | MQ5, DHT22, LDR and ultrasonic channels |
| Output | 14 relay channels, automatic and manual states |
| Interface | ESPAsyncWebServer, AsyncTCP and local WebSocket dashboard |
| Settings | Non-volatile storage using Preferences |
| Concurrency | Separate FreeRTOS sensor, automation and broadcast tasks |

## 02 · System flow

Sensor acquisition, automation and browser broadcasting are separate tasks sharing firmware state. The offline preview displays a layout without live relay controls.

```mermaid
flowchart TD
    A["MQ5 / DHT22 / LDR / ultrasonic"]:::input
    B["Sensor acquisition task"]:::logic
    C["Shared sensor / relay state"]:::data
    D["Automation task"]:::logic
    E["Relay manager"]:::logic
    F["14 relay channels"]:::output
    G["Broadcast task"]:::logic
    H["Local WebSocket dashboard"]:::output
    I["Local command handler"]:::input
    J["Preferences settings"]:::data
    A --> B
    B --> C
    C --> D
    D --> E
    E --> F
    C --> G
    G --> H
    H --> I
    I --> E
    I --> J
    classDef input fill:#123E43,stroke:#2DD4BF,color:#E6FFFB,stroke-width:2px
    classDef logic fill:#173C62,stroke:#60A5FA,color:#EFF6FF,stroke-width:2px
    classDef data fill:#553E20,stroke:#F59E0B,color:#FFF7DB,stroke-width:2px
    classDef output fill:#184A36,stroke:#4ADE80,color:#ECFDF5,stroke-width:2px
    classDef guard fill:#334155,stroke:#94A3B8,color:#F1F5F9,stroke-width:2px
```

**Color key:** Teal = input · Blue = processing · Amber = settings/storage · Green = output · Slate = constraints


## 03 · Explore the interface

The standalone preview contains overview, relays, sensors, settings and voice tabs. It lets visitors explore the layout without connecting to an ESP32, requesting camera or microphone access, capturing data, sending commands or operating any relay. Relay and sensor cards deliberately display offline status; settings and voice interaction are disabled.

Open `docs/index.html` locally in a browser. No internet service or hardware is required for the preview.

## 04 · Repository structure

| Path | Purpose |
| --- | --- |
| [smart_home/smart_home.ino](smart_home/smart_home.ino) | Main firmware, tasks, relay manager and local web services |
| [smart_home/config.h](smart_home/config.h) | Pin definitions, I²C map and demo configuration |
| [smart_home/web_page.h](smart_home/web_page.h) | Embedded dashboard served by the firmware |
| [docs/index.html](docs/index.html) | Self-contained, offline educational browser preview |

## 05 · Build and review

1. Open `smart_home/smart_home.ino` in Arduino IDE.
2. Select the ESP32 board target `esp32:esp32:esp32`.
3. Install compatible ESPAsyncWebServer, AsyncTCP, Adafruit ADS1X15 and Adafruit DHT libraries.
4. Review the I²C addresses, GPIO definitions and local network configuration in `config.h`. The shipped AP password is only a placeholder.
5. Compile the sketch. No physical device is required for the build verification.

The compatible build used Arduino-ESP32 **3.3.8**, ESP Async WebServer **3.12.0** and official ESP32Async AsyncTCP **3.5.0** (tag `v3.5.0`, commit `5bd9e2dbde8de5d0652e8e69565b8b561d866f18`). An older preinstalled AsyncTCP 1.1.4 was incompatible. The verified version was isolated to the build environment, not bundled or installed over existing libraries.

## 06 · Verification and limitations

| Check | Result |
| --- | --- |
| ESP32 firmware compilation | Passed |
| Flash usage | 1,103,019 bytes (84%) |
| Static RAM usage | 47,928 bytes (14%) |
| Offline JavaScript syntax and tab interaction | Passed |
| Hardware, relay loading and sensor calibration | Not verified in this pass |

Firmware is intended for controlled, isolated low-voltage learning experiments, not production deployment or live building systems. No physical device was flashed or tested in this preparation pass. The local release excludes personal data, private settings, measurement history and assets.
