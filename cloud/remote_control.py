#!/usr/bin/env python3
"""
EdgeComm-Agent 远程控制脚本

在电脑上运行，通过MQTT远程控制ESP32上的Agent。

依赖安装：pip install -r requirements.txt
"""

import paho.mqtt.client as mqtt
import time
import json
import sys

# ─── 配置（与ESP32代码里的DEVICE_ID一致！）─────────────────────

DEVICE_ID = "edgecomm_zhang_001"       # 改成你自己的设备ID
MQTT_BROKER = "broker.hivemq.com"
MQTT_PORT = 1883

TOPIC_COMMAND = f"edgecomm/{DEVICE_ID}/command"
TOPIC_REPLY   = f"edgecomm/{DEVICE_ID}/reply"
TOPIC_SENSOR  = f"edgecomm/{DEVICE_ID}/sensors"


# ─── 回调函数 ─────────────────────────────────────────────────

def on_connect(client, userdata, flags, rc):
    """连接成功时触发"""
    if rc == 0:
        print(f" 已连接到MQTT服务器 {MQTT_BROKER}")
        # 订阅回复和传感器频道
        client.subscribe(TOPIC_REPLY)
        client.subscribe(TOPIC_SENSOR)
        print(f" 监听中...")
        print(f"   数据频道: {TOPIC_SENSOR}")
        print(f"   回复频道: {TOPIC_REPLY}\n")
    else:
        print(f" 连接失败，错误码: {rc}")


def on_message(client, userdata, msg):
    """收到消息时触发"""
    topic = msg.topic
    payload = msg.payload.decode('utf-8')

    if topic == TOPIC_SENSOR:
        # 解析传感器数据
        try:
            data = json.loads(payload)
            print(f" 传感器数据更新:")
            print(f"   温度: {data.get('temperature', 'N/A')} °C")
            print(f"   气压: {data.get('pressure', 'N/A')} hPa")
            print(f"   光照: {data.get('lux', 'N/A')} lux\n")
        except json.JSONDecodeError:
            print(f" 传感器: {payload}\n")

    elif topic == TOPIC_REPLY:
        print(f" Agent回复: {payload}\n")
        print("─" * 50)


# ─── 主程序 ───────────────────────────────────────────────────

def main():
    print("=" * 50)
    print("  EdgeComm-Agent 远程控制台")
    print("=" * 50)

    # 创建MQTT客户端
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = on_message

    # 连接到MQTT服务器
    print(f"正在连接到 {MQTT_BROKER}...")
    try:
        client.connect(MQTT_BROKER, MQTT_PORT, 60)
    except Exception as e:
        print(f"连接失败: {e}")
        sys.exit(1)

    # 在后台运行MQTT（非阻塞）
    client.loop_start()
    time.sleep(2)  # 等待连接建立

    print("\n 远程对话模式（输入问题发送给ESP32，输入 'quit' 退出）\n")

    try:
        while True:
            command = input("你的指令 > ").strip()

            if command.lower() == 'quit':
                print("再见！")
                break

            if command:
                print(f" 发送指令: {command}")
                client.publish(TOPIC_COMMAND, command)
                time.sleep(0.5)  # 给ESP32一点处理时间

    except KeyboardInterrupt:
        print("\n退出。")

    client.loop_stop()
    client.disconnect()


if __name__ == "__main__":
    main()
