# Smart Saline Monitoring System

An IoT-based saline monitoring prototype that estimates the remaining saline volume using a load cell and an ESP32. A web dashboard displays live measurements and status, while a buzzer and dashboard alert indicate when the saline level reaches the low-level threshold.

## Features

- Live saline weight and estimated volume monitoring
- ESP32 Wi-Fi connectivity
- HX711 load-cell interface
- Web API endpoint for dashboard readings (`/weight`)
- Local buzzer alert when saline volume is at or below **50 ml**
- Dashboard-ready JSON measurements, including volume, percentage, and status

## Hardware

- ESP32 development board
- HX711 load-cell amplifier
- Load cell
- Buzzer
- Saline container and supporting frame/platform
- Jumper wires and suitable power supply

## Firmware setup

1. Install the Arduino IDE.
2. Install the ESP32 board package.
3. Install the **HX711** library.
4. Open `firmware/esp32/Smart_Saline_ESP32.ino`.
5. Update the Wi-Fi credentials near the top of the sketch:
   ```cpp
   const char* WIFI_SSID = "YOUR_WIFI_NAME";
   const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
   ```
6. Confirm the pin connections and calibration values for your own hardware.
7. Select the correct ESP32 board and COM port, then upload the sketch.
8. Open Serial Monitor at **115200 baud** and note the ESP32 IP address.

## Pin connections

| Module | ESP32 pin |
|---|---:|
| HX711 DT / DOUT | GPIO 4 |
| HX711 SCK / CLK | GPIO 5 |
| Buzzer signal | GPIO 19 |

Connect the HX711 power and ground according to the module requirements. Connect the load cell to the HX711 terminals using the wiring labels supplied with the sensor.

## Dashboard connection

The firmware exposes:

- `http://<ESP32-IP>/` — basic device status
- `http://<ESP32-IP>/weight` — live JSON measurements

Configure the dashboard to poll the `/weight` endpoint on the same Wi-Fi network. The endpoint returns fields such as `volume_ml`, `percentage`, `threshold_ml`, `alert`, and `status`.

## Calibration and safety notes

The sketch currently contains calibration values from a previous test setup. **They are not universal.** Recalibrate the load cell with the actual container and mounting arrangement before relying on measurements. The firmware assumes approximately 1 gram per millilitre and caps the displayed volume at 500 ml; this is an approximation for the prototype, not a clinical measurement.

This is an academic prototype and is **not intended for clinical use**. It must not be used to control or make decisions about patient infusion.

## Repository structure

```text
Smart-Saline-Monitoring-System/
├── dashboard/                  # Place the dashboard source project here
├── docs/                       # Project documentation and diagrams
├── firmware/
│   └── esp32/
│       └── Smart_Saline_ESP32.ino
├── .gitignore
└── README.md
```

## Contributors

Add your project team members and guide details here.

## License

Add a license if you intend to permit reuse. Until then, all rights are reserved by the repository owner.
