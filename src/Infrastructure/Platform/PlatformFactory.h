// src/Infrastructure/Platform/PlatformFactory.h
#pragma once
#include <memory>
#include "../../Domain/Services/IPlatformWindow.h"
#include "../../Domain/Services/IEventLoop.h"
#include "../../Domain/Events/EventDispatcher.h"

namespace MapleUI::Infrastructure::Platform {

enum class PlatformType {
    MacOS,
    Windows,
    Linux,
    Auto  // Automatically detect platform
};

class PlatformFactory {
public:
    // Create platform-specific window implementation
    static std::shared_ptr<Domain::Services::IPlatformWindow> createPlatformWindow(
        std::shared_ptr<Domain::Events::EventDispatcher> dispatcher,
        PlatformType type = PlatformType::Auto
    );

    // Create platform-specific event loop (same as platform window in current design)
    static std::shared_ptr<Domain::Services::IEventLoop> createEventLoop(
        std::shared_ptr<Domain::Events::EventDispatcher> dispatcher,
        PlatformType type = PlatformType::Auto
    );

    // Detect current platform
    static PlatformType detectPlatform();

    // Get platform name as string
    static std::string getPlatformName(PlatformType type);
};

} // namespace MapleUI::Infrastructure::Platform
