"""
device1_simulator.py
Gia lap IoT Device 1 ket noi len CoreIOT (app.coreiot.io)

Thu vien yeu cau: paho-mqtt==1.6.1
Cai dat: pip install paho-mqtt==1.6.1

TUYET DOI KHONG dung paho-mqtt 2.0 - co che xac thuc username/password se khac,
gay loi ket noi.
"""

import json
import random
import time
import paho.mqtt.client as mqtt

# ── Cau hinh ket noi CoreIOT ─────────────────────────────────
BROKER   = "app.coreiot.io"
PORT     = 1883
TOKEN    = "6XJNXZ47LuyvkkIOJZae"

# ── Toa do gia lap (TP. Ho Chi Minh) ────────────────────────
LATITUDE  = 10.7769
LONGITUDE = 106.7009

# ── Topic MQTT cua ThingsBoard/CoreIOT ──────────────────────
TOPIC_TELEMETRY    = "v1/devices/me/telemetry"
TOPIC_RPC_REQUEST  = "v1/devices/me/rpc/request/+"
TOPIC_RPC_RESPONSE = "v1/devices/me/rpc/response/{}"

# Trang thai LED (dieu khien qua RPC)
led_state = False


def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print("[Device 1] Ket noi CoreIOT thanh cong!")
        # Subscribe nhan lenh RPC tu Dashboard
        client.subscribe(TOPIC_RPC_REQUEST)
        print("[Device 1] Da subscribe RPC request topic")
    else:
        print(f"[Device 1] Ket noi that bai, ma loi: {rc}")


def on_message(client, userdata, msg):
    """
    Xu ly lenh RPC tu Dashboard (VD: bat/tat LED).
    QUAN TRONG: Phai publish phan hoi trong vong 500ms
    neu khong Dashboard se hien thi 'Timeout error'.
    """
    global led_state

    try:
        # Lay request_id tu topic (vi du: v1/.../rpc/request/5 -> id = 5)
        request_id = msg.topic.split("/")[-1]
        payload    = json.loads(msg.payload.decode())

        method = payload.get("method", "")
        params = payload.get("params", {})

        print(f"[Device 1] Nhan RPC | method={method} | params={params}")

        if method == "setSwitchValue":
            led_state = bool(params)
            print(f"[Device 1] LED -> {'BAT' if led_state else 'TAT'}")

        # Tra loi trong vong 500ms (RPC Timeout requirement)
        response_topic = TOPIC_RPC_RESPONSE.format(request_id)
        response_body  = json.dumps({"result": "ok", "led": led_state})
        client.publish(response_topic, response_body)
        print(f"[Device 1] Da phan hoi RPC -> {response_body}")

    except Exception as e:
        print(f"[Device 1] Loi xu ly RPC: {e}")


def build_telemetry():
    """Tao goi telemetry gia lap + toa do."""
    return {
        "temperature": round(random.uniform(24.0, 36.0), 2),
        "humidity":    round(random.uniform(45.0, 85.0), 2),
        "latitude":    LATITUDE,
        "longitude":   LONGITUDE,
    }


def main():
    client = mqtt.Client()

    # Xac thuc bang Access Token (Token = username, password de trong)
    client.username_pw_set(TOKEN, password=None)

    client.on_connect = on_connect
    client.on_message = on_message

    print(f"[Device 1] Dang ket noi toi {BROKER}:{PORT} ...")
    client.connect(BROKER, PORT, keepalive=60)

    # Chay vong lap MQTT trong thread rieng
    client.loop_start()

    # Cho den khi ket noi xong
    time.sleep(2)

    print("[Device 1] Bat dau gui telemetry moi 5 giay...")
    try:
        while True:
            payload = build_telemetry()
            client.publish(TOPIC_TELEMETRY, json.dumps(payload))
            print(f"[Device 1] Gui: {payload}")
            time.sleep(5)

    except KeyboardInterrupt:
        print("\n[Device 1] Dung chuong trinh.")
        client.loop_stop()
        client.disconnect()


if __name__ == "__main__":
    main()
