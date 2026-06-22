/*
 * hal_sensors.cpp - 传感器硬件抽象层实现
 */

#include "hal_sensors.h"
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <BH1750.h>

// 传感器对象（私有，外部不可直接访问）
static Adafruit_BMP280 bmp;
static BH1750 lightMeter;
static bool initialized = false;

// ─── 初始化函数 ───────────────────────────────────────────────

bool hal_sensors_init() {
    // 初始化I2C总线
    Wire.begin(21, 22);  // SDA=GPIO21, SCL=GPIO22

    // 初始化BMP280
    if (!bmp.begin(0x76)) {
        Serial.println("[HAL] BMP280初始化失败");
        return false;
    }

    // 配置BMP280采样率（提高精度）
    bmp.setSampling(
        Adafruit_BMP280::MODE_NORMAL,     // 正常模式
        Adafruit_BMP280::SAMPLING_X2,     // 温度过采样x2
        Adafruit_BMP280::SAMPLING_X16,    // 气压过采样x16
        Adafruit_BMP280::FILTER_X16,      // IIR滤波
        Adafruit_BMP280::STANDBY_MS_500   // 采样间隔500ms
    );

    // 初始化BH1750
    lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE);

    initialized = true;
    Serial.println("[HAL] 所有传感器初始化成功");
    return true;
}

// ─── 数据读取函数 ─────────────────────────────────────────────

SensorData hal_read_all() {
    SensorData data;
    if (!initialized) {
        data.valid = false;
        return data;
    }

    data.temperature = bmp.readTemperature();
    data.pressure = bmp.readPressure() / 100.0F;
    data.lux = lightMeter.readLightLevel();
    data.valid = true;

    return data;
}

float hal_get_temperature() {
    return bmp.readTemperature();
}

float hal_get_pressure() {
    return bmp.readPressure() / 100.0F;
}

float hal_get_lux() {
    return lightMeter.readLightLevel();
}

// ─── JSON序列化 ───────────────────────────────────────────────

String hal_to_json(SensorData data) {
    if (!data.valid) {
        return "{\"error\":\"sensor not ready\"}";
    }

    // 手动构建JSON字符串
    String json = "{";
    json += "\"temperature\":" + String(data.temperature, 2) + ",";
    json += "\"pressure\":" + String(data.pressure, 2) + ",";
    json += "\"lux\":" + String(data.lux, 1);
    json += "}";

    return json;
}
