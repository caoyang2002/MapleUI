# ============================================================================
# CMakeLists.txt - 配置 GUI 应用程序（无控制台窗口）
# ============================================================================

cmake_minimum_required(VERSION 3.15)
project(MapleUI VERSION 1.0.0 LANGUAGES CXX OBJCXX)

# C++17 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译选项
if(APPLE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fobjc-arc")
endif()

# 输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 源文件
set(DOMAIN_SOURCES
    src/Domain/Entities/Window.cpp
)

set(INFRASTRUCTURE_SOURCES
    src/Infrastructure/Repositories/WindowRepository.cpp
)

set(APPLICATION_SOURCES
    src/Application/UseCases/CreateWindowUseCase.cpp
    src/Application/UseCases/ShowWindowUseCase.cpp
    src/Application/UseCases/AddWidgetUseCase.cpp
    src/Application/UseCases/UpdateWidgetUseCase.cpp
)

set(PRESENTATION_SOURCES
    src/Presentation/UIFacade.cpp
)

# 平台工厂（所有平台共用）
set(PLATFORM_COMMON_SOURCES
    src/Infrastructure/Platform/PlatformFactory.cpp
)

# 平台特定源文件和配置
if(APPLE)
    set(PLATFORM_SOURCES
        ${PLATFORM_COMMON_SOURCES}
        src/Infrastructure/Platform/MacOS/MacOSPlatformWindow.mm
    )

    # macOS框架
    find_library(COCOA_FRAMEWORK Cocoa)
    find_library(FOUNDATION_FRAMEWORK Foundation)
    set(PLATFORM_LIBS ${COCOA_FRAMEWORK} ${FOUNDATION_FRAMEWORK})

    # 启用 Objective-C++ ARC
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fobjc-arc")

    # macOS 应用程序包配置
    set(MACOSX_BUNDLE_BUNDLE_NAME "MapleUI")
    set(MACOSX_BUNDLE_GUI_IDENTIFIER "com.mapleui.app")
    set(MACOSX_BUNDLE_BUNDLE_VERSION "1.0.0")
    set(MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0")
    set(MACOSX_BUNDLE_ICON_FILE "AppIcon")

elseif(WIN32)
    set(PLATFORM_SOURCES
        ${PLATFORM_COMMON_SOURCES}
        src/Infrastructure/Platform/Windows/WindowsPlatformWindow.cpp
    )
    set(PLATFORM_LIBS user32 gdi32 comctl32)

    # Windows 特定编译选项
    add_compile_definitions(UNICODE _UNICODE)

    # ⭐ 关键：Windows 子系统设置为 GUI（隐藏控制台）
    if(MSVC)
        # MSVC 编译器
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
    else()
        # MinGW 或其他编译器
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -mwindows")
    endif()

    # 添加 Windows 资源文件（可选：图标和版本信息）
    if(EXISTS "${CMAKE_SOURCE_DIR}/resources/windows/app.rc")
        set(WINDOWS_RESOURCES "${CMAKE_SOURCE_DIR}/resources/windows/app.rc")
    endif()

elseif(UNIX)
    set(PLATFORM_SOURCES
        ${PLATFORM_COMMON_SOURCES}
        src/Infrastructure/Platform/Linux/LinuxPlatformWindow.cpp
    )

    # Linux 需要 X11
    find_package(X11 REQUIRED)
    if(NOT X11_FOUND)
        message(FATAL_ERROR "X11 not found. Please install libx11-dev")
    endif()

    set(PLATFORM_LIBS ${X11_LIBRARIES})
    include_directories(${X11_INCLUDE_DIR})
endif()

# 第三方库
add_subdirectory(third_party/logger)

# ============================================================================
# 主可执行文件 - GUI 应用程序
# ============================================================================
if(APPLE)
    # macOS: 创建 .app 包
    add_executable(MapleUI MACOSX_BUNDLE
        main.cpp
        ${DOMAIN_SOURCES}
        ${INFRASTRUCTURE_SOURCES}
        ${APPLICATION_SOURCES}
        ${PRESENTATION_SOURCES}
        ${PLATFORM_SOURCES}
    )

    # 设置 Info.plist
    set_target_properties(MapleUI PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_SOURCE_DIR}/resources/macos/Info.plist.in"
    )

elseif(WIN32)
    # Windows: WIN32 应用程序（无控制台）
    add_executable(MapleUI WIN32
        main.cpp
        ${DOMAIN_SOURCES}
        ${INFRASTRUCTURE_SOURCES}
        ${APPLICATION_SOURCES}
        ${PRESENTATION_SOURCES}
        ${PLATFORM_SOURCES}
        ${WINDOWS_RESOURCES}
    )

else()
    # Linux: 普通可执行文件
    add_executable(MapleUI
        main.cpp
        ${DOMAIN_SOURCES}
        ${INFRASTRUCTURE_SOURCES}
        ${APPLICATION_SOURCES}
        ${PRESENTATION_SOURCES}
        ${PLATFORM_SOURCES}
    )
endif()

# 包含目录
target_include_directories(MapleUI PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/third_party/logger
)

# 链接库
target_link_libraries(MapleUI PRIVATE
    logger
    ${PLATFORM_LIBS}
)

# 编译定义
if(APPLE)
    target_compile_definitions(MapleUI PRIVATE MAPLEUI_PLATFORM_MACOS)
elseif(WIN32)
    target_compile_definitions(MapleUI PRIVATE MAPLEUI_PLATFORM_WINDOWS)
elseif(UNIX)
    target_compile_definitions(MapleUI PRIVATE MAPLEUI_PLATFORM_LINUX)
endif()

# ============================================================================
# 可选：创建带控制台的调试版本
# ============================================================================
option(BUILD_WITH_CONSOLE "Build with console window for debugging" OFF)

if(BUILD_WITH_CONSOLE AND WIN32)
    add_executable(MapleUI_Debug
        main.cpp
        ${DOMAIN_SOURCES}
        ${INFRASTRUCTURE_SOURCES}
        ${APPLICATION_SOURCES}
        ${PRESENTATION_SOURCES}
        ${PLATFORM_SOURCES}
    )

    target_include_directories(MapleUI_Debug PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/third_party/logger
    )

    target_link_libraries(MapleUI_Debug PRIVATE
        logger
        ${PLATFORM_LIBS}
    )

    target_compile_definitions(MapleUI_Debug PRIVATE MAPLEUI_PLATFORM_WINDOWS)

    message(STATUS "Building debug version with console: MapleUI_Debug.exe")
endif()

# 示例程序
option(BUILD_EXAMPLES "Build example programs" OFF)
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# 测试
option(BUILD_TESTS "Build tests" OFF)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ============================================================================
# 安装规则
# ============================================================================
if(APPLE)
    # macOS: 安装 .app 包
    install(TARGETS MapleUI
        BUNDLE DESTINATION Applications
    )
elseif(WIN32)
    # Windows: 安装到 Program Files
    install(TARGETS MapleUI
        RUNTIME DESTINATION bin
    )

    # 安装 DLL 依赖（如果有）
    # install(FILES ${CMAKE_BINARY_DIR}/bin/some.dll DESTINATION bin)
else()
    # Linux: 遵循 FHS 标准
    install(TARGETS MapleUI
        RUNTIME DESTINATION bin
    )

    # 安装桌面文件
    install(FILES resources/linux/mapleui.desktop
            DESTINATION share/applications)

    # 安装图标
    install(FILES resources/linux/mapleui.png
            DESTINATION share/icons/hicolor/256x256/apps)
endif()

# 打印配置信息
message(STATUS "")
message(STATUS "MapleUI Configuration:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Build Examples: ${BUILD_EXAMPLES}")
message(STATUS "  Build Tests: ${BUILD_TESTS}")
if(WIN32)
    message(STATUS "  GUI Mode: YES (No console window)")
    message(STATUS "  Debug Console Build: ${BUILD_WITH_CONSOLE}")
endif()
message(STATUS "")
