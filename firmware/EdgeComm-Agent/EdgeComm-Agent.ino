/*
 * EdgeComm-Agent.ino - 最终整合版本
 *
 * 项目：基于ESP32的具身智能边缘通信节点
 * 功能：
 *   1. 每30秒自动上报传感器数据到MQTT
 *   2. 接收远程指令，通过Agent处理后回复
 *   3. 串口本地对话功能保留
 *
 * 作者：EdgeComm-Agent Team
 * 许可证：MIT License
 */

#include "hal_sensors.h"
#include "wifi_manager.h"
#include "agent_runtime.h"
#include "mqtt_client.h"

AgentRuntime agent;
MQTTClient mqttClient;

unsigned long lastSensorReport = 0;
const long SENSOR_REPORT_INTERVAL = 30000;  // 30秒上报一次

// ─── MQTT消息回调：收到远程指令时触发 ─────────────────────────

void onMqttMessage(String topic, String message) {
    if (topic == TOPIC_COMMAND) {
        Serial.println("\n[系统] 收到远程指令: " + message);

        // 用Agent处理这条指令
        String reply = agent.run(message);

        // 把Agent的回复发布到回复频道
        mqttClient.publish(TOPIC_REPLY, reply);

        // 同时在串口打印
        Serial.println("[Agent回复] " + reply);
    }
}

// ─── 上报传感器数据 ────────────────────────────────────────────

void reportSensorData() {
    SensorData data = hal_read_all();
    if (data.valid) {
        String jsonData = hal_to_json(data);
        mqttClient.publish(TOPIC_SENSOR, jsonData);
    }
}

// ─── 初始化 ───────────────────────────────────────────────────

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n=====================================");
    Serial.println("  EdgeComm-Agent v0.3.0");
    Serial.println("  边缘AI通信节点 · 完整版");
    Serial.println("=====================================\n");

    // 1. 初始化传感器
    if (!hal_sensors_init()) {
        Serial.println(" 传感器初始化失败！");
        while (1) delay(1000);
    }

    // 2. 连接WiFi
    if (!wifi_connect()) {
        Serial.println(" WiFi连接失败！");
        while (1) delay(1000);
    }

    // 3. 连接MQTT
    if (!mqttClient.begin(onMqttMessage)) {
        Serial.println(" MQTT连接失败，继续运行（本地功能仍可用）");
    }

    Serial.println("\n 系统完全就绪！");
    Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
    Serial.println("本地对话：在串口输入框输入问题");
    Serial.println("远程控制：向MQTT Topic发送指令");
    Serial.printf("指令Topic: %s\n", TOPIC_COMMAND);
    Serial.printf("回复Topic: %s\n", TOPIC_REPLY);
    Serial.printf("数据Topic: %s\n", TOPIC_SENSOR);
    Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");

    // 立即上报一次数据
    reportSensorData();
}

// ─── 主循环 ───────────────────────────────────────────────────

void loop() {
    // 保持MQTT连接
    mqttClient.loop();

    // 定时上报传感器数据
    unsigned long now = millis();
    if (now - lastSensorReport >= SENSOR_REPORT_INTERVAL) {
        lastSensorReport = now;
        reportSensorData();
    }

    // 本地串口对话
    if (Serial.available() > 0) {
        String userInput = Serial.readStringUntil('\n');
        userInput.trim();

        if (userInput.length() > 0) {
            Serial.println("\n 你: " + userInput);
            Serial.println(" Agent思考中...");
            String answer = agent.run(userInput);
            Serial.println(" Agent: " + answer);
            Serial.println();
        }
    }

    delay(100);
}
