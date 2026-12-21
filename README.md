# Tactility JC3248W535C Apps

Independent applications for the Guition JC3248W535C running Tactility OS v0.7.0.

## Requirements

- Tactility SDK **v0.7.0**
- ESP-IDF **v5.5.2**
- Target: **ESP32-S3**
- Python 3 and the Tactility build tool v3.3.0

Do not flash `.app` packages with esptool. They are application packages, not firmware images.

## Applications

- `BatteryMonitor/`: battery-voltage monitor prototype using ESP32-S3 ADC1 channel 4 (GPIO5).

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
