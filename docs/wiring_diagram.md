---
AIGC:
    Label: "1"
    ContentProducer: 001191440300708461136T1XGW3
    ProduceID: 10349d1f525e3892f1da5ac9745f8fe0_61acd40f6e2b11f1aa625254006c9bbf
    ReservedCode1: IbzarS2vpTgTDhwZQIrpNZ7P6OIJEFrOxAknkNdp19c+u5ctWjRLTwovP3X1suwTzz0I78vmISfcvTYAA2NdFfso7MdCVy2PpYjy2LL7SlwA458jS6ndx8lWf9kry4132QQwB3Fs3v2Dvy8kZICPMmhP1LuA4V3Bq6QpO5Z+I/RlOqGTFFR/Cx70r68=
    ContentPropagator: 001191440300708461136T1XGW3
    PropagateID: 10349d1f525e3892f1da5ac9745f8fe0_61acd40f6e2b11f1aa625254006c9bbf
    ReservedCode2: IbzarS2vpTgTDhwZQIrpNZ7P6OIJEFrOxAknkNdp19c+u5ctWjRLTwovP3X1suwTzz0I78vmISfcvTYAA2NdFfso7MdCVy2PpYjy2LL7SlwA458jS6ndx8lWf9kry4132QQwB3Fs3v2Dvy8kZICPMmhP1LuA4V3Bq6QpO5Z+I/RlOqGTFFR/Cx70r68=
---

# 硬件接线图

## 所需元件

| 元件 | 型号 | 数量 |
|------|------|------|
| 主控芯片 | ESP32-S3-DevKitC-1 | 1 块 |
| 温湿度传感器 | GY-39 模块（带光照/气压/温湿度）| 1 个 |
| 面包板 | 400 孔面包板 | 1 块 |
| 杜邦线 | 公对公 | 4 根 |
| 数据线 | USB-C 数据线（支持数据传输）| 1 根 |

## 接线表

| ESP32-S3 引脚 | 连接 | GY-39 引脚 |
|---------------|------|------------|
| 3.3V | ───→ | VCC |
| GND | ───→ | GND |
| GPIO22 | ───→ | SCL |
| GPIO21 | ───→ | SDA |

## 接线步骤

1. 将 ESP32-S3 开发板插在面包板上（引脚对准面包板小孔，用力压下去）
2. 将 GY-39 模块也插在面包板的空白区域
3. 用红色杜邦线连接：ESP32 的 3.3V → GY-39 的 VCC
4. 用黑色杜邦线连接：ESP32 的 GND → GY-39 的 GND
5. 用黄色杜邦线连接：ESP32 的 GPIO22 → GY-39 的 SCL
6. 用蓝色杜邦线连接：ESP32 的 GPIO21 → GY-39 的 SDA

## 接线检查

- 确认共有 **4 根**杜邦线连接了 ESP32 和 GY-39
- 确认 GY-39 模块上有 SCL/SDA 引脚标注
- 确认使用的是 USB-C **数据线**（非纯充电线）

## 引脚说明

### ESP32-S3 关键引脚
- **3.3V**：电源正极输出
- **GND**：接地
- **GPIO21**：I2C 数据线 (SDA)
- **GPIO22**：I2C 时钟线 (SCL)

### GY-39 传感器
- **VCC**：电源正极（3.3V 输入）
- **GND**：电源负极
- **SCL**：I2C 时钟线
- **SDA**：I2C 数据线
- 其余引脚（TX/RX）本项目未使用

## 常见问题排查

**传感器初始化失败（找不到 BMP280）**
1. 检查 SDA/SCL 是否接反
2. 尝试将代码中的 `0x76` 改为 `0x77`（部分 GY-39 模块地址不同）
3. 使用 I2C 扫描程序确认设备地址

**读数异常或为零**
1. 确认 3.3V 供电正常
2. 检查杜邦线接触是否良好
3. 尝试重新插拔传感器模块
*（内容由AI生成，仅供参考）*
