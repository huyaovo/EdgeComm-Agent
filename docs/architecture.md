---
AIGC:
    Label: "1"
    ContentProducer: 001191440300708461136T1XGW3
    ProduceID: 10349d1f525e3892f1da5ac9745f8fe0_61084c536e2b11f1a0095254002afed2
    ReservedCode1: dLKvBtDXWRZoMjfobrfeoL2NJLFBsCFEfVBQ4hmR2F7ZhnkYdAAilflJb+ekfgQODmPCPsTYkWmBJyjJWLd0dgm4ys5EbfZPgc3RBHNH+vWqhx9csqtR+EO8TSxkwvARheFJnqesZiN+Y6FCfz1i3thBYIaUFYlfJlLlcNvgP5DMREYvrls2doGItng=
    ContentPropagator: 001191440300708461136T1XGW3
    PropagateID: 10349d1f525e3892f1da5ac9745f8fe0_61084c536e2b11f1a0095254002afed2
    ReservedCode2: dLKvBtDXWRZoMjfobrfeoL2NJLFBsCFEfVBQ4hmR2F7ZhnkYdAAilflJb+ekfgQODmPCPsTYkWmBJyjJWLd0dgm4ys5EbfZPgc3RBHNH+vWqhx9csqtR+EO8TSxkwvARheFJnqesZiN+Y6FCfz1i3thBYIaUFYlfJlLlcNvgP5DMREYvrls2doGItng=
---

# EdgeComm-Agent 系统架构

## 概述

EdgeComm-Agent 是一个运行在 ESP32-S3 上的具身智能边缘通信节点项目。它通过分层架构实现硬件抽象、AI Agent 工具调用和远程通信的完全解耦。

## 架构分层

```
┌─────────────────────────────────────────────┐
│            用户层 (User Layer)                │
│      串口终端 / Python控制台 / 移动端         │
└────────────────────┬────────────────────────┘
                     │ MQTT / 串口
┌────────────────────▼────────────────────────┐
│        通信层 (Communication Layer)           │
│         MQTT Client (PubSubClient)           │
└────────────────────┬────────────────────────┘
                     │ Tool Calls
┌────────────────────▼────────────────────────┐
│         Agent 运行时 (Agent Runtime)          │
│   · Tool Calling   · 通义千问 API            │
│   · 对话管理        · JSON解析               │
└────────────────────┬────────────────────────┘
                     │ HAL接口
┌────────────────────▼────────────────────────┐
│    硬件抽象层 (Hardware Abstraction Layer)    │
│   hal_get_temperature() / hal_read_all()    │
└────────────────────┬────────────────────────┘
                     │ I2C
┌────────────────────▼────────────────────────┐
│          硬件层 (Hardware Layer)             │
│     ESP32-S3 + GY-39 (BMP280 + BH1750)      │
└─────────────────────────────────────────────┘
```

## 模块说明

### 1. 硬件层 (Hardware Layer)
- **ESP32-S3**：主控芯片，双核 Xtensa LX7，内置 WiFi/BLE
- **GY-39**：多合一传感器模块，内含 BMP280（温度/气压）和 BH1750（光照）
- **通信协议**：I2C（SCL=GPIO22, SDA=GPIO21）

### 2. 硬件抽象层 (HAL)
- `hal_sensors.h/cpp`：统一传感器接口
- 上层代码只需调用 `hal_get_temperature()` 等函数
- 输出格式：JSON 字符串，方便网络传输和 AI 解析

### 3. Agent 运行时 (Agent Runtime)
- `agent_runtime.h/cpp`：Tool Calling 引擎
- 定义 4 种工具：`get_all_sensor_data`、`get_temperature`、`get_pressure`、`get_light`
- 核心流程：用户问题 → 发送给大模型（含工具定义）→ 解析 tool_calls → 执行硬件操作 → 回传结果 → 生成最终回答
- 大模型：通义千问 (qwen-turbo)，通过 OpenAI 兼容 API 接入

### 4. 通信层 (Communication Layer)
- `mqtt_client.h/cpp`：MQTT 客户端封装
- 三个 Topic：`sensors`（数据上报）、`command`（指令接收）、`reply`（回复推送）
- 默认使用 HiveMQ 公共 Broker
- `wifi_manager.h`：WiFi 连接管理

## 数据流

```
传感器 → HAL层读取 → JSON序列化 → MQTT发布 (30秒/次)
                                          ↓
用户命令 → MQTT发布 → ESP32订阅接收 → Agent处理
                                          ↓
                                  大模型API调用
                                          ↓
                                  工具执行 → 结果回传
                                          ↓
                                  最终回答 → MQTT发布
```

## 技术栈

| 层级 | 技术 | 语言 |
|------|------|------|
| 固件 | Arduino Framework, ESP32 | C++ |
| AI | 通义千问 (Qwen) API | - |
| 通信 | MQTT (PubSubClient) | - |
| 远程控制 | Python + paho-mqtt | Python |
| 依赖库 | ArduinoJson, Adafruit_BMP280, BH1750 | C++ |
*（内容由AI生成，仅供参考）*
