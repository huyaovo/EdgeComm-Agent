/*
 * wifi_manager.h - WiFi连接管理
 */

#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>

/*
 * ⚠️ 配置说明：
 * 将下面的 YOUR_WIFI_SSID 和 YOUR_WIFI_PASSWORD 替换为你的WiFi信息。
 * 也可以复制 config/config.example.h 为 config.h 统一管理配置。
 */
#ifndef WIFI_SSID
#define WIFI_SSID "YOUR_WIFI_SSID"       // WiFi名称
#endif

#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD" // WiFi密码
#endif

// 连接WiFi，返回true表示成功
bool wifi_connect() {
    Serial.print("[WiFi] 正在连接: ");
    Serial.println(WIFI_SSID);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n[WiFi] 连接成功！");
        Serial.print("[WiFi] IP地址: ");
        Serial.println(WiFi.localIP());
        return true;
    } else {
        Serial.println("\n[WiFi] 连接失败，请检查WiFi名称和密码");
        return false;
    }
}

// 检查WiFi是否仍然连接
bool wifi_is_connected() {
    return WiFi.status() == WL_CONNECTED;
}

#endif // WIFI_MANAGER_H
