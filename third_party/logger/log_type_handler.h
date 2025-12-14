//==========================================================
// 文件名: log_type_handler.h
// 描述: 不同类型参数的处理
//==========================================================
#ifndef LOG_TYPE_HANDLER_H
#define LOG_TYPE_HANDLER_H

#include <sstream>
#include <string>
#include <type_traits>
#include "log_formatter.h"

/**
 * @brief 日志类型处理器 - 处理各种类型的参数转换
 */
class LogTypeHandler {
public:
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

    /**
     * @brief 处理 std::string
     */
    static void appendArg(std::stringstream& ss, const std::string& arg) {
        ss << arg;
    }

    /**
     * @brief 处理 C 风格字符串
     */
    static void appendArg(std::stringstream& ss, const char* arg) {
        if (arg) {
            ss << arg;
        } else {
            ss << "(null)";
        }
    }

    /**
     * @brief 处理字符类型
     */
    static void appendArg(std::stringstream& ss, char arg) {
        ss << arg;
    }

    /**
     * @brief 处理布尔类型
     */
    static void appendArg(std::stringstream& ss, bool arg) {
        ss << (arg ? "true" : "false");
    }

    /**
     * @brief 处理指针类型
     */
    template<typename T>
    static void appendArg(std::stringstream& ss, T* arg) {
        if (arg) {
            ss << static_cast<const void*>(arg);
        } else {
            ss << "(nullptr)";
        }
    }

    /**
     * @brief 处理枚举类型
     */
    template<typename T>
    static typename std::enable_if<std::is_enum<T>::value>::type
    appendArg(std::stringstream& ss, T arg) {
        ss << static_cast<typename std::underlying_type<T>::type>(arg);
    }

    /**
     * @brief 处理其他类型的通用版本 - 使用 SFINAE 排除已特化的类型
     */
    template<typename T>
    static typename std::enable_if<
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
        !std::is_enum<T>::value
        >::type
    appendArg(std::stringstream& ss, const T& arg) {
        ss << arg;
    }

    /**
     * @brief 递归处理参数 - 基础情况（无参数）
     */
    static void appendArgs(std::stringstream& ss) {
        // 无参数时的处理
    }

    /**
     * @brief 递归处理参数 - 多个参数
     */
    template<typename T, typename... Args>
    static void appendArgs(std::stringstream& ss, const T& first, const Args&... rest) {
        try {
            appendArg(ss, first);

            if constexpr (sizeof...(rest) > 0) {
                ss << " ";
                appendArgs(ss, rest...);
            }
        } catch (const std::bad_alloc& e) {
            ss << "[MemoryError]";
            LogFormatter::fallbackLog("Memory allocation failed while formatting log arguments");
        } catch (const std::exception& e) {
            ss << "[FormatError:" << e.what() << "]";
        } catch (...) {
            ss << "[UnknownError]";
            LogFormatter::fallbackLog("Unknown error while formatting log arguments");
        }
    }
};

#endif // LOG_TYPE_HANDLER_H