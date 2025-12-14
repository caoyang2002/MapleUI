//==========================================================
// 文件名: log_formatter.h
// 描述: 日志格式化和参数处理
//==========================================================
#ifndef LOG_FORMATTER_H
#define LOG_FORMATTER_H

#include <sstream>
#include <iostream>
#include <string>
#include <type_traits>
#include <chrono>
#include <iomanip>
#include <thread>
#include "log_level.h"
#include "log_color.h"

/**
 * @brief 日志格式化器类
 */
class LogFormatter {
public:
    /**
     * @brief 将日志级别转换为字符串
     */
    static std::string levelToString(LogLevel level) {
        switch (level) {
            case LogLevel::TRACE:   return "TRACE";
            case LogLevel::DEBUG:   return "DEBUG";
            case LogLevel::INFO:    return "INFO";
            case LogLevel::WARNING: return "WARN";
            case LogLevel::ERROR:   return "ERROR";
            case LogLevel::FATAL:   return "FATAL";
            case LogLevel::SUCCESS: return "SUCCESS";
            default:                return "UNKNOWN";
        }
    }

    /**
     * @brief 获取当前时间戳
     */
    static std::string getTimestamp() {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      now.time_since_epoch()) % 1000;

        std::stringstream ss;
        ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
        ss << "." << std::setfill('0') << std::setw(3) << ms.count();
        return ss.str();
    }

    /**
     * @brief 获取线程ID的哈希值
     */
    static size_t getThreadId() {
        return std::hash<std::thread::id>{}(std::this_thread::get_id());
    }

    /**
     * @brief 格式化日志头部
     */
    static std::string formatHeader(LogLevel level, bool colorEnabled) {
        std::stringstream ss;
        std::string timestamp = getTimestamp();
        std::string levelStr = levelToString(level);
        size_t threadId = getThreadId();

        if (colorEnabled) {
            ss << "[" << timestamp << "] "
               << LogColor::getLevelColor(level) << "[" << levelStr << "]"
               << LogColor::RESET << " "
               << "[" << threadId << "] ";
        } else {
            ss << "[" << timestamp << "] "
               << "[" << levelStr << "] "
               << "[" << threadId << "] ";
        }

        return ss.str();
    }

    /**
     * @brief 回退日志输出（当主日志系统失败时使用）
     */
    static void fallbackLog(const char* message) noexcept {
        try {
            std::cerr << "[Logger-Fallback] " << message << std::endl;
            std::cerr.flush();
        } catch (...) {
            // 如果连这个都失败了，我们无能为力
        }
    }
};

#endif // LOG_FORMATTER_H