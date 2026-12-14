# IoT Smart Guard

> **Exploration Project**
>
> This repository is a personal exploration project. I built it to try ideas out and learn in public, so expect unfinished edges and changing directions. It is not maintained as a finished product.

## Description

IoT Smart Guard is a PlatformIO Arduino firmware sketch for the nodemcuv2 board on the espressif8266 platform. It reads a sound sensor, a PIR motion sensor, and a DHT11 temperature and humidity sensor, drives three LEDs and a buzzer from those readings, and sends the values to Blynk virtual pins and to a local XAMPP server over HTTP.

At startup the sketch starts the DHT sensor, connects to WiFi, starts Blynk, and schedules two timers. One timer sends readings to Blynk every 3 seconds, but only values that changed enough since the last send. The other timer posts readings to XAMPP every 1 second while WiFi is connected. The main loop handles a hold-to-toggle button, prints the mapped sound level to the serial monitor, and updates the LEDs and buzzer locally.

## Project Contents

- `.github/PULL_REQUEST_TEMPLATE.md`: checklist asking for a clean `pio run`, a hardware test note, and confirmation that no credentials were added.
- `.gitignore`: excludes the `.pio` build folder and VS Code files such as `.vscode/launch.json` and `.vscode/c_cpp_properties.json`.
- `CODE_OF_CONDUCT.md`: conduct expectations for issues and pull requests, plus private reporting through the GitHub profile.
- `CONTRIBUTING.md`: build instructions and review notes for changes to this repository.
- `LICENSE`: the MIT License text for this project.
- `README.md`: this file, with the pin map, library list, and running notes.
- `SECURITY.md`: explains that this exploration firmware is not for production use and gives private reporting steps.
- `include/README`: stock PlatformIO note for the include directory. This project has no header files of its own yet.
- `lib/README`: stock PlatformIO note for the library directory. This project keeps no local libraries here, since dependencies come from `platformio.ini`.
- `platformio.ini`: the single `nodemcuv2` environment. It sets `platform = espressif8266`, `board = nodemcuv2`, `framework = arduino`, and `monitor_speed = 115200`. Its `lib_deps` list pins `adafruit/DHT sensor library@^1.4.6`, `blynkkk/Blynk@^1.0.1`, and `mbed-iop/WIZwiki-7500_Blynk@0.0.0+sha.ba922c4e9aee`.
- `src/main.cpp`: the only firmware source file, at 212 lines. It includes `Arduino.h`, `DHT.h`, `ESP8266WiFi.h`, `BlynkSimpleEsp8266.h`, `Blynk/BlynkTimer.h`, and `ESP8266HTTPClient.h`, then reads the sensors, applies the thresholds below, and sends data to Blynk and XAMPP.
- `test/README`: stock PlatformIO note for the test directory. This project has no test code in the repository yet.

Pin and sensor map from `src/main.cpp`:

| Constant | Pin | What the firmware does with it |
| --- | --- | --- |
| `SOUND_PIN` | A0 | Reads the sound sensor with `analogRead`. The raw value goes to Blynk virtual pin V0 and to the XAMPP `sound` field. In the main loop the value is mapped from 0 to 1023 onto 0 to 100, and a mapped value above 40 counts as a loud sound. |
| `PIR_PIN` | D2 | Reads the PIR motion sensor as a digital input. The state goes to Blynk virtual pin V1 and to the XAMPP `motion` field, and it drives `PIR_LED` directly. |
| `DHT_PIN` | D1 | Data pin for the DHT11 sensor (`DHTTYPE` is `DHT11`). Temperature goes to Blynk virtual pin V2 and humidity goes to V3. Both values also go to the XAMPP `temp` and `hum` fields. |
| `DHT_LED` | D3 | Output. Turns on when the DHT11 reports a temperature above 30 or a humidity above 70. |
| `PIR_LED` | D4 | Output. Mirrors the PIR sensor state. |
| `SOUND_LED` | D5 | Output. Turns on for a detected loud sound and stays on for 500 ms in the loop. |
| `BUZZER_PIN` | D6 | Buzzer output with active-low logic, so `LOW` sounds the buzzer and `HIGH` silences it. It sounds while motion is detected or a loud sound is detected. |
| `BUTTON_PIN` | D7 | Button input with `INPUT_PULLUP`. Holding the button for 3 seconds toggles the system on and off. |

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

Prerequisites: PlatformIO installed, with the espressif8266 platform for the nodemcuv2 board and the Arduino framework, as set in `platformio.ini`. Wire the sound sensor, PIR sensor, DHT11, three LEDs, buzzer, and button to the pins in the table above before powering the board.

Set your own credentials in `src/main.cpp` before flashing. The values at the top of the file cover the Blynk template and auth token, the WiFi network name and password, and the XAMPP server URL used by `xamppServerUrl`. Treat the credentials set in the source as placeholders for your own setup, and keep real credentials out of version control.

```bash
pio run
pio run -e nodemcuv2
pio run -e nodemcuv2 -t upload
```

Expected behavior after a successful upload:

- The serial monitor at 115200 baud prints progress while WiFi connects, then the sketch starts Blynk and begins the two timers.
- Motion on the PIR sensor lights `PIR_LED` and sounds the buzzer while the motion state stays high.
- A sound whose mapped level goes above 40 lights `SOUND_LED` and sounds the buzzer. The loop also prints each mapped sound level as `Sound Level` on the serial monitor.
- Temperature above 30 or humidity above 70 from the DHT11 lights `DHT_LED`. Readings that fail, shown as `NaN` in the code, leave that LED off.
- Blynk receives V0 for sound, V1 for motion, V2 for temperature, and V3 for humidity. The 3 second timer sends a value only after a change larger than the threshold in the code: more than 10 for sound, any motion change, more than 1.0 for temperature, and more than 2.0 for humidity.
- XAMPP receives an HTTP POST every 1 second while WiFi stays connected, with form fields `sound`, `motion`, `temp`, and `hum`. The response body or the HTTP error code goes to the serial monitor.
- Holding the button on D7 for 3 seconds toggles the system. When the system is off, the loop clears all three LEDs, silences the buzzer, and returns after running the Blynk and timer tasks, so the sending timers still execute.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for the full text.
