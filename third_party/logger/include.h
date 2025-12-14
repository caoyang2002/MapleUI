//==========================================================
// 文件名: include.h
// 描述: Logger 库的便捷包含头文件
//       用户只需 #include "logger/include.h" 即可使用所有功能
//==========================================================
#ifndef LOGGER_INCLUDE_H
#define LOGGER_INCLUDE_H

// 包含完整的日志系统
#include "log.h"

/**
 * 使用说明：
 * 
 * 1. 在你的代码中包含此头文件：
 *    #include "logger/include.h"
 * 
 * 2. 使用日志宏：
 *    LOG_I("信息日志");
 *    LOG_E("错误日志");
 *    LOG_D("调试信息:", value);
 * 
 * 3. 配置日志系统：
 *    Logger::getInstance().setLogLevel(LogLevel::WARNING);
 *    Logger::getInstance().setColorEnabled(false);
 */

#endif // LOGGER_INCLUDE_H