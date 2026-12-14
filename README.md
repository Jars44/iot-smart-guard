# IoT Smart Guard

> **Exploration Project**
>
> This repository is a personal exploration project. I built it to try ideas out and learn in public, so expect unfinished edges and changing directions. It is not maintained as a finished product.

## Description

IoT Smart Guard is a PlatformIO Arduino sketch for the nodemcuv2 board with the espressif8266 platform. It reads a sound sensor on A0, a PIR motion sensor, and a DHT11 temperature and humidity sensor, then sends the readings to Blynk and can post them to a local XAMPP server. The firmware is in `src/main.cpp` and the PlatformIO configuration is in `platformio.ini`.

## Project Contents

- `.gitignore`: files and folders PlatformIO and VS Code should leave out of version control.
- `CODE_OF_CONDUCT.md`: conduct expectations and how to report a problem privately.
- `CONTRIBUTING.md`: notes on sending changes to this repository.
- `LICENSE`: the MIT License text for this project.
- `README.md`: this file.
- `SECURITY.md`: security reporting notes for an exploration project.
- `include/README`: explains the PlatformIO include directory.
- `lib/README`: explains the PlatformIO library directory.
- `platformio.ini`: PlatformIO settings for the nodemcuv2 environment, including the DHT sensor library and Blynk library dependencies.
- `src/main.cpp`: the Arduino firmware that reads the sensors, drives the LEDs and buzzer, and sends readings to Blynk.
- `test/README`: explains the PlatformIO test directory.

## Project Structure

```text
CODE_OF_CONDUCT.md
CONTRIBUTING.md
.github/
.gitignore
include/
lib/
LICENSE
platformio.ini
README.md
SECURITY.md
src/
test/
```

## Running the Project

Prerequisites: PlatformIO installed, with the espressif8266 platform for the nodemcuv2 board and the Arduino framework, as set in `platformio.ini`.

The sketch in `src/main.cpp` carries its own Blynk, WiFi, and XAMPP server values. Change those values for your own setup before you build for your board.

```bash
pio run
pio run -e nodemcuv2
```

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for the full text.
