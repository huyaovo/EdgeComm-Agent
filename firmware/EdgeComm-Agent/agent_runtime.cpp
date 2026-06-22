/*
 * agent_runtime.cpp - Agent运行时实现
 */

#include "agent_runtime.h"

// ─── 工具定义（JSON格式，告诉AI有哪些工具可以用）───────────────
// 这个字符串描述了我们的"工具箱"
// AI会根据这个描述决定用哪个工具
const char* TOOLS_DEFINITION = R"(
[
    {
        "type": "function",
        "function": {
            "name": "get_all_sensor_data",
            "description": "获取所有传感器的实时数据，包括温度、气压和光照强度",
            "parameters": {
                "type": "object",
                "properties": {},
                "required": []
            }
        }
    },
    {
        "type": "function",
        "function": {
            "name": "get_temperature",
            "description": "获取当前环境温度（摄氏度）",
            "parameters": {
                "type": "object",
                "properties": {},
                "required": []
            }
        }
    },
    {
        "type": "function",
        "function": {
            "name": "get_pressure",
            "description": "获取当前大气压强（百帕hPa）",
            "parameters": {
                "type": "object",
                "properties": {},
                "required": []
            }
        }
    },
    {
        "type": "function",
        "function": {
            "name": "get_light",
            "description": "获取当前环境光照强度（勒克斯lux）",
            "parameters": {
                "type": "object",
                "properties": {},
                "required": []
            }
        }
    }
]
)";

// ─── 执行工具函数 ─────────────────────────────────────────────

String AgentRuntime::executeTool(const String& toolName, const String& toolArgs) {
    Serial.println("[Agent] 执行工具: " + toolName);

    if (toolName == "get_all_sensor_data") {
        SensorData data = hal_read_all();
        return hal_to_json(data);
    } else if (toolName == "get_temperature") {
        float temp = hal_get_temperature();
        return "{\"temperature\":" + String(temp, 2) + "}";
    } else if (toolName == "get_pressure") {
        float press = hal_get_pressure();
        return "{\"pressure\":" + String(press, 2) + "}";
    } else if (toolName == "get_light") {
        float lux = hal_get_lux();
        return "{\"lux\":" + String(lux, 1) + "}";
    }

    return "{\"error\":\"unknown tool: " + toolName + "\"}";
}

// ─── 构建API请求 ──────────────────────────────────────────────

String AgentRuntime::buildRequest(const String& userQuestion, const String& toolResult) {
    // 使用ArduinoJson构建JSON请求体
    DynamicJsonDocument doc(4096);

    doc["model"] = QWEN_MODEL;
    doc["max_tokens"] = 500;

    JsonArray messages = doc.createNestedArray("messages");

    // 系统提示：告诉AI它是什么角色
    JsonObject sysMsg = messages.createNestedObject();
    sysMsg["role"] = "system";
    sysMsg["content"] = "你是一个运行在IoT边缘节点上的智能助手，负责分析传感器数据并给出建议。"
                        "当需要获取数据时，请使用提供的工具函数。"
                        "回答要简洁、自然、有帮助。";

    // 用户问题
    JsonObject userMsg = messages.createNestedObject();
    userMsg["role"] = "user";
    userMsg["content"] = userQuestion;

    // 如果有工具执行结果，附加进去
    if (toolResult.length() > 0) {
        JsonObject toolMsg = messages.createNestedObject();
        toolMsg["role"] = "tool";
        toolMsg["content"] = toolResult;
    }

    // 添加工具定义
    doc["tools"] = serialized(String(TOOLS_DEFINITION));
    doc["tool_choice"] = "auto";  // 让AI自动决定是否调用工具

    String output;
    serializeJson(doc, output);
    return output;
}

// ─── 调用大模型API ─────────────────────────────────────────────

String AgentRuntime::callLLM(const String& requestBody) {
    WiFiClientSecure client;
    client.setInsecure();  // 跳过SSL证书验证（开发阶段用，生产环境要加证书）

    HTTPClient http;
    http.begin(client, QWEN_API_URL);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", "Bearer " + String(QWEN_API_KEY));

    Serial.println("[Agent] 正在调用大模型API...");

    int httpCode = http.POST(requestBody);

    if (httpCode == 200) {
        String response = http.getString();
        http.end();
        return response;
    } else {
        Serial.printf("[Agent] API调用失败，HTTP状态码: %d\n", httpCode);
        http.end();
        return "";
    }
}

// ─── 解析工具调用指令 ──────────────────────────────────────────

bool AgentRuntime::parseToolCall(const String& response, String& toolName, String& toolArgs) {
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, response);

    if (error) {
        Serial.println("[Agent] JSON解析失败: " + String(error.c_str()));
        return false;
    }

    // 检查是否有tool_calls字段
    const char* finishReason = doc["choices"][0]["finish_reason"];

    if (String(finishReason) == "tool_calls") {
        // 大模型想要调用工具
        toolName = doc["choices"][0]["message"]["tool_calls"][0]["function"]["name"].as<String>();
        toolArgs = doc["choices"][0]["message"]["tool_calls"][0]["function"]["arguments"].as<String>();
        return true;
    }

    return false;  // 不需要调用工具，是直接回答
}

// ─── 主运行函数 ───────────────────────────────────────────────

String AgentRuntime::run(const String& userQuestion) {
    Serial.println("\n[Agent] 收到问题: " + userQuestion);

    // 第1步：把用户问题和工具定义发给大模型
    String requestBody = buildRequest(userQuestion);
    String response = callLLM(requestBody);

    if (response.isEmpty()) {
        return "抱歉，无法连接到AI服务，请检查网络和API Key。";
    }

    // 第2步：检查大模型是否要调用工具
    String toolName, toolArgs;
    if (parseToolCall(response, toolName, toolArgs)) {
        // 第3步：执行工具，获取硬件数据
        Serial.println("[Agent] 大模型请求调用工具: " + toolName);
        String toolResult = executeTool(toolName, toolArgs);
        Serial.println("[Agent] 工具执行结果: " + toolResult);

        // 第4步：把工具结果返回给大模型，让它生成最终回答
        String finalRequestBody = buildRequest(userQuestion, toolResult);
        String finalResponse = callLLM(finalRequestBody);

        // 第5步：提取最终文本回答
        DynamicJsonDocument doc(2048);
        deserializeJson(doc, finalResponse);
        return doc["choices"][0]["message"]["content"].as<String>();
    } else {
        // 大模型直接回答（不需要工具）
        DynamicJsonDocument doc(2048);
        deserializeJson(doc, response);
        return doc["choices"][0]["message"]["content"].as<String>();
    }
}
