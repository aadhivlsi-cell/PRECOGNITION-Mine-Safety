/*
 * PRECOGNITION - AI-Based Mine Safety and Rescue System
 * MCU: ESP32 DevKit V1
 * Sensors: MQ-4 (CH4), MQ-7 (CO), DHT22 (Temp/Hum), MPU6050 (Seismic Vibration/Tilt), SOS Button
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include "config.h"

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_MPU6050 mpu;
WiFiClient espClient;
PubSubClient mqttClient(espClient);

unsigned long lastPublish = 0;

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 20) {
    delay(500);
    Serial.print(".");
    tries++;
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? "
WiFi Connected." : "
Offline edge mode.");
}

void reconnectMQTT() {
  if (WiFi.status() != WL_CONNECTED) return;
  if (!mqttClient.connected()) {
    String clientId = String(NODE_ID) + "-" + String(random(0xffff), HEX);
    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("MQTT connected.");
    }
  }
}

float computeRiskScore(int ch4Adc, int coAdc, float tempC, float vibG) {
  float nCh4  = ch4Adc / 4095.0f;
  float nCo   = coAdc / 4095.0f;
  float nTemp = tempC / 60.0f;
  float nVib  = vibG / 3.0f;
  float z = (W_CH4 * nCh4) + (W_CO * nCo) + (W_TEMP * nTemp) + (W_VIB * nVib) + BIAS;
  return 1.0f / (1.0f + exp(-z));
}

void updateIndicators(const char* status) {
  digitalWrite(LED_SAFE, strcmp(status, "SAFE") == 0);
  digitalWrite(LED_WARN, strcmp(status, "WARNING") == 0);
  digitalWrite(LED_CRIT, strcmp(status, "CRITICAL") == 0);
  digitalWrite(BUZZER_PIN, strcmp(status, "CRITICAL") == 0);
}

void setup() {
  Serial.begin(115200);
  pinMode(SOS_BTN_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_SAFE, OUTPUT);
  pinMode(LED_WARN, OUTPUT);
  pinMode(LED_CRIT, OUTPUT);

  Wire.begin(21, 22);
  dht.begin();
  if (!mpu.begin()) {
    Serial.println("MPU6050 not detected!");
  } else {
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);
  }

  connectWiFi();
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  if (!mqttClient.connected()) reconnectMQTT();
  mqttClient.loop();

  if (millis() - lastPublish >= 2000) {
    lastPublish = millis();

    int ch4Adc = analogRead(MQ4_CH4_PIN);
    int coAdc  = analogRead(MQ7_CO_PIN);
    float tempC = dht.readTemperature();
    float hum   = dht.readHumidity();
    if (isnan(tempC)) tempC = 0.0f;
    if (isnan(hum)) hum = 0.0f;

    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    float ax = a.acceleration.x / 9.80665f;
    float ay = a.acceleration.y / 9.80665f;
    float az = (a.acceleration.z / 9.80665f) - 1.0f;
    float vibG = sqrt(ax * ax + ay * ay + az * az);

    bool sos = (digitalRead(SOS_BTN_PIN) == LOW);
    float riskScore = computeRiskScore(ch4Adc, coAdc, tempC, vibG);

    const char* status = "SAFE";
    if (sos || ch4Adc >= CH4_CRIT_ADC || coAdc >= CO_CRIT_ADC || tempC >= TEMP_CRIT_C || vibG >= VIB_CRIT_G || riskScore >= 0.80f) {
      status = "CRITICAL";
    } else if (ch4Adc >= CH4_WARN_ADC || coAdc >= CO_WARN_ADC || tempC >= TEMP_WARN_C || vibG >= VIB_WARN_G || riskScore >= 0.45f) {
      status = "WARNING";
    }
    updateIndicators(status);

    StaticJsonDocument<320> doc;
    doc["node_id"] = NODE_ID;
    doc["zone"] = ZONE_NAME;
    doc["ch4_adc"] = ch4Adc;
    doc["co_adc"] = coAdc;
    doc["temp_c"] = serialized(String(tempC, 1));
    doc["humidity"] = serialized(String(hum, 1));
    doc["vib_g"] = serialized(String(vibG, 2));
    doc["sos"] = sos;
    doc["risk_score"] = serialized(String(riskScore, 3));
    doc["status"] = status;

    char payload[320];
    serializeJson(doc, payload);
    Serial.println(payload);

    if (mqttClient.connected()) {
      mqttClient.publish(MQTT_TOPIC, payload);
    }
  }
}
