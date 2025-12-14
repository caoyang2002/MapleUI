//==========================================================
// 文件名: log_output.h
// 描述: 日志输出功能
//==========================================================
#ifndef LOG_OUTPUT_H
#define LOG_OUTPUT_H

#include <iostream>
#include <string>
#include "log_level.h"
#include "log_color.h"

/**
 * @brief 日志输出器类
 */
class LogOutput {
public:
    /**
     * @brief 输出日志消息
     * @param level 日志级别
     * @param message 日志消息
     * @param colorEnabled 是否启用颜色
     */
    static void output(LogLevel level, const std::string& message, bool colorEnabled) {
        try {
            if (level >= LogLevel::ERROR) {
                // 错误及以上级别输出到 stderr
                if (colorEnabled) {
                    std::cerr << LogColor::getLevelColor(level) << message
                              << LogColor::RESET << std::endl;
                } else {
                    std::cerr << message << std::endl;
                }
                std::cerr.flush();
            } else {
                // 其他级别输出到 stdout
                std::cout << message << std::endl;
            }
        } catch (...) {
            // 输出失败，尝试最基本的错误报告
            try {
                std::cerr << "[Logger] Failed to output log message" << std::endl;
            } catch (...) {
                // 连错误报告都失败了，放弃
            }
        }
    }

    /**
     * @brief 输出错误消息（不带颜色和格式）
     * @param message 错误消息
     */
    static void outputError(const std::string& message) {
        try {
            std::cerr << "[Logger] " << message << std::endl;
        } catch (...) {
            // 忽略
        }
    }
};

#endif // LOG_OUTPUT_H