

// ============================================================================
// src/Infrastructure/Platform/PlatformFactory.cpp
// ============================================================================
#include "PlatformFactory.h"

#ifdef __APPLE__
#include "MacOS/MacOSRenderer.h"
#define CURRENT_PLATFORM PlatformType::MacOS
#elif defined(_WIN32) || defined(_WIN64)
#include "Windows/WindowsRenderer.h"
#define CURRENT_PLATFORM PlatformType::Windows
#elif defined(__linux__)
#include "Linux/LinuxRenderer.h"
#define CURRENT_PLATFORM PlatformType::Linux
#else
#error "Unsupported platform"
#endif

#include <iostream>

namespace MapleUI::Infrastructure::Platform {

std::shared_ptr<IPlatformRenderer> PlatformFactory::createRenderer(PlatformType type) {
    if (type == PlatformType::Auto) {
        type = detectPlatform();
    }

    std::cout << "Creating platform renderer for: " << getPlatformName(type) << std::endl;

    switch (type) {
        #ifdef __APPLE__
        case PlatformType::MacOS:
            return std::make_shared<MacOSRenderer>();
        #endif

        #ifdef _WIN32
        case PlatformType::Windows:
            return std::make_shared<WindowsRenderer>();
        #endif

        #ifdef __linux__
        case PlatformType::Linux:
            return std::make_shared<LinuxRenderer>();
        #endif

        default:
            std::cerr << "Unsupported platform type" << std::endl;
            return nullptr;
    }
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
