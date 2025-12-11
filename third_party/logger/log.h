//==========================================================
// 文件名: log.h
// 作者: simons
// 邮箱: reggiesimons2cy@gmail.com
// 创建时间: Thu Dec 11 13:19:42 2025
//==========================================================
#ifndef LOGGER_H
#define LOGGER_H

#include <sstream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <ctime>
#include <type_traits>
#include <mutex>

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

/**
 * @brief 日志类
 * @class Logger
 *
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

    // 设置日志级别
    void setLogLevel(LogLevel level) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_logLevel = level;
    }

    // 设置是否启用颜色输出（默认启用）
    void setColorEnabled(bool enabled) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_colorEnabled = enabled;
    }

    // 获取当前日志级别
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
    void success(const Args&... args){
         log(LogLevel::SUCCESS, args...);
    }



private:
    Logger() : m_logLevel(LogLevel::DEBUG), m_colorEnabled(true) {}
    ~Logger() = default;

    // 安全执行包装函数 - 捕获所有异常
    template<typename Func>
    void safeExecute(Func&& func, const char* operation = "log operation") {
        try {
            func();
        } catch (const std::bad_alloc& e) {
            // 内存分配失败
            std::cerr << "[Logger] Memory allocation failed during "
                      << operation << ": " << e.what() << std::endl;
        } catch (const std::exception& e) {
            // 标准异常
            std::cerr << "[Logger] Exception during "
                      << operation << ": " << e.what() << std::endl;
        } catch (...) {
            // 未知异常
            std::cerr << "[Logger] Unknown exception during "
                      << operation << std::endl;
        }
    }
    static void fallbackLog(const char* message) noexcept {
        try {
            std::cerr << "[Logger-Fallback] " << message << std::endl;
            std::cerr.flush();
        } catch (...) {
            // 如果连这个都失败了，我们无能为力
        }
    }


    // ANSI 颜色代码
    struct Color {
        static constexpr const char* RESET   = "\033[0m";
        static constexpr const char* BLACK   = "\033[30m";
        static constexpr const char* RED     = "\033[31m";
        static constexpr const char* GREEN   = "\033[32m";
        static constexpr const char* YELLOW  = "\033[33m";
        static constexpr const char* BLUE    = "\033[34m";
        static constexpr const char* MAGENTA = "\033[35m";
        static constexpr const char* CYAN    = "\033[36m";
        static constexpr const char* WHITE   = "\033[37m";
        static constexpr const char* BOLD    = "\033[1m";

        // 亮色
        static constexpr const char* BRIGHT_RED    = "\033[91m";
        static constexpr const char* BRIGHT_GREEN  = "\033[92m";
        static constexpr const char* BRIGHT_YELLOW = "\033[93m";
        static constexpr const char* BRIGHT_BLUE   = "\033[94m";
        static constexpr const char* BRIGHT_MAGENTA= "\033[95m";
        static constexpr const char* BRIGHT_CYAN   = "\033[96m";
    };

    // 获取日志级别对应的颜色
    const char* getLevelColor(LogLevel level) {
        switch (level) {
        case LogLevel::TRACE:   return Color::CYAN;
        case LogLevel::DEBUG:   return Color::BLUE;
        case LogLevel::INFO:    return Color::GREEN;
        case LogLevel::WARNING: return Color::YELLOW;
        case LogLevel::ERROR:   return Color::RED;
        case LogLevel::FATAL:   return Color::BRIGHT_RED;
        case LogLevel::SUCCESS:	return Color::GREEN;
        default:                return Color::RESET;

        }
    }

    // 核心日志函数
    template<typename... Args>
    void log(LogLevel level, const Args&... args) {
        // 早期检查，避免不必要的处理
        if (level < m_logLevel) {
            return;
        }

        // 使用局部变量避免锁内的长时间操作
        std::string timestamp;
        std::string levelStr;
        std::string logMessage;

        try {
            // 1. 获取时间戳（可能失败）
            timestamp = getTimestamp();
        } catch (...) {
            timestamp = "Unknown-Time";
        }

        try {
            // 2. 转换日志级别（通常不会失败，但为了完整性）
            levelStr = levelToString(level);
        } catch (...) {
            levelStr = "UNKNOWN";
        }

        try {
            // 3. 构建日志内容
            std::stringstream ss;

            std::lock_guard<std::mutex> lock(m_mutex);

            // 构建日志头部
            if (m_colorEnabled) {
                ss << "[" << timestamp << "] "
                   << getLevelColor(level) << "[" << levelStr << "]"
                   << Color::RESET << " "
                   << "[" << std::hash<std::thread::id>{}(std::this_thread::get_id()) << "] ";
            } else {
                ss << "[" << timestamp << "] "
                   << "[" << levelStr << "] "
                   << "[" << std::hash<std::thread::id>{}(std::this_thread::get_id()) << "] ";
            }

            // 处理可变参数 - 已经有异常处理
            appendArgs(ss, args...);

            logMessage = ss.str();

        } catch (const std::bad_alloc& e) {
            // 内存不足，尝试输出简化的错误信息
            std::cerr << "[Logger] Memory allocation failed" << std::endl;
            return;
        } catch (const std::exception& e) {
            std::cerr << "[Logger] Exception building log: " << e.what() << std::endl;
            return;
        } catch (...) {
            std::cerr << "[Logger] Unknown exception building log" << std::endl;
            return;
        }

        // 4. 输出日志（最后一步，独立的异常处理）
        try {
            if (level >= LogLevel::ERROR) {
                if (m_colorEnabled) {
                    std::cerr << getLevelColor(level) << logMessage
                              << Color::RESET << std::endl;
                } else {
                    std::cerr << logMessage << std::endl;
                }
                std::cerr.flush();
            } else {
                std::cout << logMessage << std::endl;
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

    // 类型检查辅助模板
    template<typename T>
    struct is_qstring : std::false_type {};

    template<typename T>
    struct is_qrect : std::false_type {};

    template<typename T>
    struct is_qpoint : std::false_type {};

    template<typename T>
    struct is_qsize : std::false_type {};

    template<typename T>
    struct is_qrectf : std::false_type {};

    template<typename T>
    struct is_qpointf : std::false_type {};

    template<typename T>
    struct is_qsizef : std::false_type {};

    template<typename T>
    struct is_qcolor : std::false_type {};

    template<typename T>
    struct is_qdatetime : std::false_type {};

    template<typename T>
    struct is_qvariant : std::false_type {};


    // 处理std::string
    void appendArg(std::stringstream& ss, const std::string& arg) {
        ss << arg;
    }

    // 处理C风格字符串
    void appendArg(std::stringstream& ss, const char* arg) {
        if (arg) {
            ss << arg;
        } else {
            ss << "(null)";
        }
    }

    // 处理字符类型
    void appendArg(std::stringstream& ss, char arg) {
        ss << arg;
    }

    // 处理布尔类型
    void appendArg(std::stringstream& ss, bool arg) {
        ss << (arg ? "true" : "false");
    }

    // 处理指针类型
    template<typename T>
    void appendArg(std::stringstream& ss, T* arg) {
        if (arg) {
            ss << static_cast<const void*>(arg);
        } else {
            ss << "(nullptr)";
        }
    }

    // 处理枚举类型
    template<typename T>
    typename std::enable_if<std::is_enum<T>::value>::type
    appendArg(std::stringstream& ss, T arg) {
        ss << static_cast<typename std::underlying_type<T>::type>(arg);
    }

    // 处理其他类型的通用版本 - 使用SFINAE排除已特化的类型
    template<typename T>
    typename std::enable_if<
        !is_qstring<T>::value &&
        !is_qrect<T>::value &&
        !is_qpoint<T>::value &&
        !is_qsize<T>::value &&
        !is_qrectf<T>::value &&
        !is_qpointf<T>::value &&
        !is_qsizef<T>::value &&
        !is_qcolor<T>::value &&
        !is_qdatetime<T>::value &&
        !is_qvariant<T>::value &&
        !std::is_pointer<T>::value &&
        !std::is_same<T, std::string>::value &&
        !std::is_same<T, char>::value &&
        !std::is_same<T, const char*>::value &&
        !std::is_same<T, bool>::value &&
        !std::is_enum<T>::value  // 排除枚举类型
        >::type
    appendArg(std::stringstream& ss, const T& arg) {
        ss << arg;
    }

    // 递归处理参数 - 基础情况
    void appendArgs(std::stringstream& ss) {
        // 无参数时的处理
    }

    // 递归处理参数 - 多个参数
    template<typename T, typename... Args>
    void appendArgs(std::stringstream& ss, const T& first, const Args&... rest) {
        try {
            appendArg(ss, first);

            if constexpr (sizeof...(rest) > 0) {
                ss << " ";
                appendArgs(ss, rest...);
            }
        } catch (const std::bad_alloc& e) {
            ss << "[MemoryError]";
            fallbackLog("Memory allocation failed while formatting log arguments");
        } catch (const std::exception& e) {
            ss << "[FormatError:" << e.what() << "]";
        } catch (...) {
            ss << "[UnknownError]";
            fallbackLog("Unknown error while formatting log arguments");
        }
    }

    // 辅助函数：日志级别转字符串
    std::string levelToString(LogLevel level) {
        switch (level) {
        case LogLevel::TRACE:   return "TRACE";
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARN";
        case LogLevel::ERROR:   return "ERROR";
        case LogLevel::FATAL:   return "FATAL";
        case LogLevel::SUCCESS:	return "SUCCESS";
        default:                return "UNKNOWN";
        }
    }

    // 辅助函数：获取当前时间戳
    std::string getTimestamp() {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      now.time_since_epoch()) % 1000;

        std::stringstream ss;
        ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
        ss << "." << std::setfill('0') << std::setw(3) << ms.count();
        return ss.str();
    }

    // 成员变量
    LogLevel m_logLevel;
    mutable std::mutex m_mutex;
    bool m_colorEnabled;
};

// 更安全的日志宏定义
#define LOG_T(...) Logger::getInstance().trace(__VA_ARGS__)
#define LOG_D(...) Logger::getInstance().debug(__VA_ARGS__)
#define LOG_I(...) Logger::getInstance().info(__VA_ARGS__)
#define LOG_W(...) Logger::getInstance().warn(__VA_ARGS__)
#define LOG_E(...) Logger::getInstance().error(__VA_ARGS__)
#define LOG_F(...) Logger::getInstance().fatal(__VA_ARGS__)
#define LOG_S(...) Logger::getInstance().success(__VA_ARGS__)

// 带位置信息的日志宏（可选）
#define LOG_TRACE(...) Logger::getInstance().trace("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)
#define LOG_DEBUG(...) Logger::getInstance().debug("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)
#define LOG_INFO(...) Logger::getInstance().info("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)
#define LOG_WARN(...) Logger::getInstance().warn("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)
#define LOG_ERROR(...) Logger::getInstance().error("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)
#define LOG_FATAL(...) Logger::getInstance().fatal("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)
#define LOG_SUCCESS(...) Logger::getInstance().success("[" + std::string(__FILE__) + ":" + std::to_string(__LINE__) + "]", __VA_ARGS__)
#endif // LOGGER_H
