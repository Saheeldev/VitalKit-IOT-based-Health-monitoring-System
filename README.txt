VitalKit final firmware package — session-gated patient vitals + room environment fix

Files:
- VitalKit_Dashboard_Fixed.ino
- VitalKit_Dashboard.h

Open VitalKit_Dashboard_Fixed.ino in Arduino IDE. Keep VitalKit_Dashboard.h in the same sketch folder.

Required libraries:
- Adafruit ADS1X15
- Adafruit Unified Sensor
- Adafruit BME280
- SparkFun MAX3010x Sensor Library (MAX30105.h)
- OneWire
- DallasTemperature

Changes in this version:
- Room temperature and humidity are read during startup, so the dashboard can display them before a monitoring session begins.
- If BME280 initialization fails at startup, firmware retries discovery at the slow-sensor interval. Serial Monitor reports the initial room reading or a sensor/wiring warning.
- Heart rate, SpO2, body/probe temperature and ECG waveform are displayed only after Start Session. Room temperature and humidity remain visible whenever the BME280 is detected and returning valid readings.
- ECG beat-detection threshold is moderately lowered to detect smaller peaks. This may also increase noise sensitivity; verify with good electrode contact and a known ECG signal.
- Uses asynchronous DS18B20 conversion at 10-bit resolution and rejects disconnected/power-up-default values.
- Uses the MAX30102 rolling 100-sample window, recalculated every 25 fresh samples, and a 10,000 IR finger threshold.

DS18B20 wiring required by this code: data to GPIO 4, GND to GND, VDD to 3.3 V, and a 4.7 kOhm pull-up from data to 3.3 V.

BME280 wiring: SDA GPIO 21, SCL GPIO 22, power and GND as required by the breakout. It tries I2C address 0x76 and then 0x77. A BMP280-only module cannot provide humidity.

After upload:
1. Open Serial Monitor at 115200 baud.
2. Look for “BME280 OK” and “BME280 initial reading: ... C, ... %RH”.
3. Open the IP shown by the ESP32. Room temperature/humidity should appear without starting a session.
4. Click Start Session to show ECG, heart rate, SpO2 and body/probe temperature.

Important: source edits cannot guarantee sensor readings without testing the exact board, wiring and sensors. Verify/compile in Arduino IDE and confirm readings on hardware before relying on them. VitalKit is an educational prototype, not a medical device.
