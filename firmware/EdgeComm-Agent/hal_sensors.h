/*
 * hal_sensors.h - 传感器硬件抽象层
 *
 * 这个文件定义了统一的传感器接口。
 * 上层的Agent代码只需要调用这些函数，不需要知道底层细节。
 */

#ifndef HAL_SENSORS_H
#define HAL_SENSORS_H

#include <Arduino.h>

// 定义一个结构体，存放所有传感器数据
// 结构体就像一个"数据容器"，把相关数据打包在一起
struct SensorData {
    float temperature;   // 温度（℃）
    float pressure;      // 气压（hPa）
    float lux;           // 光照（lux）
    bool valid;          // 数据是否有效（防止传感器错误）
};

// ─── 对外暴露的函数接口 ───────────────────────────────────────
// 初始化所有传感器（在setup()里调用一次）
bool hal_sensors_init();

// 读取所有传感器数据，返回SensorData结构体
SensorData hal_read_all();

// 单独读取温度（方便Agent调用）
float hal_get_temperature();

// 单独读取气压
float hal_get_pressure();

// 单独读取光照
float hal_get_lux();

// 把传感器数据转换成JSON字符串（方便网络传输）
// 例如输出：{"temperature":25.3,"pressure":1013.2,"lux":450}
String hal_to_json(SensorData data);

#endif // HAL_SENSORS_H
