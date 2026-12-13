#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <math.h>
#include <stdarg.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <MAX30105.h>
#include <spo2_algorithm.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "VitalKit_Dashboard.h"
// Firebase web configuration placeholders.
// Fill these locally with your Firebase project's Web App configuration.
// Do not commit real credentials or this configured file to a public repository.
#ifndef FIREBASE_CONFIG_H
#define FIREBASE_CONFIG_H
const char FIREBASE_CONFIG_JSON[] =
  "{"
  "\"apiKey\":\"YOUR_FIREBASE_API_KEY\","
  "\"authDomain\":\"YOUR_PROJECT_ID.firebaseapp.com\","
  "\"databaseURL\":\"https://YOUR_DATABASE_NAME.firebaseio.com\","
  "\"projectId\":\"YOUR_PROJECT_ID\","
  "\"storageBucket\":\"YOUR_PROJECT_ID.appspot.com\","
  "\"messagingSenderId\":\"YOUR_MESSAGING_SENDER_ID\","
  "\"appId\":\"YOUR_FIREBASE_APP_ID\","
  "\"measurementId\":\"YOUR_MEASUREMENT_ID\""
  "}";
#endif
#define SIMULATE_MODE 0
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* AP_SSID = "VitalKit";
const char* AP_PASSWORD = "CHANGE_ME_123";  // Change locally; at least 8 characters
static const int I2C_SDA_PIN = 21;
static const int I2C_SCL_PIN = 22;
static const int ECG_SDN_PIN = 5;
static const int LO_PLUS_PIN = 18;
static const int LO_MINUS_PIN = 19;
static const uint8_t BME280_ADDR_1 = 0x76;  // most modules
static const uint8_t BME280_ADDR_2 = 0x77;  // if the SDO pin is tied high
static const uint8_t ECG_CHANNEL = 0;
static const uint8_t BODY_TEMP_PIN = 4;  // DS18B20 data; fit a 4.7 kOhm pull-up to 3.3 V
static const uint8_t ADS1115_I2C_ADDR = 0x48;
static const uint16_t SAMPLE_INTERVAL_MS = 4;
static const uint16_t SLOW_SENSOR_MS = 2500;  // slow-sensor tick (2.5 s)
static const uint8_t ECG_QUEUE_SIZE = 28;
static const uint32_t BODY_TEMP_SAMPLE_MS = 1500;
static const uint32_t BODY_TEMP_CONVERSION_MS = 200;  // DS18B20 at 10-bit resolution
static const long FINGER_IR_THRESHOLD = 10000;  // match the working sensor-test sketch
static const int32_t SPO2_BUFFER_LENGTH = 100;
static const uint32_t WARMUP_MS = 10000;        // ignore the first seconds of a session
static const uint32_t CAL_MS = 120000;          // personal baseline window (2 min)
static const uint32_t TREND_MIN_MS = 120000;    // trend needs 2 min of data
static const uint32_t MIN_SESSION_SEC = 30;     // shorter sessions are not saved
static const uint32_t MIN_VALID_SAMPLES = 5;    // need this many valid readings
static const uint32_t MIN_CAL_SAMPLES = 10;     // valid readings needed for a baseline
WebServer server(80);
Adafruit_ADS1115 ads;
Adafruit_BME280 bme;
MAX30105 particleSensor;
OneWire oneWire(BODY_TEMP_PIN);
DallasTemperature bodyTemperatureSensor(&oneWire);
bool adsOk = false;
bool bmeFound = false;  // chip answered at startup
bool bmeOk = false;     // last reading was valid
bool maxOk = false;
bool bodyTempSensorFound = false;
bool bodyTempConversionPending = false;
unsigned long lastBodyTempRequestMs = 0;
unsigned long bodyTempRequestAtMs = 0;
bool apMode = false;
uint8_t bmeFail = 0;
unsigned long lastSampleMs = 0;
unsigned long lastSlowMs = 0;
unsigned long lastWifiTryMs = 0;
int lastEcgValue = 512;
int lastRawAdc = 0;
float lastVoltage = 0.0f;
bool lastLeadsOff = true;
int lastLoPlus = 0;
int lastLoMinus = 0;
int ecgQueue[ECG_QUEUE_SIZE];
volatile uint8_t ecgQWrite = 0;
volatile uint8_t ecgQRead = 0;
int ecgBpm = -1;       // heart rate from the ECG (needs electrodes)
int hrBpm = -1;        // heart rate used everywhere: ECG if available, else finger sensor
uint8_t hrSrc = 0;     // 0 none, 1 ECG, 2 finger (MAX30102)
int ppgSmooth = -1;
int32_t ecgBaseline = 512;
int ecgSignalLevel = 0;
bool ecgBeatArmed = true;
unsigned long lastRPeakMs = 0;
float roomTempC = 0.0f;
float roomHumidity = 0.0f;
float bodyTempC = -999.0f;
int spo2Pct = -1;
bool fingerDetected = false;
uint32_t irBuffer[100];
uint32_t redBuffer[100];
int32_t spo2 = 0;
int8_t validSPO2 = 0;
int32_t maximHeartRate = 0;
int8_t validMaximHeartRate = 0;
int pulseSampleCount = 0;
int pulseSamplesSinceCalc = 0;
char jsonBuffer[384];
char vitalsBuffer[760];
char summaryBuffer[900];
struct Stat {
  float mn;
  float mx;
  float sum;
  uint32_t n;
};
Stat sHr, sSp, sBody, sRoom, sHum;  // whole-session statistics
Stat cHr, cSp, cBody;               // baseline-calibration statistics
void statReset(Stat& s) {
  s.mn = 1e9f;
  s.mx = -1e9f;
  s.sum = 0.0f;
  s.n = 0;
}
void statAdd(Stat& s, float v) {
  if (v < s.mn) s.mn = v;
  if (v > s.mx) s.mx = v;
  s.sum += v;
  s.n++;
}
bool sessionActive = false;
unsigned long sessionStartMs = 0;
uint8_t sessionWorst = 0;
uint32_t tickCount = 0;
bool baseHrOk = false, baseSpOk = false, baseTOk = false;
bool presetHr = false, presetSp = false, presetT = false;
float baseHr = 0, baseSp = 0, baseT = 0;
bool calDone = false;
uint8_t calPct = 0;
static const int TR_N = 30;
float trT[TR_N], trHr[TR_N], trSp[TR_N], trTp[TR_N];
int trCount = 0;
uint8_t trendLevel = 0;
char trendBuf[56] = "Start a session for trend analysis";
uint8_t statusLevel = 3;  // 0 normal, 1 monitor, 2 alert, 3 idle
const char* statusReason = "Attach sensors to start analysis";
const char* ctxText = "Waiting for body temperature";
#if SIMULATE_MODE
float simPhase = 0.0f;
int simScenario = 0;
unsigned long simScenarioMs = 0;
float simBpm() {
  return simScenario == 4 ? 130.0f : 72.0f;
}
float simEcgShape(float p) {
  float d;
  float v = 0.0f;
  d = (p - 0.18f) / 0.04f;  v += 0.12f * expf(-d * d);   // P
  d = (p - 0.30f) / 0.012f; v += -0.10f * expf(-d * d);  // Q
  d = (p - 0.32f) / 0.012f; v += 1.00f * expf(-d * d);   // R
  d = (p - 0.34f) / 0.012f; v += -0.20f * expf(-d * d);  // S
  d = (p - 0.55f) / 0.06f;  v += 0.25f * expf(-d * d);   // T
  return v;
}
void simulateSlow() {
  const float tmin = (millis() - simScenarioMs) / 60000.0f;
  roomTempC = 27.0f + 0.3f * sinf(millis() / 20000.0f);
  roomHumidity = 55.0f;
  bodyTempC = 36.7f + 0.1f * sinf(millis() / 15000.0f);
  int sp = 98;
  switch (simScenario) {
    case 1: bodyTempC = 38.0f; break;
    case 2: bodyTempC = 37.9f; roomTempC = 33.0f; roomHumidity = 75.0f; break;
    case 3: sp = 98 - (int)(tmin * 0.8f); if (sp < 88) sp = 88; break;
    default: break;
  }
  bmeOk = true;
  fingerDetected = true;
  validSPO2 = 1;
  spo2Pct = sp;
}
void handleSimApi() {
  simScenario = server.arg("s").toInt();
  simScenarioMs = millis();
  server.send(200, "text/plain", "scenario set");
}
#endif
static int jprintf(char* buf, int cap, int pos, const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  const int n = vsnprintf(buf + pos, cap - pos, fmt, ap);
  va_end(ap);
  if (n < 0) return pos;
  pos += n;
  if (pos >= cap) pos = cap - 1;
  return pos;
}
bool leadsOff() {
  lastLoPlus = digitalRead(LO_PLUS_PIN);
  lastLoMinus = digitalRead(LO_MINUS_PIN);
  return (lastLoPlus == HIGH) || (lastLoMinus == HIGH);
}
int readEcgValue() {
  lastRawAdc = ads.readADC_SingleEnded(ECG_CHANNEL);
  lastVoltage = ads.computeVolts(lastRawAdc);
  return map(lastRawAdc, 0, 32767, 0, 1023);
}
void ecgQueueClear() {
  ecgQRead = 0;
  ecgQWrite = 0;
}
void ecgQueuePush(int value) {
  const uint8_t next = (uint8_t)((ecgQWrite + 1) % ECG_QUEUE_SIZE);
  if (next == ecgQRead) {
    ecgQRead = (uint8_t)((ecgQRead + 1) % ECG_QUEUE_SIZE);
  }
  ecgQueue[ecgQWrite] = value;
  ecgQWrite = next;
}
uint8_t ecgQueueDrain(int* out, uint8_t maxOut) {
  uint8_t count = 0;
  while (ecgQRead != ecgQWrite && count < maxOut) {
    out[count++] = ecgQueue[ecgQRead];
    ecgQRead = (uint8_t)((ecgQRead + 1) % ECG_QUEUE_SIZE);
  }
  return count;
}
void resetEcgBpm() {
  ecgBpm = -1;
  ecgBaseline = 512;
  ecgSignalLevel = 0;
  ecgBeatArmed = true;
  lastRPeakMs = 0;
  ecgQueueClear();
}
void updateEcgBpm(int sample) {
  static unsigned long lastAcceptedBeatMs = 0;

  // Track the slowly changing baseline.
  ecgBaseline = (ecgBaseline * 995L + sample * 5L) / 1000L;

  // Remove the baseline to emphasize rapid ECG changes.
  int hp = abs(sample - (int)ecgBaseline);

  // Smooth the signal-level estimate.
  ecgSignalLevel = (ecgSignalLevel * 7 + hp) / 8;

  // Adaptive threshold with a minimum noise floor.
  int threshold = max(12, (ecgSignalLevel * 3) / 2);

  unsigned long now = millis();

  // Require a minimum interval to avoid counting multiple
  // noise spikes as separate heartbeats.
  if (hp > threshold && ecgBeatArmed) {
    if (lastAcceptedBeatMs == 0 ||
        now - lastAcceptedBeatMs >= 300) {

      if (lastAcceptedBeatMs != 0) {
        unsigned long interval = now - lastAcceptedBeatMs;

        if (interval >= 300 && interval <= 2000) {
          int bpm = 60000UL / interval;

          if (bpm >= 30 && bpm <= 200) {
            ecgBpm = (ecgBpm < 0)
              ? bpm
              : (ecgBpm * 3 + bpm) / 4;
          }
        }
      }

      lastAcceptedBeatMs = now;
      ecgBeatArmed = false;
    }
  }

  if (hp < threshold / 3) {
    ecgBeatArmed = true;
  }
}
void updateEcgSample() {
  const unsigned long now = millis();
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) {
    return;
  }

  const unsigned long dtMs = now - lastSampleMs;
  lastSampleMs = now;

