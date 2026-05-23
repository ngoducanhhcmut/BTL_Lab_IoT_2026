"""
device2_simulator.py
Gia lap IoT Device 2 ket noi len CoreIOT (app.coreiot.io)

Thu vien yeu cau: paho-mqtt==1.6.1
Cai dat: pip install paho-mqtt==1.6.1

TUYET DOI KHONG dung paho-mqtt 2.0 - co che xac thuc username/password se khac,
gay loi ket noi.

Luu y khi them Device 2 vao Widget ban do OpenStreetMap:
  CoreIOT tu dong doi ten bien trung lap (latitude/longitude).
  Phai vao Edit Widget -> nhan bieu tuong but -> sua lai dung ten
  data key (latitude, longitude) thi thiet bi moi hien thi dung vi tri.
"""

import json
import random
import time
import paho.mqtt.client as mqtt

# ── Cau hinh ket noi CoreIOT ─────────────────────────────────
BROKER = "app.coreiot.io"
PORT   = 1883
TOKEN  = "ywn2pQicnuy6yde6n7yQ"

# ── Toa do gia lap (quan 1, TP. Ho Chi Minh) ────────────────
LATITUDE  = 10.7756
LONGITUDE = 106.7034

# ── Topic MQTT ──────────────────────────────────────────────
TOPIC_TELEMETRY    = "v1/devices/me/telemetry"
TOPIC_RPC_REQUEST  = "v1/devices/me/rpc/request/+"
TOPIC_RPC_RESPONSE = "v1/devices/me/rpc/response/{}"

led_state = False


def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print("[Device 2] Ket noi CoreIOT thanh cong!")
        client.subscribe(TOPIC_RPC_REQUEST)
        print("[Device 2] Da subscribe RPC request topic")
    else:
        print(f"[Device 2] Ket noi that bai, ma loi: {rc}")


def on_message(client, userdata, msg):
    """Xu ly lenh RPC - phan hoi trong 500ms de tranh Timeout error."""
    global led_state

    try:
        request_id = msg.topic.split("/")[-1]
        payload    = json.loads(msg.payload.decode())

        method = payload.get("method", "")
        params = payload.get("params", {})

        print(f"[Device 2] Nhan RPC | method={method} | params={params}")

        if method == "setSwitchValue":
            led_state = bool(params)
            print(f"[Device 2] LED -> {'BAT' if led_state else 'TAT'}")

        response_topic = TOPIC_RPC_RESPONSE.format(request_id)
        response_body  = json.dumps({"result": "ok", "led": led_state})
        client.publish(response_topic, response_body)
        print(f"[Device 2] Da phan hoi RPC -> {response_body}")

    except Exception as e:
        print(f"[Device 2] Loi xu ly RPC: {e}")


def build_telemetry():
    """Tao goi telemetry voi du lieu cam bien + toa do GPS."""
    return {
        "temperature": round(random.uniform(22.0, 38.0), 2),
        "humidity":    round(random.uniform(40.0, 90.0), 2),
        "latitude":    LATITUDE,
        "longitude":   LONGITUDE,
    }


def main():
    client = mqtt.Client()
    client.username_pw_set(TOKEN, password=None)
    client.on_connect = on_connect
    client.on_message = on_message

    print(f"[Device 2] Dang ket noi toi {BROKER}:{PORT} ...")
    client.connect(BROKER, PORT, keepalive=60)
    client.loop_start()

    time.sleep(2)

    print("[Device 2] Bat dau gui telemetry moi 5 giay...")
    try:
        while True:
            payload = build_telemetry()
            client.publish(TOPIC_TELEMETRY, json.dumps(payload))
            print(f"[Device 2] Gui: {payload}")
            time.sleep(5)

    except KeyboardInterrupt:
        print("\n[Device 2] Dung chuong trinh.")
        client.loop_stop()
        client.disconnect()


if __name__ == "__main__":
    main()
