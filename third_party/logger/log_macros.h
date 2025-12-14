//==========================================================
// 文件名: log_macros.h
// 描述: 日志宏定义
//==========================================================
#ifndef LOG_MACROS_H
#define LOG_MACROS_H

#include "logger.h"
#include <string>

// 简洁版日志宏
#define LOG_T(...) Logger::getInstance().trace(__VA_ARGS__)
#define LOG_D(...) Logger::getInstance().debug(__VA_ARGS__)
#define LOG_I(...) Logger::getInstance().info(__VA_ARGS__)
#define LOG_W(...) Logger::getInstance().warn(__VA_ARGS__)
#define LOG_E(...) Logger::getInstance().error(__VA_ARGS__)
#define LOG_F(...) Logger::getInstance().fatal(__VA_ARGS__)
#define LOG_S(...) Logger::getInstance().success(__VA_ARGS__)

// 带位置信息的日志宏（包含文件名和行号）
#define LOG_TRACE(...) \
    Logger::getInstance().trace("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)

#define LOG_DEBUG(...) \
    Logger::getInstance().debug("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)

#define LOG_INFO(...) \
    Logger::getInstance().info("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)

#define LOG_WARN(...) \
    Logger::getInstance().warn("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)

#define LOG_ERROR(...) \
    Logger::getInstance().error("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)

#define LOG_FATAL(...) \
    Logger::getInstance().fatal("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)

#define LOG_SUCCESS(...) \
    Logger::getInstance().success("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)

#endif // LOG_MACROS_H