#if SIMULATE_MODE
  lastLeadsOff = false;
  simPhase += (dtMs / 1000.0f) * (simBpm() / 60.0f);
  while (simPhase >= 1.0f) simPhase -= 1.0f;

  int v = 512 + (int)(simEcgShape(simPhase) * 330.0f)
          + (int)random(-6, 7);
  v = constrain(v, 0, 1023);

  lastEcgValue = v;
  lastRawAdc = v * 32;
  lastVoltage = v * 0.0032f;
  ecgQueuePush(v);
  updateEcgBpm(v);

#else
  (void)dtMs;

  lastLeadsOff = leadsOff() || !adsOk;

  if (lastLeadsOff) {
    resetEcgBpm();
    lastEcgValue = 512;
    ecgQueuePush(512);
  } else {
    // Read the actual ADS1115 ECG signal.
    int raw1 = readEcgValue();
    int raw2 = readEcgValue();
    int raw3 = readEcgValue();

    // Median of three samples rejects isolated spikes.
    int filtered = raw1;
    if ((raw1 <= raw2 && raw2 <= raw3) ||
        (raw3 <= raw2 && raw2 <= raw1)) {
      filtered = raw2;
    } else if ((raw2 <= raw1 && raw1 <= raw3) ||
               (raw3 <= raw1 && raw1 <= raw2)) {
      filtered = raw1;
    } else {
      filtered = raw3;
    }

    lastEcgValue = filtered;
    ecgQueuePush(filtered);
    updateEcgBpm(filtered);
  }
