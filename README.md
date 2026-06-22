---
AIGC:
    Label: "1"
    ContentProducer: 001191440300708461136T1XGW3
    ProduceID: 10349d1f525e3892f1da5ac9745f8fe0_605640546e2b11f1aa625254006c9bbf
    ReservedCode1: /guDGFhL9TTQ5MSjPLYgV8RpvfQQfjGHS4PDod8anSDWhPAh2JKMIs4sJh9/CPzF2clgyv6mq5WNawGNYMmqZuCKZcwPVBPG1agbpN0ChooK2EV4baSmmyRNQH4BTwapn7CHeJz/vALibkKZaUSQR1PaYcbU7hdvrBbq4zFg8+xBKz9InUAE1pnOvxc=
    ContentPropagator: 001191440300708461136T1XGW3
    PropagateID: 10349d1f525e3892f1da5ac9745f8fe0_605640546e2b11f1aa625254006c9bbf
    ReservedCode2: /guDGFhL9TTQ5MSjPLYgV8RpvfQQfjGHS4PDod8anSDWhPAh2JKMIs4sJh9/CPzF2clgyv6mq5WNawGNYMmqZuCKZcwPVBPG1agbpN0ChooK2EV4baSmmyRNQH4BTwapn7CHeJz/vALibkKZaUSQR1PaYcbU7hdvrBbq4zFg8+xBKz9InUAE1pnOvxc=
---

# EdgeComm-Agent

> 运行在 ESP32 上的具身智能边缘通信节点 —— 一个"会思考的物联网设备"

