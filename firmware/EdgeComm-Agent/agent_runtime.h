/*
 * agent_runtime.h - Agent运行时
 *
 * 实现了Tool Calling的完整流程：
 * 1. 定义工具清单（告诉AI有哪些工具可用）
 * 2. 发送请求给大模型
 * 3. 解析大模型的工具调用指令
 * 4. 执行对应的硬件操作
 * 5. 把结果返回给大模型得到最终答案
 */

#ifndef AGENT_RUNTIME_H
#define AGENT_RUNTIME_H

#include <Arduino.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>  // 需要安装这个库！
#include "hal_sensors.h"

/*
 * ⚠️ 配置说明：
 * 将下面的 API Key 替换为你的通义千问 API Key（从阿里云百炼平台获取）。
 * 也可以将配置统一放在 config/config.h 中。
 */
#ifndef QWEN_API_KEY
#define QWEN_API_KEY "sk-your-api-key-here"
#endif

#define QWEN_API_URL "https://dashscope.aliyuncs.com/compatible-mode/v1/chat/completions"
#define QWEN_MODEL "qwen-turbo"

// Agent运行时类
class AgentRuntime {
public:
    // 核心函数：接收用户问题，执行Tool Calling，返回最终答案
    String run(const String& userQuestion);

private:
    // 构建发送给大模型的请求（包含工具定义）
    String buildRequest(const String& userQuestion, const String& toolResult = "");

    // 发送HTTP请求给大模型API
    String callLLM(const String& requestBody);

    // 解析大模型回复，判断是否需要调用工具
    bool parseToolCall(const String& response, String& toolName, String& toolArgs);

    // 执行工具，返回结果
    String executeTool(const String& toolName, const String& toolArgs);
};

#endif // AGENT_RUNTIME_H
