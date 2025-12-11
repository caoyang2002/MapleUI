// ============================================================================
// src/Infrastructure/Platform/IWindowPlatform.h
// ============================================================================
#pragma once
#include "../../Domain/Entities/Window.h"
#include "../../Domain/Entities/WindowId.h"
#include "../../Domain/Common/Expected.h"
#include <memory>
#include <string>

namespace UILib::Infrastructure {

enum class PlatformError {
    InitializationFailed,
    CreationFailed,
    InvalidHandle,
    OperationFailed,
    NotSupported
};

struct PlatformErrorInfo {
    PlatformError error;
    std::string message;
};

// 平台特定的窗口句柄（类型擦除）
class PlatformWindowHandle {
public:
    virtual ~PlatformWindowHandle() = default;
};

// 窗口平台接口
class IWindowPlatform {
public:
    virtual ~IWindowPlatform() = default;

    // 创建平台窗口
    virtual Domain::Expected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>
    create_window(const Domain::Window& window) = 0;

    // 显示窗口
    virtual Domain::Expected<void, PlatformErrorInfo>
    show_window(PlatformWindowHandle& handle) = 0;

    // 隐藏窗口
    virtual Domain::Expected<void, PlatformErrorInfo>
    hide_window(PlatformWindowHandle& handle) = 0;

    // 关闭窗口
    virtual Domain::Expected<void, PlatformErrorInfo>
    close_window(PlatformWindowHandle& handle) = 0;

    // 调整大小
    virtual Domain::Expected<void, PlatformErrorInfo>
    resize_window(PlatformWindowHandle& handle, Domain::WindowSize size) = 0;

    // 移动窗口
    virtual Domain::Expected<void, PlatformErrorInfo>
    move_window(PlatformWindowHandle& handle, Domain::WindowPosition position) = 0;

    // 设置标题
    virtual Domain::Expected<void, PlatformErrorInfo>
    set_title(PlatformWindowHandle& handle, const Domain::WindowTitle& title) = 0;

    // 运行事件循环
    virtual void run_event_loop() = 0;

    // 处理单个事件（非阻塞）
    virtual bool process_events() = 0;
};

// 平台工厂
class PlatformFactory {
public:
    static std::unique_ptr<IWindowPlatform> create();
};

} // namespace UILib::Infrastructure