#endif
}
void calculateSpO2() {
  maxim_heart_rate_and_oxygen_saturation(
    irBuffer, SPO2_BUFFER_LENGTH, redBuffer,
    &spo2, &validSPO2, &maximHeartRate, &validMaximHeartRate
  );
}
void updateSpO2Reading() {
  if (fingerDetected && validSPO2 && spo2 > 0 && spo2 <= 100) {
    spo2Pct = (int)spo2;
  } else {
    spo2Pct = -1;
  }
}
void resetPulseSamples() {
  pulseSampleCount = 0;
  pulseSamplesSinceCalc = 0;
  validSPO2 = 0;
  validMaximHeartRate = 0;
  spo2 = 0;
  maximHeartRate = 0;
  spo2Pct = -1;
}
void updateMax30102() {
  if (!maxOk) return;
  particleSensor.check();
  uint8_t processed = 0;
  while (particleSensor.available() && processed < 12) {
    const uint32_t irValue = particleSensor.getIR();
    const uint32_t redValue = particleSensor.getRed();
    particleSensor.nextSample();
    processed++;
    fingerDetected = (irValue >= FINGER_IR_THRESHOLD);
    if (!fingerDetected) {
      // Clear the rolling window so removed-finger samples cannot persist in the result.
      resetPulseSamples();
      yield();
      server.handleClient();
      continue;
    }
    if (pulseSampleCount < SPO2_BUFFER_LENGTH) {
      redBuffer[pulseSampleCount] = redValue;
      irBuffer[pulseSampleCount] = irValue;
      pulseSampleCount++;
    } else {
      // Keep the newest 100 samples, matching the working sensor-test implementation.
      memmove(redBuffer, redBuffer + 1, (SPO2_BUFFER_LENGTH - 1) * sizeof(uint32_t));
      memmove(irBuffer, irBuffer + 1, (SPO2_BUFFER_LENGTH - 1) * sizeof(uint32_t));
      redBuffer[SPO2_BUFFER_LENGTH - 1] = redValue;
      irBuffer[SPO2_BUFFER_LENGTH - 1] = irValue;
    }
    pulseSamplesSinceCalc++;
    if (pulseSampleCount == SPO2_BUFFER_LENGTH && pulseSamplesSinceCalc >= 25) {
      pulseSamplesSinceCalc = 0;
      calculateSpO2();
      updateSpO2Reading();
    }
    yield();
    server.handleClient();
  }
}
void refreshHeartRate() {
  if (!lastLeadsOff && ecgBpm >= 30 && ecgBpm <= 220) {
    hrBpm = ecgBpm;
    hrSrc = 1;
    ppgSmooth = -1;
  } else if (fingerDetected && validMaximHeartRate && maximHeartRate >= 30 && maximHeartRate <= 220) {
    ppgSmooth = (ppgSmooth < 0) ? (int)maximHeartRate : ((ppgSmooth * 3) + (int)maximHeartRate) / 4;
    hrBpm = ppgSmooth;
    hrSrc = 2;
  } else {
    hrBpm = -1;
    hrSrc = 0;
    ppgSmooth = -1;
  }
}
bool slopeOf(const float* y, float& slope) {
  int n = 0;
  float sx = 0, sy = 0, sxy = 0, sxx = 0;
  float tmin = 1e9f, tmax = -1e9f;
  for (int i = 0; i < trCount; i++) {
    if (isnan(y[i])) continue;
    const float x = trT[i];
    n++;
    sx += x;
    sy += y[i];
    sxy += x * y[i];
    sxx += x * x;
    if (x < tmin) tmin = x;
    if (x > tmax) tmax = x;
  }
  if (n < 12 || (tmax - tmin) < 2.0f) return false;  // need >= 12 points over >= 2 min
  const float den = n * sxx - sx * sx;
  if (fabsf(den) < 1e-6f) return false;
  slope = (n * sxy - sx * sy) / den;  // units per minute
  return true;
}
void trendPush(float tMin, float hr, float sp, float tp) {
  if (trCount == TR_N) {
    for (int i = 1; i < TR_N; i++) {
      trT[i - 1] = trT[i];
      trHr[i - 1] = trHr[i];
      trSp[i - 1] = trSp[i];
      trTp[i - 1] = trTp[i];
    }
    trCount = TR_N - 1;
  }
  trT[trCount] = tMin;
  trHr[trCount] = hr;
  trSp[trCount] = sp;
  trTp[trCount] = tp;
  trCount++;
}
void evaluateTrend() {
  float s = 0;
  trendLevel = 0;
  snprintf(trendBuf, sizeof(trendBuf), "%s", "Stable");
  if (slopeOf(trSp, s) && s <= -0.4f) {
    trendLevel = 1;
    snprintf(trendBuf, sizeof(trendBuf), "SpO2 falling %.1f %%/min", -s);
  } else if (slopeOf(trTp, s) && s >= 0.12f) {
    trendLevel = 1;
    snprintf(trendBuf, sizeof(trendBuf), "Body temp rising %.2f C/min", s);
  } else if (slopeOf(trHr, s) && fabsf(s) >= 5.0f) {
    trendLevel = 1;
    snprintf(trendBuf, sizeof(trendBuf), "Heart rate %s %.0f bpm/min", s > 0 ? "rising" : "falling", fabsf(s));
  }
}
void analyseTick(bool hrV, bool spV, bool tV, bool eV) {
  int st = 0;
  const char* why = "All readings in range";
  if (!hrV && !spV && !tV) {
    statusLevel = 3;
    statusReason = "Attach sensors to start analysis";
  } else {
    if (hrV) {
      if (hrBpm < 50 || hrBpm > 120) { if (2 > st) { st = 2; why = "Heart rate critical"; } }
      else if (hrBpm < 60 || hrBpm > 100) { if (1 > st) { st = 1; why = "Heart rate outside 60-100"; } }
    }
    if (spV) {
      if (spo2Pct < 90) { if (2 > st) { st = 2; why = "SpO2 critically low"; } }
      else if (spo2Pct < 95) { if (1 > st) { st = 1; why = "SpO2 below 95%"; } }
    }
    if (tV) {
      if (bodyTempC >= 38.5f || bodyTempC < 35.0f) { if (2 > st) { st = 2; why = "Body temperature critical"; } }
      else if (bodyTempC > 37.5f || bodyTempC < 35.5f) { if (1 > st) { st = 1; why = "Body temperature abnormal"; } }
    } else if (st == 0 && (hrV || spV)) {
      // A low DS18B20 reading often means the probe is not in contact with skin.
      if (1 > st) { st = 1; why = "Body temperature unavailable - check probe contact"; }
    }
    if (sessionActive) {
      if (hrV && baseHrOk && fabsf((float)hrBpm - baseHr) >= 20.0f) { if (1 > st) { st = 1; why = "Heart rate far from your baseline"; } }
      if (spV && baseSpOk && (baseSp - (float)spo2Pct) >= 3.0f) { if (1 > st) { st = 1; why = "SpO2 dropped below your baseline"; } }
      if (tV && baseTOk && (bodyTempC - baseT) >= 0.8f) { if (1 > st) { st = 1; why = "Temperature above your baseline"; } }
    }
    if (trendLevel > 0 && sessionActive) { if (1 > st) { st = 1; why = trendBuf; } }
    statusLevel = (uint8_t)st;
    statusReason = why;
  }
  if (!tV) {
    ctxText = "Waiting for body temperature";
  } else if (bodyTempC > 37.5f) {
    if (eV && (roomTempC >= 32.0f || (roomTempC >= 30.0f && roomHumidity >= 70.0f))) {
      ctxText = "Hot, humid room - possible heat stress";
    } else if (eV) {
      ctxText = "Room is comfortable - possible fever";
    } else {
      ctxText = "Elevated temperature (room sensor missing)";
    }
  } else if (bodyTempC < 35.5f && eV && roomTempC <= 18.0f) {
    ctxText = "Cold room - possible cold exposure";
  } else {
    ctxText = "No room-related concern";
  }
}
void finishCalibration() {
  if (!presetHr && cHr.n >= MIN_CAL_SAMPLES) { baseHr = cHr.sum / cHr.n; baseHrOk = true; }
  if (!presetSp && cSp.n >= MIN_CAL_SAMPLES) { baseSp = cSp.sum / cSp.n; baseSpOk = true; }
  if (!presetT && cBody.n >= MIN_CAL_SAMPLES) { baseT = cBody.sum / cBody.n; baseTOk = true; }
  calDone = true;
  calPct = 100;
}
void startSession(float bhr, float bsp, float bt) {
  statReset(sHr); statReset(sSp); statReset(sBody); statReset(sRoom); statReset(sHum);
  statReset(cHr); statReset(cSp); statReset(cBody);
  sessionActive = true;
  sessionStartMs = millis();
  sessionWorst = 0;
  tickCount = 0;
  trCount = 0;
  trendLevel = 0;
  snprintf(trendBuf, sizeof(trendBuf), "%s", "Collecting data (needs 2 min)");
  baseHrOk = presetHr = (bhr >= 30.0f && bhr <= 220.0f);
  baseSpOk = presetSp = (bsp >= 70.0f && bsp <= 100.0f);
  baseTOk = presetT = (bt >= 32.0f && bt <= 43.0f);
  baseHr = baseHrOk ? bhr : 0;
  baseSp = baseSpOk ? bsp : 0;
  baseT = baseTOk ? bt : 0;
  calDone = baseHrOk && baseSpOk && baseTOk;
  calPct = calDone ? 100 : 0;
}
float readDs18b20TemperatureC() {
  const float t = bodyTemperatureSensor.getTempCByIndex(0);
  // Reject disconnected sensors, the DS18B20 power-up default, and non-finite values.
  if (!isfinite(t) || t == DEVICE_DISCONNECTED_C || fabsf(t - 85.0f) < 0.01f || t < -55.0f || t > 125.0f) {
    return NAN;
  }
  return t;
}
void updateBodyTemperatureSensor() {
#if SIMULATE_MODE
  return;  // keep the simulation's generated temperature intact
#else
  const unsigned long now = millis();
  if (!bodyTempSensorFound) {
    bodyTempC = -999.0f;
    bodyTempConversionPending = false;
    return;
  }
  if (!bodyTempConversionPending && (lastBodyTempRequestMs == 0 || now - lastBodyTempRequestMs >= BODY_TEMP_SAMPLE_MS)) {
    bodyTemperatureSensor.requestTemperatures();
    bodyTempRequestAtMs = now;
    lastBodyTempRequestMs = now;
    bodyTempConversionPending = true;
  }
  if (bodyTempConversionPending && now - bodyTempRequestAtMs >= BODY_TEMP_CONVERSION_MS) {
    const float t = readDs18b20TemperatureC();
    bodyTempC = isfinite(t) ? t : -999.0f;
    bodyTempConversionPending = false;
  }
#endif
}

