# Tactility JC3248W535C Apps

Independent applications for the Guition JC3248W535C running Tactility OS v0.7.0.

## Requirements

- Tactility SDK **v0.7.0**
- ESP-IDF **v5.5.2**
- Target: **ESP32-S3**
- Python 3 and the Tactility build tool v3.3.0

Do not flash `.app` packages with esptool. They are application packages, not firmware images.

## Applications

- `BatteryMonitor/`: battery monitor UI prototype; actual ADC reading is unavailable because the v0.7.0 firmware does not export the ADC APIs to external apps.\n- `Calculator/`: basic four-operation calculator.\n- `Snake/`: simple touch-button Snake game.\n- `TwoEleven/`: 4x4 2048 puzzle.
- `Gallery/`: initial SD-card image browser prototype (JPG/JPEG/PNG/BMP).

## Build environment

The SDK release used for this project is:
https://github.com/TactilityProject/Tactility/releases/tag/v0.7.0

Expected local environment variables:
```bash
source /home/ubuntu/esp-idf-v5.5.2/export.sh
export TACTILITY_SDK_PATH=/home/ubuntu/tactility-sdk-local
```

Build each app from its own directory using the SDK's `tactility.py` build command. Consult `python3 tactility.py --help` if the local build tool's CLI differs.

## BatteryMonitor status

The first implementation is a hardware-validation prototype. Its voltage divider ratio (1.33) is a provisional value and must be calibrated against a multimeter. The displayed percentage uses an illustrative single-cell Li-ion voltage curve; confirm the actual battery chemistry and cell count before treating it as meaningful. GPIO5 / ADC1_CH4 must be confirmed against the exact board revision and schematic.

No app in this repository modifies the Tactility firmware.


## New application prototypes (not yet build-verified)

Calculator, Snake and 2048 were added as standalone C applications using only the
Tactility SDK app registration, toolbar and LVGL APIs demonstrated by the v0.7.0
SDK integration example. They intentionally avoid the newer localisation and
window-manager modules used by the current community versions.

These are initial compatibility prototypes, not ports of the complete upstream
apps. They still require compilation with the exact v0.7.0 SDK and physical
testing on the JC3248W535C before being considered stable.
