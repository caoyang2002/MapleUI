//==========================================================
// 文件名: log_color.h
// 描述: ANSI 颜色代码定义
//==========================================================
#ifndef LOG_COLOR_H
#define LOG_COLOR_H

#include "log_level.h"

namespace LogColor {
    // ANSI 颜色代码
    constexpr const char* RESET   = "\033[0m";
    constexpr const char* BLACK   = "\033[30m";
    constexpr const char* RED     = "\033[31m";
    constexpr const char* GREEN   = "\033[32m";
    constexpr const char* YELLOW  = "\033[33m";
    constexpr const char* BLUE    = "\033[34m";
    constexpr const char* MAGENTA = "\033[35m";
    constexpr const char* CYAN    = "\033[36m";
    constexpr const char* WHITE   = "\033[37m";
    constexpr const char* BOLD    = "\033[1m";

    // 亮色
    constexpr const char* BRIGHT_RED     = "\033[91m";
    constexpr const char* BRIGHT_GREEN   = "\033[92m";
    constexpr const char* BRIGHT_YELLOW  = "\033[93m";
    constexpr const char* BRIGHT_BLUE    = "\033[94m";
    constexpr const char* BRIGHT_MAGENTA = "\033[95m";
    constexpr const char* BRIGHT_CYAN    = "\033[96m";

    /**
     * @brief 获取日志级别对应的颜色
     */
    inline const char* getLevelColor(LogLevel level) {
        switch (level) {
            case LogLevel::TRACE:   return CYAN;
            case LogLevel::DEBUG:   return BLUE;
            case LogLevel::INFO:    return GREEN;
            case LogLevel::WARNING: return YELLOW;
            case LogLevel::ERROR:   return RED;
            case LogLevel::FATAL:   return BRIGHT_RED;
            case LogLevel::SUCCESS: return GREEN;
            default:                return RESET;
        }
    }
}

#endif // LOG_COLOR_H