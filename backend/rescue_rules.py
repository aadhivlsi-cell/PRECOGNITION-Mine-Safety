def evaluate_mine_alerts(data):
    alerts = []
    if data.get("sos"):
        alerts.append("MINER SOS TRIGGERED - DISPATCH RESCUE")
    if data.get("ch4_adc", 0) >= 2400:
        alerts.append("CRITICAL METHANE (CH4) LEAK")
    elif data.get("ch4_adc", 0) >= 1600:
        alerts.append("Elevated Methane (CH4)")
    if data.get("co_adc", 0) >= 2300:
        alerts.append("CRITICAL CARBON MONOXIDE (CO)")
    elif data.get("co_adc", 0) >= 1500:
        alerts.append("Elevated Carbon Monoxide (CO)")
    if data.get("vib_g", 0.0) >= 2.20:
        alerts.append("HIGH SEISMIC VIBRATION / COLLAPSE RISK")
    elif data.get("vib_g", 0.0) >= 1.35:
        alerts.append("Rock-mass micro-vibration anomaly")
    if data.get("temp_c", 25.0) >= 45.0:
        alerts.append("CRITICAL HEAT HAZARD")
    return alerts
