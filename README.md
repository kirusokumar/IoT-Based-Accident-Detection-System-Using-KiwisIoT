# IoT-Based Accident Detection System Using KiwisIoT 🚗

## 🚀 About the Project

The **IoT-Based Accident Detection System** is an IoT-based vehicle safety monitoring prototype designed to detect vibration events and provide GPS location information using an ESP8266 NodeMCU, SW-420 vibration sensor, and NEO-6M GPS module.

The SW-420 vibration sensor detects physical vibrations or sudden disturbances in the vehicle. When a vibration event is detected, the ESP8266 processes the sensor output and activates a buzzer to provide a local alert.

The NEO-6M GPS module obtains the vehicle's geographical coordinates when a valid satellite fix is available.

The ESP8266 collects the sensor and GPS information and sends the possible impact event status and location details to the KiwisIoT cloud platform through Wi-Fi.

Users can remotely monitor vibration events, alert status, and GPS location through the KiwisIoT dashboard.

## ✨ Features

- Vehicle vibration detection.
- Possible impact event identification.
- GPS-based vehicle location tracking.
- Local buzzer alert.
- Real-time event status monitoring.
- GPS fix status monitoring.
- Wireless data transmission through Wi-Fi.
- Cloud-based monitoring using KiwisIoT.
- Remote access to vehicle event information.

## 🛠️ Hardware Components

- ESP8266 NodeMCU
- SW-420 Vibration Sensor
- NEO-6M GPS Module
- Active Buzzer
- Transistor Driver for Buzzer (if required)
- Connecting Wires
- USB Cable
- Wi-Fi Router or Mobile Hotspot

## 🔌 Circuit Connections

| Component | ESP8266 NodeMCU |
|---|---|
| SW-420 DO | D7 |
| SW-420 VCC | Supported Supply |
| SW-420 GND | GND |
| GPS TX | D5 |
| GPS RX | D6 |
| GPS GND | GND |
| Buzzer Control | D2 (through driver) |

**Important:** Ensure the GPS UART signals are compatible with the ESP8266's 3.3V GPIO. Check the GPS breakout board's supply requirements before connecting it. Use a suitable transistor driver for the buzzer if required, and maintain a common ground.

## ☁️ KiwisIoT Dashboard Configuration

The KiwisIoT platform is used to receive and monitor vehicle vibration events and GPS information remotely.

The project uses the following dashboard channels:

| Channel ID | Data | Type |
|---|---|---|
| 0 | Vibration Status | String |
| 1 | Possible Accident Alert Status | String |
| 2 | GPS Location | String |
| 3 | GPS Fix Status | String |

The ESP8266 connects to KiwisIoT using the configured Wi-Fi credentials and Topic ID.

The KiwisIoT library is included in the GitHub repository.

## ⚙️ How It Works

1. The ESP8266 NodeMCU initializes the SW-420 vibration sensor, NEO-6M GPS module, and buzzer.
2. The SW-420 sensor continuously monitors physical vibrations.
3. When vibration exceeds the configured sensitivity threshold, the sensor generates a digital output signal.
4. The ESP8266 detects the vibration event and updates the vibration status.
5. The buzzer activates to provide a local alert.
6. The NEO-6M GPS module receives satellite information and provides geographical coordinates when a valid GPS fix is available.
7. The ESP8266 processes the vibration status, possible impact alert, and GPS information.
8. The KiwisIoT library sends the collected information through Wi-Fi.
9. Users can remotely monitor the event status and available GPS location through the KiwisIoT dashboard.

## 💻 Software Requirements

- Arduino IDE
- ESP8266 Board Package
- TinyGPSPlus Library
- SoftwareSerial Library
- KiwisIoT Library

## 📊 Monitoring Information

The KiwisIoT dashboard provides the following information:

- Vibration detection status.
- Possible impact event status.
- Vehicle GPS latitude and longitude.
- GPS satellite fix status.

## 🚀 Applications

- Educational vehicle safety monitoring projects.
- Vehicle vibration monitoring.
- GPS-based vehicle tracking demonstrations.
- Two-wheeler safety research prototypes.
- IoT-based transportation monitoring.
- Vehicle event logging applications.

## 🔮 Future Improvements

- Three-axis accelerometer integration.
- Manual SOS emergency button.
- Accident confirmation and cancellation mechanism.
- Mobile application notifications.
- Emergency contact integration.
- Improved impact detection algorithms.
- Cloud-based event history.
- Additional vehicle monitoring sensors.

## ⚠️ Disclaimer

This project is an educational IoT monitoring prototype and is not a certified accident detection or emergency notification system.

The SW-420 vibration sensor detects physical vibration and cannot reliably distinguish an actual accident from potholes, rough roads, or other normal vehicle vibrations. Therefore, a detected event should be treated as a possible impact event rather than a confirmed accident.

GPS location availability depends on satellite reception, and cloud updates require an active Wi-Fi or mobile hotspot connection.

Do not rely on this prototype as a replacement for certified vehicle safety equipment or emergency response systems.

## 📖 Project Tutorial

For the complete project explanation, hardware connections, Arduino code, and implementation procedure, visit the Hackster tutorial:

[**IoT-Based Accident Detection System Using KiwisIoT**](https://www.hackster.io/kirusokumar/iot-based-accident-detection-system-using-kiwisiot-c908a8)

## 🔗 Useful KiwisIoT Links

- **KiwisIoT Website:** https://kiwisiot.in
- **KiwisIoT Projects:** https://github.com/Kiwistron/KiwisIoT-Projects

---

⭐ If you find this project useful, feel free to explore, learn, and build your own IoT-based vehicle safety applications!

**Developed using ESP8266 NodeMCU, SW-420 Vibration Sensor, NEO-6M GPS Module, Buzzer, and KiwisIoT.**