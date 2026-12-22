# Hardware notes

## ESP32 pin mapping

- HX711 DT/DOUT: GPIO 4
- HX711 SCK/CLK: GPIO 5
- Buzzer signal: GPIO 19

## Firmware configuration to verify

- Wi-Fi SSID and password
- HX711 calibration factor and offset
- Empty-container tare / weight handling
- Maximum saline capacity (currently 500 ml)
- Low-level alert threshold (currently 50 ml)

Check all wiring and recalibrate on the assembled device before testing.
