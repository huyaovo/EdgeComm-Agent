#!/bin/bash
# EdgeComm-Agent 项目初始化脚本
# 用于快速设置开发环境

set -e

echo "============================================"
echo " EdgeComm-Agent 项目初始化"
echo "============================================"

# 检查 Python
echo ""
echo "[1/3] 检查 Python 环境..."
if command -v python3 &> /dev/null; then
    echo "  Python 版本: $(python3 --version)"
elif command -v python &> /dev/null; then
    echo "  Python 版本: $(python --version)"
else
    echo "  错误: 未找到 Python，请先安装 Python 3.11+"
    echo "  下载地址: https://www.python.org/downloads/"
    exit 1
fi

# 安装 Python 依赖
echo ""
echo "[2/3] 安装 Python 依赖..."
pip install -r cloud/requirements.txt
echo "  依赖安装完成"

# 复制配置文件模板
echo ""
echo "[3/3] 复制配置文件..."
if [ ! -f config/config.h ]; then
    cp config/config.example.h config/config.h
    echo "  已创建 config/config.h，请编辑填入你的配置信息"
    echo "  ⚠️ 必须修改以下三项："
    echo "    - WIFI_SSID: 你的WiFi名称"
    echo "    - WIFI_PASSWORD: 你的WiFi密码"
    echo "    - QWEN_API_KEY: 你的通义千问API Key"
else
    echo "  config/config.h 已存在，跳过"
fi

echo ""
echo "============================================"
echo " 初始化完成！"
echo ""
echo " 下一步："
echo " 1. 编辑 config/config.h 填入配置"
echo " 2. 用 Arduino IDE 打开 firmware/EdgeComm-Agent/"
echo " 3. 选择 ESP32S3 Dev Module，烧录固件"
echo " 4. 运行 python cloud/remote_control.py"
echo "============================================"
