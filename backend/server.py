import json
import threading
import time
from flask import Flask, jsonify, send_from_directory
import paho.mqtt.client as mqtt
from rescue_rules import evaluate_mine_alerts

BROKER = "broker.hivemq.com"
PORT = 1883
TOPIC = "precognition/mine/telemetry"

app = Flask(__name__, static_folder="../dashboard")
nodes = {}

def on_connect(client, userdata, flags, rc):
    print(f"MQTT connected (rc={rc}), listening on {TOPIC}")
    client.subscribe(TOPIC)

def on_message(client, userdata, msg):
    try:
        data = json.loads(msg.payload.decode("utf-8"))
        node_id = data.get("node_id", "UNKNOWN")
        data["alerts"] = evaluate_mine_alerts(data)
        data["last_seen"] = time.strftime("%H:%M:%S")
        nodes[node_id] = data
        print(f"[{data['last_seen']}] {node_id} ({data.get('zone')}) -> {data.get('status')} | Risk={data.get('risk_score')}")
    except Exception as e:
        print(f"Message parse error: {e}")

def start_mqtt():
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = on_message
    client.connect(BROKER, PORT, 60)
    client.loop_forever()

@app.route("/")
def index():
    return send_from_directory("../dashboard", "index.html")

@app.route("/api/nodes")
def get_nodes():
    return jsonify(list(nodes.values()))

if __name__ == "__main__":
    t = threading.Thread(target=start_mqtt, daemon=True)
    t.start()
    app.run(host="0.0.0.0", port=5000, debug=False)
