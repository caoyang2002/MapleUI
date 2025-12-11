#include "log.h"

// Logger::Logger() : m_logLevel(LogLevel::INFO), m_colorEnabled(true) {}

// Logger& Logger::getInstance() {
//     static Logger instance;
//     return instance;
// }

// void Logger::setLogLevel(LogLevel level) {
//     std::lock_guard<std::mutex> lock(m_mutex);
//     m_logLevel = level;
// }

// std::string Logger::levelToString(LogLevel level) {
//     switch (level) {
//     case LogLevel::TRACE: return "TRACE";
//     case LogLevel::DEBUG: return "DEBUG";
//     case LogLevel::INFO:  return "INFO";
//     case LogLevel::WARNING:  return "WARNING";
//     case LogLevel::ERROR: return "ERROR";
//     case LogLevel::FATAL: return "FATAL";
//     default: return "UNKNOWN";
//     }
// }

// std::string Logger::getTimestamp() {
//     auto now = std::chrono::system_clock::now();
//     std::time_t now_time = std::chrono::system_clock::to_time_t(now);
//     auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
//         now.time_since_epoch() % std::chrono::seconds(1)
//         );
//     std::tm tm = *std::localtime(&now_time);
//     std::stringstream ss;
//     ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
//        << "." << std::setw(3) << std::setfill('0') << ms.count();
//     return ss.str();
// }
