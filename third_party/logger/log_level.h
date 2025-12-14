//==========================================================
// 文件名: log_level.h
// 描述: 日志级别枚举定义
//==========================================================
#ifndef LOG_LEVEL_H
#define LOG_LEVEL_H

/**
 * @brief 日志等级枚举
 */
enum class LogLevel {
    TRACE,
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    FATAL,
    SUCCESS
};

#endif // LOG_LEVEL_H