[![Arduino](https://img.shields.io/badge/Arduino-ESP32S3-blue)](https://www.arduino.cc/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Platform](https://img.shields.io/badge/Platform-ESP32--S3-green)](https://www.espressif.com/)
[![Python](https://img.shields.io/badge/Python-3.11+-blue)](https://www.python.org/)

## 项目亮点

- **AI 驱动**：集成通义千问大模型，支持自然语言控制硬件
- **Tool Calling**：将传感器封装为 AI 工具，实现自主硬件调度
- **边缘通信**：通过 MQTT 实现云边协同，支持远程指令下发
- **分层架构**：HAL 硬件抽象层 + Agent 运行时 + 通信层完全解耦

## 系统架构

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

### Tool Calling 工作流

```
用户输入：「现在温度多少？热不热？」
              ↓
     [Agent 接收问题]
              ↓
     [Agent 思考：需要获取温度 → 调用 get_temperature 工具]
              ↓
     [Agent 调用工具: get_temperature()]
              ↓
     [ESP32 执行并返回: {"temperature": 28.5}]
              ↓
     [Agent 根据数据生成回答]
              ↓
用户收到：「当前温度 28.5℃，环境偏热。建议开启空调。」
```

## 硬件需求

| 元件 | 型号 | 说明 |
|------|------|------|
| 主控 | ESP32-S3-DevKitC-1 | 主控芯片，带 WiFi |
| 传感器 | GY-39 | 温度/气压/光照 |
| 面包板 | 400 孔 | 临时连接用 |

**接线方式：**

```
ESP32-S3  →  GY-39
  3.3V    →  VCC
  GND     →  GND
  GPIO22  →  SCL
  GPIO21  →  SDA
```

详见 [docs/wiring_diagram.md](docs/wiring_diagram.md)

## 快速开始

### 前置条件

- Arduino IDE (2.x+) 或 VS Code + PlatformIO
- Python 3.11+
- Git

### 1. 克隆项目

```bash
git clone https://github.com/你的用户名/EdgeComm-Agent.git
cd EdgeComm-Agent
```

### 2. 配置参数

```bash
# 复制配置文件模板
cp config/config.example.h config/config.h
```

编辑 `config/config.h`，填入你的配置：

```cpp
#define WIFI_SSID     "你的WiFi名称"
#define WIFI_PASSWORD "你的WiFi密码"
#define QWEN_API_KEY  "sk-your-api-key-here"  // https://dashscope.aliyun.com/
#define DEVICE_ID     "edgecomm_yourname_001"  // 唯一标识
```

### 3. 安装 Arduino 依赖库

在 Arduino IDE → 管理库中安装：

- **ArduinoJson** by Benoit Blanchon（6.x 版本）
- **Adafruit BMP280 Library** by Adafruit
- **BH1750** by Christopher Laws
- **PubSubClient** by Nick O'Leary

### 4. 烧录固件

1. 用 Arduino IDE 打开 `firmware/EdgeComm-Agent/EdgeComm-Agent.ino`
2. 选择开发板：`工具 → 开发板 → ESP32 Arduino → ESP32S3 Dev Module`
3. 选择端口：`工具 → 端口 → COMx`
4. 点击上传按钮烧录
5. 打开串口监视器（波特率 115200）

### 5. 运行远程控制

```bash
pip install -r cloud/requirements.txt
python cloud/remote_control.py
```

## 使用示例

### 本地串口对话

```
你: 现在温度多少？热不热？
Agent: 当前温度是 28.5℃，环境偏热。建议开启空调保持舒适温度。

你: 分析一下当前环境状况，给出综合建议
Agent: 当前环境：温度 28.5℃(偏高)，气压 1013hPa(正常)，光照 456lux(室内正常)。
      建议：开启空调降温，当前光线充足无需开灯。
```

### 远程 MQTT 控制

```
你的指令 > 现在光线好不好？
 发送指令: 现在光线好不好？
 Agent回复: 当前光照强度为 456 lux，属于室内正常照明水平，光线良好。
```

## 项目结构

```
EdgeComm-Agent/
├── firmware/                      # ESP32固件（C++）
│   └── EdgeComm-Agent/
│       ├── EdgeComm-Agent.ino     # 主程序
│       ├── hal_sensors.h          # 传感器硬件抽象层（头文件）
│       ├── hal_sensors.cpp        # 传感器硬件抽象层（实现）
│       ├── wifi_manager.h         # WiFi连接管理
│       ├── agent_runtime.h        # Agent Tool Calling运行时（头文件）
│       ├── agent_runtime.cpp      # Agent Tool Calling运行时（实现）
│       ├── mqtt_client.h          # MQTT通信层（头文件）
│       └── mqtt_client.cpp        # MQTT通信层（实现）
├── cloud/                         # 云端脚本（Python）
│   ├── remote_control.py          # MQTT远程控制台
│   └── requirements.txt           # Python依赖
├── docs/                          # 文档
│   ├── architecture.md            # 系统架构说明
│   └── wiring_diagram.md          # 接线图文档
├── config/                        # 配置文件
│   └── config.example.h           # 配置文件模板
├── tests/                         # 测试
│   └── test_hal_sensors.cpp       # HAL层单元测试
├── scripts/                       # 工具脚本
│   └── setup.sh                   # 项目初始化脚本
├── images/                        # 图片资源
├── LICENSE                        # MIT开源许可证
├── README.md                      # 项目说明
└── .gitignore                     # Git忽略规则
```

## 技术栈

| 层级 | 技术 | 语言 |
|------|------|------|
| 固件框架 | Arduino Framework, ESP32 | C/C++ |
| AI 模型 | 通义千问 (Qwen-turbo) | API |
| 通信协议 | MQTT (PubSubClient) | - |
| 远程控制 | Python + paho-mqtt | Python |
| JSON 解析 | ArduinoJson 6.x | C++ |
| 传感器驱动 | Adafruit BMP280, BH1750 | C/C++ |

## 路线图

- [x] 硬件驱动层（HAL）
- [x] Agent Tool Calling
- [x] MQTT 远程通信
- [ ] 微信/飞书 Bot 集成
- [ ] 数据可视化面板
- [ ] OTA 远程升级
- [ ] LoRa 模块支持
- [ ] 更多传感器支持（土壤湿度、CO2、PM2.5）

## 常见问题

**传感器初始化失败（找不到 BMP280）**
- 检查 SDA/SCL 是否接反
- 尝试将代码中的 `0x76` 改为 `0x77`
- 使用 I2C 扫描程序确认设备地址

**WiFi 连接失败**
- ESC32-S3 只支持 2.4GHz，不支持 5GHz
- 确认 WiFi 名称和密码正确（注意大小写）

**API 调用失败**
- 确认 API Key 填写正确，无多余空格
- 检查阿里云账户是否有余额/免费额度
- 确认 ESP32 能访问外网

## 开源协议

MIT License - 详见 [LICENSE](LICENSE)

---

如果这个项目对你有帮助，请点个 Star！
*（内容由AI生成，仅供参考）*
