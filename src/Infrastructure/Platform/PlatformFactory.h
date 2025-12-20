

// ============================================================================
// src/Infrastructure/Platform/PlatformFactory.h
// ============================================================================
#pragma once
#include "IPlatformRenderer.h"
#include <memory>

namespace MapleUI::Infrastructure::Platform {

enum class PlatformType {
    MacOS,
    Windows,
    Linux,
    Auto
};

class PlatformFactory {
public:
    static std::shared_ptr<IPlatformRenderer> createRenderer(
        PlatformType type = PlatformType::Auto
    );

    static PlatformType detectPlatform();
    static std::string getPlatformName(PlatformType type);
};

} // namespace MapleUI::Infrastructure::Platform
