//==========================================================
// 文件名: log.h
// 作者: simons
// 邮箱: reggiesimons2cy@gmail.com
// 描述: 日志系统统一入口头文件
//==========================================================
#ifndef LOG_H
#define LOG_H

// 包含所有必要的日志系统组件
#include "log_level.h"
#include "log_color.h"
#include "log_formatter.h"
#include "log_type_handler.h"
#include "log_output.h"
#include "logger.h"
#include "log_macros.h"

/**
 * 日志系统模块化结构说明:
 * 
 * log_level.h       - 日志级别枚举定义
 * log_color.h       - ANSI 颜色代码定义
 * log_formatter.h   - 日志格式化（时间戳、线程ID、日志头部）
 * log_type_handler.h - 不同类型参数的处理和转换
 * log_output.h      - 日志输出功能（stdout/stderr）
 * logger.h          - 日志核心类（单例模式）
 * log_macros.h      - 日志宏定义
 * log.h             - 统一包含所有组件（本文件）
 * 
 * 使用方法:
 * #include "log.h"
 * 
 * LOG_I("这是一条信息日志");
 * LOG_E("错误:", errorCode);
 * LOG_DEBUG("带位置信息的日志");  // 包含文件名和行号
 */

#endif // LOG_H