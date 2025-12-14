//==========================================================
// 文件名: logger.h
// 描述: 日志系统核心类
//==========================================================
#ifndef LOGGER_H
#define LOGGER_H

#include <mutex>
#include <sstream>
#include "log_level.h"
#include "log_formatter.h"
#include "log_type_handler.h"
#include "log_output.h"

/**
 * @brief 日志系统核心类（单例模式）
 */
class Logger {
public:
    // 单例模式
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    // 禁止拷贝和移动
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

    /**
     * @brief 设置日志级别
     */
    void setLogLevel(LogLevel level) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_logLevel = level;
    }

    /**
     * @brief 设置是否启用颜色输出（默认启用）
     */
    void setColorEnabled(bool enabled) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_colorEnabled = enabled;
    }

    /**
     * @brief 获取当前日志级别
     */
    LogLevel getLogLevel() const {
        return m_logLevel;
    }

    // 日志输出函数 - 支持可变参数
    template<typename... Args>
    void trace(const Args&... args) {
        log(LogLevel::TRACE, args...);
    }

    template<typename... Args>
    void debug(const Args&... args) {
        log(LogLevel::DEBUG, args...);
    }

    template<typename... Args>
    void info(const Args&... args) {
        log(LogLevel::INFO, args...);
    }

    template<typename... Args>
    void warn(const Args&... args) {
        log(LogLevel::WARNING, args...);
    }

    template<typename... Args>
    void error(const Args&... args) {
        log(LogLevel::ERROR, args...);
    }

    template<typename... Args>
    void fatal(const Args&... args) {
        log(LogLevel::FATAL, args...);
    }

    template<typename... Args>
    void success(const Args&... args) {
        log(LogLevel::SUCCESS, args...);
    }

private:
    Logger() : m_logLevel(LogLevel::DEBUG), m_colorEnabled(true) {}
    ~Logger() = default;

    /**
     * @brief 核心日志函数
     */
    template<typename... Args>
    void log(LogLevel level, const Args&... args) {
        // 早期检查，避免不必要的处理
        if (level < m_logLevel) {
            return;
        }

        std::string logMessage;

        try {
            std::stringstream ss;
            
            // 在锁内构建完整的日志消息
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                
                // 1. 构建日志头部
                ss << LogFormatter::formatHeader(level, m_colorEnabled);
                
                // 2. 处理可变参数
                LogTypeHandler::appendArgs(ss, args...);
            }
            
            logMessage = ss.str();

        } catch (const std::bad_alloc& e) {
            LogOutput::outputError("Memory allocation failed");
            return;
        } catch (const std::exception& e) {
            LogOutput::outputError(std::string("Exception building log: ") + e.what());
            return;
        } catch (...) {
            LogOutput::outputError("Unknown exception building log");
            return;
        }

        // 3. 输出日志
        LogOutput::output(level, logMessage, m_colorEnabled);
    }

    // 成员变量
    LogLevel m_logLevel;
    mutable std::mutex m_mutex;
    bool m_colorEnabled;
};

#endif // LOGGER_H