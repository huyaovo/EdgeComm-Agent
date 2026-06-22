/*
 * test_hal_sensors.cpp - 硬件抽象层单元测试
 *
 * 此文件用于桌面端模拟测试 HAL 层接口，
 * 实际测试时需要在 ESP32 上运行。
 *
 * 编译（桌面端模拟）：
 *   g++ -std=c++11 -I../firmware/EdgeComm-Agent test_hal_sensors.cpp -o test_hal_sensors
 *
 * 注意：桌面端编译需要 mock Arduino/Wire 等库。
 * 完整测试建议使用 PlatformIO 或 Arduino IDE 的测试框架。
 */

#include <iostream>
#include <cassert>
#include <cstring>

// ─── Mock 数据结构（模拟 ESP32 环境）───────────────────────

// 模拟 SensorData 结构体
struct SensorData {
    float temperature;
    float pressure;
    float lux;
    bool valid;
};

// ─── 模拟 JSON 序列化（与 hal_sensors.cpp 逻辑一致）────

std::string hal_to_json_mock(SensorData data) {
    if (!data.valid) {
        return "{\"error\":\"sensor not ready\"}";
    }

    char buffer[256];
    snprintf(buffer, sizeof(buffer),
             "{\"temperature\":%.2f,\"pressure\":%.2f,\"lux\":%.1f}",
             data.temperature, data.pressure, data.lux);
    return std::string(buffer);
}

// ─── 测试用例 ──────────────────────────────────────────────

void test_valid_sensor_data() {
    SensorData data = {25.5f, 1013.25f, 450.0f, true};
    std::string json = hal_to_json_mock(data);

    std::cout << "测试 1 - 有效数据序列化: " << json << std::endl;

    assert(json.find("\"temperature\":25.50") != std::string::npos);
    assert(json.find("\"pressure\":1013.25") != std::string::npos);
    assert(json.find("\"lux\":450.0") != std::string::npos);
    std::cout << "  PASS" << std::endl;
}

void test_invalid_sensor_data() {
    SensorData data = {0.0f, 0.0f, 0.0f, false};
    std::string json = hal_to_json_mock(data);

    std::cout << "测试 2 - 无效数据序列化: " << json << std::endl;

    assert(json.find("sensor not ready") != std::string::npos);
    std::cout << "  PASS" << std::endl;
}

void test_extreme_values() {
    SensorData data = {-10.0f, 870.0f, 0.0f, true};
    std::string json = hal_to_json_mock(data);

    std::cout << "测试 3 - 极端值序列化: " << json << std::endl;

    assert(json.find("\"temperature\":-10.00") != std::string::npos);
    assert(json.find("\"pressure\":870.00") != std::string::npos);
    assert(json.find("\"lux\":0.0") != std::string::npos);
    std::cout << "  PASS" << std::endl;
}

// ─── 入口 ──────────────────────────────────────────────────

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << " EdgeComm-Agent HAL 层单元测试" << std::endl;
    std::cout << "========================================" << std::endl;

    test_valid_sensor_data();
    test_invalid_sensor_data();
    test_extreme_values();

    std::cout << "\n所有测试通过！" << std::endl;
    return 0;
}
