/*
 * mqtt_client.h - MQTT通信客户端
 */

#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include <WiFiClient.h>
#include <PubSubClient.h>
#include <Arduino.h>

// MQTT服务器配置
#ifndef MQTT_BROKER
#define MQTT_BROKER "broker.hivemq.com"
#endif

#ifndef MQTT_PORT
#define MQTT_PORT 1883
#endif

/*
 * ⚠️ 把 YOUR_DEVICE_ID 改成一个唯一标识，例如你的名字拼音+数字
 * 这很重要！因为是公共服务器，ID冲突会导致连接问题。
 * 也可以统一放在 config/config.h 中配置。
 */
#ifndef DEVICE_ID
#define DEVICE_ID "edgecomm_zhang_001"
#endif

// MQTT Topic定义（频道名称）
#ifndef TOPIC_SENSOR
#define TOPIC_SENSOR "edgecomm/" DEVICE_ID "/sensors"
#endif

#ifndef TOPIC_COMMAND
#define TOPIC_COMMAND "edgecomm/" DEVICE_ID "/command"
#endif

#ifndef TOPIC_REPLY
#define TOPIC_REPLY "edgecomm/" DEVICE_ID "/reply"
#endif

// 回调函数类型定义（收到消息时调用）
typedef void (*MessageCallback)(String topic, String message);

class MQTTClient {
public:
    MQTTClient();

    // 初始化并连接
    bool begin(MessageCallback callback);

    // 保持连接（在loop()里调用）
    void loop();

    // 发布消息到指定Topic
    bool publish(const char* topic, const String& message);

    // 订阅Topic（接收消息）
    bool subscribe(const char* topic);

    bool isConnected();

private:
    WiFiClient _wifiClient;
    PubSubClient _client;
    MessageCallback _userCallback;

    static void _internalCallback(char* topic, byte* payload, unsigned int length);
    static MQTTClient* _instance;  // 单例指针（用于静态回调）

    void reconnect();
};

#endif // MQTT_CLIENT_H
