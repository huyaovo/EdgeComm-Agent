#include "mqtt_client.h"

MQTTClient* MQTTClient::_instance = nullptr;

MQTTClient::MQTTClient() : _client(_wifiClient) {
    _instance = this;
}

bool MQTTClient::begin(MessageCallback callback) {
    _userCallback = callback;

    _client.setServer(MQTT_BROKER, MQTT_PORT);
    _client.setCallback(_internalCallback);
    _client.setBufferSize(1024);  // 增大缓冲区，因为Agent回复可能较长

    Serial.println("[MQTT] 正在连接到 " + String(MQTT_BROKER) + "...");

    reconnect();

    if (_client.connected()) {
        // 订阅指令频道（接收远程控制）
        _client.subscribe(TOPIC_COMMAND);
        Serial.println("[MQTT] 已订阅指令频道: " + String(TOPIC_COMMAND));
        return true;
    }
    return false;
}

void MQTTClient::loop() {
    if (!_client.connected()) {
        reconnect();
    }
    _client.loop();
}

void MQTTClient::reconnect() {
    int attempts = 0;
    while (!_client.connected() && attempts < 5) {
        String clientId = String(DEVICE_ID) + "_" + String(random(1000));

        if (_client.connect(clientId.c_str())) {
            Serial.println("[MQTT] 连接成功！");
            _client.subscribe(TOPIC_COMMAND);
        } else {
            Serial.printf("[MQTT] 连接失败，状态码: %d，5秒后重试...\n", _client.state());
            delay(5000);
            attempts++;
        }
    }
}

bool MQTTClient::publish(const char* topic, const String& message) {
    bool result = _client.publish(topic, message.c_str());
    if (result) {
        Serial.println("[MQTT] 已发布到 " + String(topic));
    }
    return result;
}

bool MQTTClient::subscribe(const char* topic) {
    return _client.subscribe(topic);
}

bool MQTTClient::isConnected() {
    return _client.connected();
}

// 静态回调：把消息转发给用户定义的回调函数
void MQTTClient::_internalCallback(char* topic, byte* payload, unsigned int length) {
    String topicStr = String(topic);
    String message = "";

    for (unsigned int i = 0; i < length; i++) {
        message += (char)payload[i];
    }

    Serial.println("[MQTT] 收到消息 [" + topicStr + "]: " + message);

    if (_instance && _instance->_userCallback) {
        _instance->_userCallback(topicStr, message);
    }
}
