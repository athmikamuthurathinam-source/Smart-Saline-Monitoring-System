# 💧 Smart Saline Monitoring System

An IoT-based healthcare monitoring prototype designed to monitor the remaining saline level in real time using an ESP32 and an HX711 load cell. The system displays live measurements on a web dashboard and provides automatic alerts when the saline level becomes critically low.

## 🚀 Project Overview

The Smart Saline Monitoring System helps monitor saline consumption by measuring the weight of the saline container. The ESP32 processes the sensor readings and communicates with a web dashboard to display the remaining saline volume.

When the saline level reaches the predefined threshold of **50 ml**, the system activates a buzzer and displays an alert on the dashboard.

## ✨ Key Features

- Real-time saline level monitoring.
- ESP32-based IoT implementation.
- HX711 load cell for weight measurement.
- Live web dashboard for monitoring.
- Automatic buzzer alert.
- Website notification for low saline levels.
- Configurable low-level threshold (50 ml).

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| ESP32 | Microcontroller |
| HX711 | Load cell amplifier |
| Load Cell | Weight measurement |
| Arduino IDE | Firmware development |
| HTML, CSS, JavaScript | Web interface |
| Antigravity | Dashboard development |

## 🔌 Hardware Components

- ESP32 Development Board
- HX711 Load Cell Amplifier
- Load Cell Sensor
- Buzzer
- Jumper Wires
- Saline Container
- Supporting Frame

## ⚙️ Working Principle

1. The load cell measures the weight of the saline container.
2. HX711 converts the sensor signal into readable data.
3. ESP32 processes the readings and estimates the remaining saline volume.
4. The measurements are sent to the web dashboard through Wi-Fi.
5. The dashboard displays the remaining volume and status.
6. When the saline volume reaches 50 ml or below, the buzzer and dashboard alert are activated.

## 📂 Project Structure

```text
Smart-Saline-Monitoring-System/
│
├── dashboard/
│   └── Web Dashboard Files
│
├── firmware/
│   └── esp32/
│       └── Smart_Saline_ESP32.ino
│
├── docs/
│   └── hardware-notes.md
│
├── .gitignore
└── README.md
```

## 🔧 Setup Instructions

1. Clone this repository.
2. Open the ESP32 firmware using Arduino IDE.
3. Install the required ESP32 board package and HX711 library.
4. Configure your Wi-Fi credentials.
5. Verify the sensor connections and calibration values.
6. Upload the firmware to the ESP32.
7. Connect the dashboard to the ESP32 endpoint.
8. Monitor saline levels in real time.

## 🎯 Project Objective

To develop a low-cost IoT-based monitoring prototype that demonstrates real-time saline level measurement and automated low-level notifications.

## 👨‍💻 Project Category

- Internet of Things (IoT)
- Embedded Systems
- Smart Healthcare
- Web Development

## ⚠️ Disclaimer

This project is an academic prototype and is not intended for clinical use. It must not be used to control or make patient infusion decisions.

---

**Smart Saline Monitoring System – Making Healthcare Monitoring Smarter Through IoT.**
