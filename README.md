# VitalKit – IoT-Based Health Monitoring System

An ESP32-based health-monitoring prototype that combines live sensor readings, an ECG waveform dashboard, patient sessions, and room-environment monitoring.

VitalKit displays physiological readings through a browser-based dashboard hosted by the ESP32 and supports cloud-connected patient accounts and historical session records.

> **Disclaimer:** VitalKit is an educational prototype, not a certified medical device. Do not use it for diagnosis, treatment decisions, or emergency monitoring.

---

## Features

- **Live vitals dashboard:** Displays heart rate, blood oxygen (SpO₂), body/probe temperature, and an ECG waveform.
- **Session-based monitoring:** Heart rate, SpO₂, body/probe temperature, and ECG are displayed after a monitoring session is started.
- **Room environment monitoring:** Room temperature and humidity are read at startup and remain available when the BME280 is detected and providing valid readings.
- **Patient accounts and records:** The dashboard includes account/profile functionality and historical session views.
- **Data logging:** Records readings at a selected interval in the browser and supports export.
- **Alerts and status information:** Presents sensor status, warnings, and informational suggestions.

## Hardware

| Component | Purpose |
|---|---|
| ESP32 | Microcontroller and dashboard host |
| MAX30102 | Heart-rate and SpO₂ sensing |
| AD8232 ECG module | ECG signal acquisition |
| ADS1115 | Analog-to-digital conversion for the ECG signal |
| DS18B20 | Body/probe temperature |
| BME280 | Room temperature and humidity |

Use compatible breakout boards and suitable power connections. Check each module's operating-voltage requirements before wiring.

## Software and Libraries

- Arduino IDE
- ESP32 board support package
- Adafruit ADS1X15
- Adafruit Unified Sensor
- Adafruit BME280
- SparkFun MAX3010x Sensor Library (`MAX30105.h`)
- OneWire
- DallasTemperature

Install the required libraries through the Arduino IDE Library Manager, or use the installation instructions provided by each library maintainer.

## Repository Files

| File | Description |
|---|---|
| `VitalKit_Dashboard_Fixed.ino` | Main ESP32 firmware |
| `VitalKit_Dashboard.h` | Embedded HTML, CSS, and JavaScript for the web dashboard |

Keep both files in the same Arduino sketch folder. Open `VitalKit_Dashboard_Fixed.ino` in Arduino IDE.

## Wiring Notes

### DS18B20 temperature sensor

| DS18B20 pin | Connection |
|---|---|
| Data | ESP32 GPIO 4 |
| GND | GND |
| VDD | 3.3 V |

Add a **4.7 kΩ pull-up resistor** between the Data line and 3.3 V.

### BME280 environment sensor

| BME280 pin/signal | ESP32 connection |
|---|---|
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| Power | As required by your breakout board |
| GND | GND |

The firmware checks I²C address `0x76` and then `0x77`. A BMP280-only module does not measure humidity.

> Confirm the pinout printed on your specific sensor breakout before connecting it. Refer to the module documentation for the remaining sensor connections.

## Setup and Run

1. Install Arduino IDE and the ESP32 board support package.
2. Install all libraries listed in **Software and Libraries**.
3. Place `VitalKit_Dashboard_Fixed.ino` and `VitalKit_Dashboard.h` in the same sketch folder.
4. Open `VitalKit_Dashboard_Fixed.ino` in Arduino IDE.
5. Configure your local Wi-Fi and Firebase project settings in the firmware/configuration used by your build.
6. Connect the sensors according to your circuit and the wiring notes above.
7. Select the correct ESP32 board and COM port, then compile and upload the firmware.
8. Open **Serial Monitor** at **115200 baud**.
9. Check for `BME280 OK` and the initial room-temperature/humidity reading.
10. Open the IP address reported by the ESP32 in a browser.
11. Start a monitoring session to display the session-gated readings.

## Firmware Behaviour and Implementation Notes

- Room temperature and humidity are read during startup, allowing them to appear before a monitoring session begins.
- If BME280 initialization fails at startup, the firmware retries sensor discovery at the slow-sensor interval and reports status through Serial Monitor.
- Heart rate, SpO₂, body/probe temperature, and ECG waveform are displayed after **Start Session**.
- ECG beat-detection threshold is moderately lowered to detect smaller peaks. This can also increase sensitivity to noise; ensure good electrode contact and verify the signal.
- DS18B20 conversion is asynchronous at 10-bit resolution. Disconnected and power-up-default readings are rejected.
- MAX30102 heart-rate processing uses a rolling 100-sample window, recalculated every 25 fresh samples, with a 10,000 IR finger threshold.

## Security

- Do not commit Wi-Fi passwords, Firebase credentials, private keys, access tokens, or other secrets.
- Keep real configuration values in a local, untracked configuration file or enter them locally as appropriate for your build.
- Review Firebase Authentication and database security rules before connecting real user data.
- If a credential has ever been committed to a repository, rotate or revoke it as appropriate. Deleting a file or making a repository private does not invalidate an exposed credential.

## Verification

Compile the firmware in Arduino IDE and test the complete sensor setup on the actual hardware. Confirm that:

- The ESP32 starts and hosts the dashboard.
- The BME280 is detected and reports valid room readings.
- The DS18B20 reports a valid temperature.
- The MAX30102 produces stable readings with correct finger placement.
- The ECG waveform is checked with suitable electrode contact and a known signal source.

Sensor readings depend on the exact board, module, wiring, power supply, and test conditions. Successful compilation alone does not verify hardware operation.

---

**VitalKit** — an educational IoT project for exploring connected health monitoring and real-time dashboards.
