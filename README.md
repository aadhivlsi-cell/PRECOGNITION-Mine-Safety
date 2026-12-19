# PRECOGNITION – AI-Based Mine Safety and Rescue System

A complete project build package for an underground mine safety, hazard prediction, and emergency rescue system. PRECOGNITION combines **multi-sensor hazard telemetry** (methane, CO, temperature, humidity, seismic vibration/tilt, and worker vitals/SOS) with an **Edge/Cloud AI risk prediction engine**, a **Flask command dashboard**, and **wireless ESP32 firmware**.

## Directory Structure
```
precognition_mine_safety/
├── README.md
├── requirements.txt
├── firmware/
│   ├── esp32_mine_node.ino
│   └── config.h
├── ai_engine/
│   ├── generate_mine_data.py
│   ├── train_risk_model.py
│   └── export_thresholds.py
├── backend/
│   ├── server.py
│   └── rescue_rules.py
├── dashboard/
│   └── index.html
└── hardware/
    ├── bill_of_materials.csv
    └── wiring_guide.txt
```

## Quick Start

### 1. Train the AI Risk Prediction Model
```bash
pip install -r requirements.txt
python ai_engine/generate_mine_data.py
python ai_engine/train_risk_model.py
python ai_engine/export_thresholds.py
```

### 2. Run the Command Center Backend & Dashboard
```bash
python backend/server.py
```
Open `http://127.0.0.1:5000` in a browser to monitor mine zones, AI risk scores, active hazards, and rescue SOS alerts.

### 3. Flash the ESP32 Underground Node
1. Open `firmware/esp32_mine_node.ino` in Arduino IDE (ESP32 board package installed).
2. Install required libraries:
   - `PubSubClient`
   - `ArduinoJson`
   - `Adafruit MPU6050`
   - `Adafruit Unified Sensor`
   - `DHT sensor library`
3. Update Wi-Fi/MQTT settings and `NODE_ID` / `ZONE_NAME` in `firmware/config.h`.
4. Upload to **ESP32 Dev Module**.

## Alert & Rescue States
- **SAFE** — Normal gas, temperature, and rock-mass vibration levels.
- **WARNING** — Elevated methane/CO, temperature rise, or early micro-seismic vibration anomaly detected by AI.
- **CRITICAL / RESCUE** — Gas leak threshold breached, collapse/impact detected, or miner SOS button triggered. Activates local buzzer/strobe and dispatches a rescue alert to the surface dashboard.
