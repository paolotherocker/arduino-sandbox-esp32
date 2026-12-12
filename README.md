# arduino-sandbox-esp32

Collection of Arduino sketches for testing ESP32 boards.

## Layout

Each sketch lives in its own folder. The `.ino` file must share the folder name, and each folder holds its own `sketch.yaml` build profile.

```
Blink/
  Blink.ino
  sketch.yaml
```

## Target board

Sketches default to the ESP32-S3 SuperMini, built as `ESP32S3 Dev Module` with USB CDC on boot enabled, using the `esp32:esp32` core 4.0.0.

## Prerequisites

Install [Arduino CLI](https://arduino.github.io/arduino-cli/latest/installation/). The profile installs the board core on first use, so no manual `core install` is needed.

## Compile a sketch

Run from the repository root:

```sh
arduino-cli compile Blink
```

The `default_profile` in `Blink/sketch.yaml` selects the board, core and options.

## Upload a sketch

1. Find the serial port:

   ```sh
   arduino-cli board list
   ```

   Typical names are `/dev/ttyACM0` (Linux), `/dev/cu.usbmodemXXXX` (macOS) and `COMx` (Windows).

2. Compile and upload:

   ```sh
   arduino-cli compile --upload --port <PORT> Blink
   ```

   Or upload an already compiled sketch:

   ```sh
   arduino-cli upload --port <PORT> Blink
   ```

If the board is not detected, hold **BOOT**, press and release **RESET**, then release **BOOT** to enter download mode.

## Add a sketch

1. Create `<Name>/<Name>.ino`.
2. Copy `Blink/sketch.yaml` into the folder and adjust the profile.

## Sketches

| Sketch | Description |
| --- | --- |
| `Blink` | Non-blocking blink of the onboard LED (GPIO48) |
