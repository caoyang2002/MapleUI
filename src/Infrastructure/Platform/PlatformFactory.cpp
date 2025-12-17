// src/Infrastructure/Platform/PlatformFactory.cpp
#include "PlatformFactory.h"

#ifdef __APPLE__
#include "MacOS/MacOSPlatformWindow.h"
#define CURRENT_PLATFORM PlatformType::MacOS
#elif defined(_WIN32) || defined(_WIN64)
#include "Windows/WindowsPlatformWindow.h"
#define CURRENT_PLATFORM PlatformType::Windows
#elif defined(__linux__)
#include "Linux/LinuxPlatformWindow.h"
#define CURRENT_PLATFORM PlatformType::Linux
#else
#error "Unsupported platform"
#endif

#include <iostream>

namespace MapleUI::Infrastructure::Platform {

    std::shared_ptr<Domain::Services::IPlatformWindow> PlatformFactory::createPlatformWindow(
        std::shared_ptr<Domain::Events::EventDispatcher> dispatcher,
        PlatformType type
    ) {
        if (type == PlatformType::Auto) {
            type = detectPlatform();
        }

        std::cout << "🎨 Creating platform window for: " << getPlatformName(type) << std::endl;

        switch (type) {
            #ifdef __APPLE__
            case PlatformType::MacOS:
            return std::make_shared<MacOSPlatformWindow>(dispatcher);
            #endif

            #ifdef _WIN32
            case PlatformType::Windows:
            return std::make_shared<WindowsPlatformWindow>(dispatcher);
            #endif

            #ifdef __linux__
            case PlatformType::Linux:
            return std::make_shared<LinuxPlatformWindow>(dispatcher);
            #endif

            default:
            std::cerr << "❌ Unsupported platform type" << std::endl;
            return nullptr;
        }
    }

    std::shared_ptr<Domain::Services::IEventLoop> PlatformFactory::createEventLoop(
        std::shared_ptr<Domain::Events::EventDispatcher> dispatcher,
        PlatformType type
    ) {
        // In our design, the platform window also implements the event loop
        return std::static_pointer_cast<Domain::Services::IEventLoop>(
            createPlatformWindow(dispatcher, type)
        );
    }

    PlatformType PlatformFactory::detectPlatform() {
        return CURRENT_PLATFORM;
    }

    std::string PlatformFactory::getPlatformName(PlatformType type) {
        switch (type) {
            case PlatformType::MacOS:
            return "macOS (AppKit/Cocoa)";
            case PlatformType::Windows:
            return "Windows (Win32 API)";
            case PlatformType::Linux:
            return "Linux (X11)";
            case PlatformType::Auto:
            return "Auto-detect";
            default:
            return "Unknown";
        }
    }

} // namespace MapleUI::Infrastructure::Platform