void updateSlowSensors() {
  const unsigned long now = millis();
  if (now - lastSlowMs < SLOW_SENSOR_MS) {
    return;
  }
  lastSlowMs = now;
  tickCount++;
#if SIMULATE_MODE
  simulateSlow();
#else
  // Retry sensor discovery in case the BME280 was not ready during startup.
  if (!bmeFound) {
    bmeFound = bme.begin(BME280_ADDR_1);
    if (!bmeFound) bmeFound = bme.begin(BME280_ADDR_2);
  }
  if (bmeFound) {
    const float t = bme.readTemperature();
    const float h = bme.readHumidity();
    if (isfinite(t) && isfinite(h) && t >= -40.0f && t <= 85.0f && h >= 0.0f && h <= 100.0f) {
      roomTempC = t;
      roomHumidity = h;
      bmeOk = true;
      bmeFail = 0;
    } else if (bmeFail < 250 && ++bmeFail >= 3) {
      bmeOk = false;
    }
  } else {
    bmeOk = false;
  }
  // bodyTempC is refreshed by updateBodyTemperatureSensor() using the DS18B20.
#endif
  refreshHeartRate();
  const bool hrV = hrBpm >= 30 && hrBpm <= 220;
  const bool spV = fingerDetected && spo2Pct >= 70 && spo2Pct <= 100;
  // Treat readings below 32 C as invalid/probe-not-on-skin, not as a body-temperature diagnosis.
  const bool tV = bodyTempC >= 32.0f && bodyTempC <= 43.0f;
  const bool eV = bmeOk;
  const uint32_t el = sessionActive ? (uint32_t)(now - sessionStartMs) : 0;
  if (sessionActive && el >= WARMUP_MS) {
    if (hrV) statAdd(sHr, (float)hrBpm);
    if (spV) statAdd(sSp, (float)spo2Pct);
    if (tV) statAdd(sBody, bodyTempC);
    if (eV) { statAdd(sRoom, roomTempC); statAdd(sHum, roomHumidity); }
    if (!calDone) {
      if (el < WARMUP_MS + CAL_MS) {
        if (hrV) statAdd(cHr, (float)hrBpm);
        if (spV) statAdd(cSp, (float)spo2Pct);
        if (tV) statAdd(cBody, bodyTempC);
        calPct = (uint8_t)(((el - WARMUP_MS) * 100UL) / CAL_MS);
      } else {
        finishCalibration();
      }
    }
    if ((tickCount % 4) == 0) {  // one trend point every 10 s
      trendPush((el - WARMUP_MS) / 60000.0f,
                hrV ? (float)hrBpm : NAN,
                spV ? (float)spo2Pct : NAN,
                tV ? bodyTempC : NAN);
      if (el >= TREND_MIN_MS) evaluateTrend();
    }
  }
  analyseTick(hrV, spV, tV, eV);
  if (sessionActive && el >= WARMUP_MS && statusLevel < 3 && statusLevel > sessionWorst) {
    sessionWorst = statusLevel;
  }
  Serial.printf("Room %.1fC %.0f%%  Body %.1fC  SpO2 %d  BPM %d (src %d)  leads %s  status %d (%s)%s\n",
                roomTempC, roomHumidity, bodyTempC, spo2Pct, hrBpm, (int)hrSrc,
                lastLeadsOff ? "OFF" : "ON", statusLevel, statusReason,
                sessionActive ? "  [session]" : "");
}
void handleRoot() {
  server.send_P(200, "text/html", DASHBOARD_PAGE);
}
void handleFbConfig() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", FIREBASE_CONFIG_JSON);
}
void handleEcgApi() {
  refreshHeartRate();
  int samples[ECG_QUEUE_SIZE];
  uint8_t count = ecgQueueDrain(samples, ECG_QUEUE_SIZE);
  if (count == 0) {
    samples[0] = lastEcgValue;
    count = 1;
  }
  char* p = jsonBuffer;
  int rem = (int)sizeof(jsonBuffer);
  int n = snprintf(p, rem, "{\"v\":[");
  p += n;
  rem -= n;
  for (uint8_t i = 0; i < count && rem > 12; i++) {
    if (i > 0) {
      *p++ = ',';
      rem--;
    }
    n = snprintf(p, rem, "%d", samples[i]);
    p += n;
    rem -= n;
  }
  snprintf(
    p, rem,
    "],\"lo\":%d,\"raw\":%d,\"mv\":%d,\"lp\":%d,\"lm\":%d,\"bpm\":%d,\"src\":%d}",
    lastLeadsOff ? 1 : 0,
    lastRawAdc,
    (int)(lastVoltage * 1000.0f),
    lastLoPlus,
    lastLoMinus,
    hrBpm,
    (int)hrSrc
  );
  server.sendHeader("Cache-Control", "no-cache");
  server.send(200, "application/json", jsonBuffer);
}
void handleVitalsApi() {
  const uint32_t el = sessionActive ? (uint32_t)(millis() - sessionStartMs) : 0;
  int phase = 0;
  if (sessionActive) phase = (el < WARMUP_MS) ? 1 : (!calDone ? 2 : 3);
  int simFlag = 0;
#if SIMULATE_MODE
  simFlag = 1;
#endif
  snprintf(
    vitalsBuffer, sizeof(vitalsBuffer),
    "{\"roomT\":%.1f,\"hum\":%.1f,\"bodyT\":%.1f,\"spo2\":%d,\"spo2Valid\":%d,\"finger\":%d,\"bme\":%d,"
    "\"st\":%d,\"why\":\"%s\",\"trend\":\"%s\",\"ctx\":\"%s\","
    "\"sess\":%d,\"sec\":%lu,\"phase\":%d,\"cal\":%d,\"bHr\":%.0f,\"bSp\":%.0f,\"bT\":%.1f,\"sim\":%d}",
    roomTempC, roomHumidity, bodyTempC, spo2Pct,
    (validSPO2 && fingerDetected) ? 1 : 0,
    fingerDetected ? 1 : 0,
    bmeOk ? 1 : 0,
    (int)statusLevel, statusReason, trendBuf, ctxText,
    sessionActive ? 1 : 0, (unsigned long)(el / 1000UL), phase, (int)calPct,
    baseHrOk ? baseHr : 0.0f, baseSpOk ? baseSp : 0.0f, baseTOk ? baseT : 0.0f,
    simFlag
  );
  server.sendHeader("Cache-Control", "no-cache");
  server.send(200, "application/json", vitalsBuffer);
}
void handleSessionStart() {
  const float bhr = server.hasArg("bhr") ? server.arg("bhr").toFloat() : 0.0f;
  const float bsp = server.hasArg("bsp") ? server.arg("bsp").toFloat() : 0.0f;
  const float bt = server.hasArg("bt") ? server.arg("bt").toFloat() : 0.0f;
  startSession(bhr, bsp, bt);
  server.sendHeader("Cache-Control", "no-cache");
  server.send(200, "application/json", "{\"ok\":1}");
}
static int jstat(char* buf, int cap, int pos, const char* name, const Stat& s) {
  if (s.n == 0) return jprintf(buf, cap, pos, "\"%s\":{\"n\":0}", name);
  return jprintf(buf, cap, pos, "\"%s\":{\"min\":%.1f,\"max\":%.1f,\"avg\":%.1f,\"n\":%lu}",
                 name, s.mn, s.mx, s.sum / s.n, (unsigned long)s.n);
}
void handleSessionEnd() {
  server.sendHeader("Cache-Control", "no-cache");
  if (!sessionActive) {
    server.send(200, "application/json", "{\"ok\":0,\"err\":\"No session is running.\"}");
    return;
  }
  const uint32_t dur = (uint32_t)((millis() - sessionStartMs) / 1000UL);
  sessionActive = false;
  snprintf(trendBuf, sizeof(trendBuf), "%s", "Start a session for trend analysis");
  trendLevel = 0;
  const bool ok = (dur >= MIN_SESSION_SEC) &&
                  (sHr.n >= MIN_VALID_SAMPLES || sSp.n >= MIN_VALID_SAMPLES || sBody.n >= MIN_VALID_SAMPLES);
  if (!ok) {
    snprintf(summaryBuffer, sizeof(summaryBuffer),
             "{\"ok\":0,\"dur\":%lu,\"err\":\"Session too short or not enough valid readings (keep leads, finger and temperature probe on for at least 30 s).\"}",
             (unsigned long)dur);
    server.send(200, "application/json", summaryBuffer);
    return;
  }
  int pos = 0;
  const int cap = (int)sizeof(summaryBuffer);
  pos = jprintf(summaryBuffer, cap, pos, "{\"ok\":1,\"dur\":%lu,\"worst\":%d,", (unsigned long)dur, (int)sessionWorst);
  pos = jstat(summaryBuffer, cap, pos, "hr", sHr);       pos = jprintf(summaryBuffer, cap, pos, ",");
  pos = jstat(summaryBuffer, cap, pos, "spo2", sSp);     pos = jprintf(summaryBuffer, cap, pos, ",");
  pos = jstat(summaryBuffer, cap, pos, "bodyTemp", sBody); pos = jprintf(summaryBuffer, cap, pos, ",");
  pos = jstat(summaryBuffer, cap, pos, "roomTemp", sRoom); pos = jprintf(summaryBuffer, cap, pos, ",");
  pos = jstat(summaryBuffer, cap, pos, "humidity", sHum);
  pos = jprintf(summaryBuffer, cap, pos, "}");
  server.send(200, "application/json", summaryBuffer);
}
void setupWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print(F("Connecting to WiFi"));
  uint8_t attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print('.');
    attempts++;
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    apMode = false;
    Serial.print(F("Open: http://"));
    Serial.println(WiFi.localIP());
    return;
  }
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  apMode = true;
  Serial.println(F("WiFi failed - started hotspot VitalKit."));
  Serial.print(F("Join it, then open: http://"));
  Serial.println(WiFi.softAPIP());
}
void maintainWiFi() {
  if (apMode || WiFi.status() == WL_CONNECTED) return;
  const unsigned long now = millis();
  if (now - lastWifiTryMs < 15000) return;
  lastWifiTryMs = now;
  Serial.println(F("WiFi lost - reconnecting..."));
  WiFi.reconnect();
}
void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(ECG_SDN_PIN, OUTPUT);
  digitalWrite(ECG_SDN_PIN, HIGH);
  pinMode(LO_PLUS_PIN, INPUT);
  pinMode(LO_MINUS_PIN, INPUT);
  statReset(sHr); statReset(sSp); statReset(sBody); statReset(sRoom); statReset(sHum);
  statReset(cHr); statReset(cSp); statReset(cBody);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
