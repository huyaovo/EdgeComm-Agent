/*
 * config.example.h - 配置文件模板
 *
 * 使用说明：
 *   1. 将此文件复制为 config.h
 *   2. 填入你的 WiFi 信息、API Key 和设备 ID
 *   3. 在 Arduino IDE 中确保 config.h 与 .ino 文件在同一目录下
 *
 * 注意：config.h 已在 .gitignore 中，不会被提交到 Git。
 */

#ifndef CONFIG_H
#define CONFIG_H

// ===== WiFi 配置 =====
#define WIFI_SSID     "你的WiFi名称"
#define WIFI_PASSWORD "你的WiFi密码"

// ===== 通义千问 API 配置 =====
// 从阿里云百炼平台获取：https://dashscope.aliyun.com/
#define QWEN_API_KEY  "sk-your-api-key-here"

// ===== 设备标识 =====
// 修改为一个唯一名称，避免在公共 MQTT 服务器上 ID 冲突
#define DEVICE_ID "edgecomm_yourname_001"

// ===== MQTT 服务器（通常无需修改）=====
#define MQTT_BROKER "broker.hivemq.com"
#define MQTT_PORT 1883

#endif // CONFIG_H
