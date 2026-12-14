# Contributing

This repository is a personal exploration project. It stays small on purpose, and changes land when they help me learn from the sketch. Pull requests are welcome, and I may close ones that move the project in a direction I am not exploring.

## Before you open a pull request

Read `platformio.ini` first. The project builds for the nodemcuv2 environment with the espressif8266 platform and the Arduino framework. Keep changes in `src/main.cpp` unless a change belongs in `platformio.ini`.

Run the build from the repository root:

```bash
pio run
```

A pull request that builds cleanly is far easier to review. Say in the description what hardware behavior changed, and mention anything you could not test on a real board.

## Ground rules

Keep credentials out of commits. The sketch holds Blynk, WiFi, and XAMPP server values in `src/main.cpp`, and new secrets should never be added to the repository. Use placeholder values in examples.

Keep the diff focused on one change. Renaming variables while also changing sensor thresholds makes review harder for no benefit.

Follow the style already in `src/main.cpp`. Match the naming and spacing around it rather than reformatting the whole file in a pull request about something else.