#if SIMULATE_MODE
  Serial.println(F("*** SIMULATE_MODE: fake sensor data, no hardware needed ***"));
  bmeOk = true;
#else
  adsOk = ads.begin(ADS1115_I2C_ADDR);
  if (adsOk) {
    ads.setGain(GAIN_ONE);
    ads.setDataRate(RATE_ADS1115_250SPS);
    Serial.println(F("ADS1115 OK (ECG AIN0)"));
  } else {
    Serial.println(F("ADS1115 not found - ECG unavailable"));
  }
  bmeFound = bme.begin(BME280_ADDR_1);
  if (!bmeFound) bmeFound = bme.begin(BME280_ADDR_2);
  if (bmeFound) {
    // Take the first room reading during startup so it is ready as soon as the dashboard opens.
    const float initialRoomT = bme.readTemperature();
    const float initialHum = bme.readHumidity();
    if (isfinite(initialRoomT) && isfinite(initialHum) && initialRoomT >= -40.0f && initialRoomT <= 85.0f && initialHum >= 0.0f && initialHum <= 100.0f) {
      roomTempC = initialRoomT;
      roomHumidity = initialHum;
      bmeOk = true;
      Serial.printf("BME280 initial reading: %.1f C, %.1f %%RH\n", roomTempC, roomHumidity);
    } else {
      bmeOk = false;
      Serial.println(F("BME280 detected but initial reading invalid; retrying."));
    }
  }
  Serial.println(bmeFound ? F("BME280 OK") : F("BME280 not found - check wiring (SDA 21, SCL 22). A BMP280 has no humidity and will not work."));
  maxOk = particleSensor.begin(Wire, I2C_SPEED_STANDARD);
  if (maxOk) {
    particleSensor.setup(60, 4, 2, 100, 411, 4096);
    particleSensor.setPulseAmplitudeGreen(0);
    particleSensor.clearFIFO();
    Serial.println(F("MAX30102 OK (SparkFun SpO2 algorithm; IR threshold 10000)"));
  } else {
    Serial.println(F("MAX30102 not found"));
  }
  bodyTemperatureSensor.begin();
  bodyTempSensorFound = (bodyTemperatureSensor.getDeviceCount() > 0);
  bodyTemperatureSensor.setWaitForConversion(false);
  bodyTemperatureSensor.setResolution(10);
  Serial.println(bodyTempSensorFound ? F("DS18B20 OK on GPIO 4") : F("DS18B20 not found on GPIO 4 - check data wiring and 4.7k pull-up"));
#endif
  setupWiFi();
  server.on("/", handleRoot);
  server.on("/api/ecg", handleEcgApi);
  server.on("/api/vitals", handleVitalsApi);
  server.on("/api/session/start", handleSessionStart);
  server.on("/api/session/end", handleSessionEnd);
  server.on("/api/fbconfig", handleFbConfig);
#if SIMULATE_MODE
  server.on("/api/sim", handleSimApi);
#endif
  server.begin();
  Serial.println(F("VitalKit ready"));
}
void loop() {
  server.handleClient();
  updateEcgSample();
  updateMax30102();
  updateBodyTemperatureSensor();
  updateSlowSensors();
  maintainWiFi();
  server.handleClient();
  yield();
}
