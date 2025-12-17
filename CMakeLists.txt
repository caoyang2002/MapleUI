cmake_minimum_required(VERSION 3.15)
project(MapleUI VERSION 1.0.0 LANGUAGES CXX OBJCXX)

# C++17 标准
set(CMAKE_CXX_STANDARD 20)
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

# 平台特定源文件
if(APPLE)
    set(PLATFORM_SOURCES
        src/Infrastructure/Platform/MacOS/MacOSPlatformWindow.mm
    )

    # macOS框架
    find_library(COCOA_FRAMEWORK Cocoa)
    find_library(FOUNDATION_FRAMEWORK Foundation)
    set(PLATFORM_LIBS ${COCOA_FRAMEWORK} ${FOUNDATION_FRAMEWORK})

elseif(WIN32)
    set(PLATFORM_SOURCES
        src/Infrastructure/Platform/Windows/WindowsPlatformWindow.cpp
    )
    set(PLATFORM_LIBS user32 gdi32)

elseif(UNIX)
    set(PLATFORM_SOURCES
        src/Infrastructure/Platform/Linux/LinuxPlatformWindow.cpp
    )
    # Linux 可能需要 X11 或 Wayland
    find_package(X11)
    if(X11_FOUND)
        set(PLATFORM_LIBS ${X11_LIBRARIES})
    endif()
endif()

# 第三方库
add_subdirectory(third_party/logger)

# 主可执行文件
add_executable(MapleUI
    main.cpp
    ${DOMAIN_SOURCES}
    ${INFRASTRUCTURE_SOURCES}
    ${APPLICATION_SOURCES}
    ${PRESENTATION_SOURCES}
    ${PLATFORM_SOURCES}
)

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

# 示例程序
# option(BUILD_EXAMPLES "Build example programs" ON)
# if(BUILD_EXAMPLES)
#     add_subdirectory(examples)
# endif()

# 测试
# option(BUILD_TESTS "Build tests" OFF)
# if(BUILD_TESTS)
#     enable_testing()
#     add_subdirectory(tests)
# endif()

# 安装规则
install(TARGETS MapleUI
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# 打印配置信息
message(STATUS "")
message(STATUS "MapleUI Configuration:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Build Examples: ${BUILD_EXAMPLES}")
message(STATUS "  Build Tests: ${BUILD_TESTS}")
message(STATUS "")
