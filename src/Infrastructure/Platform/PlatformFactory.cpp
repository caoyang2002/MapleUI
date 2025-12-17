// // ============================================================================
// // src/Infrastructure/Platform/PlatformFactory.cpp
// // ============================================================================
// #include "IWindowPlatform.h"

// #ifdef _WIN32
//     #include "WindowsImpl.h"
// #elif __APPLE__
//     #include "MacOSImpl.h"
// #elif __linux__
//     #include "LinuxImpl.h"
// #endif

// namespace UILib::Infrastructure {

// std::unique_ptr<IWindowPlatform> PlatformFactory::create() {
// #ifdef _WIN32
//     return std::make_unique<WindowsPlatform>();
// #elif __APPLE__
//     return std::make_unique<MacOSPlatform>();
// #elif __linux__
//     return std::make_unique<LinuxPlatform>();
// #else
//     throw std::runtime_error("Unsupported platform");
// #endif
// }

// } // namespace UILib::Infrastructure
