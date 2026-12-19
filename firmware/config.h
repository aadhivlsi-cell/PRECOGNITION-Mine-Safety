#ifndef CONFIG_H
#define CONFIG_H

// Network & MQTT
#define WIFI_SSID       "YOUR_WIFI_SSID"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"
#define MQTT_BROKER     "broker.hivemq.com"
#define MQTT_PORT       1883
#define MQTT_TOPIC      "precognition/mine/telemetry"

// Node Identity
#define NODE_ID         "MINE-NODE-01"
#define ZONE_NAME       "Tunnel-Sector-A"

// Pin Definitions
#define DHT_PIN         4
#define DHT_TYPE        DHT22
#define MQ4_CH4_PIN     34   // Methane (CH4) analog output
#define MQ7_CO_PIN      35   // Carbon Monoxide (CO) analog output
#define SOS_BTN_PIN     15   // Emergency Rescue SOS button
#define BUZZER_PIN      14   // Local siren / piezo buzzer
#define LED_SAFE        25
#define LED_WARN        26
#define LED_CRIT        27

// Safety Thresholds (ADC 0-4095)
#define CH4_WARN_ADC    1600
#define CH4_CRIT_ADC    2400
#define CO_WARN_ADC     1500
#define CO_CRIT_ADC     2300
#define TEMP_WARN_C     38.0f
#define TEMP_CRIT_C     45.0f
#define VIB_WARN_G      1.35f
#define VIB_CRIT_G      2.20f

// AI Linear Risk Score Weights (updated by ai_engine/export_thresholds.py)
const float W_CH4  = 1.85f;
const float W_CO   = 1.70f;
const float W_TEMP = 0.85f;
const float W_VIB  = 1.95f;
const float BIAS   = -2.40f;

#endif // CONFIG_H
