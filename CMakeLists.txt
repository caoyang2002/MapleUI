cmake_minimum_required(VERSION 3.20)

# ============================================================================
# 项目配置
# ============================================================================
project(MapleUI
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "C++ UI 库"
)

# ============================================================================
# C++标准和编译器设置
# ============================================================================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================================================================
# C++标准配置
# ============================================================================
# 首先检查编译器支持
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang")
    # Clang 编译器
    if(CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 10.0)
        set(CMAKE_CXX_STANDARD 20)
        set(CMAKE_CXX_STANDARD_REQUIRED ON)
        set(CMAKE_CXX_EXTENSIONS OFF)
        add_compile_options(-std=c++20 -stdlib=libc++)
        add_link_options(-stdlib=libc++)
        message(STATUS "使用 Clang，启用 C++20 标准")
    else()
        message(FATAL_ERROR "Clang 版本过低，需要 10.0 或更高版本以支持 C++20")
    endif()

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # GCC 编译器
    if(CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 10.0)
        set(CMAKE_CXX_STANDARD 20)
        set(CMAKE_CXX_STANDARD_REQUIRED ON)
        set(CMAKE_CXX_EXTENSIONS OFF)
        add_compile_options(-std=c++20)
        message(STATUS "使用 GCC，启用 C++20 标准")
    else()
        message(FATAL_ERROR "GCC 版本过低，需要 10.0 或更高版本以支持 C++20")
    endif()

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    # MSVC 编译器
    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    add_compile_options(/std:c++20)
    message(STATUS "使用 MSVC，启用 C++20 标准")
endif()

# 输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ============================================================================
# 源文件组织
# ============================================================================

# Domain层源文件
set(DOMAIN_SOURCES
    src/Domain/Entities/Window.cpp
)

# Application层源文件
set(APPLICATION_SOURCES
    src/Application/UseCases/CreateWindowUseCase.cpp
    src/Application/UseCases/ShowWindowUseCase.cpp
)

# Infrastructure层源文件
set(INFRASTRUCTURE_SOURCES
    src/Infrastructure/Platform/PlatformFactory.cpp
)

# 平台特定源文件
if(WIN32)
    message(STATUS "添加Windows平台实现")
    list(APPEND INFRASTRUCTURE_SOURCES
        src/Infrastructure/Platform/WindowsImpl.cpp
    )
elseif(APPLE)
    message(STATUS "添加macOS平台实现")
    list(APPEND INFRASTRUCTURE_SOURCES
        src/Infrastructure/Platform/MacOSImpl.cpp
    )
elseif(UNIX AND NOT APPLE)
    message(STATUS "添加Linux平台实现")
    list(APPEND INFRASTRUCTURE_SOURCES
        src/Infrastructure/Platform/LinuxImpl.cpp
    )
endif()

# Presentation层源文件
set(PRESENTATION_SOURCES
    src/Presentation/UIFacade.cpp
)

# ============================================================================
# 创建可执行文件
# ============================================================================
add_executable(${PROJECT_NAME}
    main.cpp
    ${DOMAIN_SOURCES}
    ${APPLICATION_SOURCES}
    ${INFRASTRUCTURE_SOURCES}
    ${PRESENTATION_SOURCES}
)

# ============================================================================
# 包含目录
# ============================================================================
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# ============================================================================
# 平台特定配置和链接库
# ============================================================================
if(WIN32)
    # Windows平台配置
    message(STATUS "配置Windows平台")

    target_compile_definitions(${PROJECT_NAME} PRIVATE
        _WIN32_WINNT=0x0601
        NOMINMAX
    )

    target_link_libraries(${PROJECT_NAME} PRIVATE
        gdi32
        user32
        kernel32
    )

elseif(APPLE)
    # macOS平台配置
    message(STATUS "配置macOS平台")

    # 查找必需的框架
    find_library(COCOA_LIBRARY Cocoa REQUIRED)
    find_library(COREGRAPHICS_LIBRARY CoreGraphics REQUIRED)

    if(NOT COCOA_LIBRARY)
        message(FATAL_ERROR "Cocoa框架未找到")
    endif()

    target_link_libraries(${PROJECT_NAME} PRIVATE
        ${COCOA_LIBRARY}
        ${COREGRAPHICS_LIBRARY}
        objc
    )

    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE FALSE
    )

elseif(UNIX AND NOT APPLE)
    # Linux平台配置
    message(STATUS "配置Linux平台")

    find_package(X11 REQUIRED)

    if(NOT X11_FOUND)
        message(FATAL_ERROR
            "X11库未找到。请安装:\n"
            "  Ubuntu/Debian: sudo apt-get install libx11-dev\n"
            "  Fedora/RHEL: sudo dnf install libX11-devel\n"
            "  Arch: sudo pacman -S libx11"
        )
    endif()

    target_include_directories(${PROJECT_NAME} PRIVATE
        ${X11_INCLUDE_DIR}
    )

    target_link_libraries(${PROJECT_NAME} PRIVATE
        ${X11_LIBRARIES}
    )

else()
    message(FATAL_ERROR "不支持的平台")
endif()

# ============================================================================
# 编译选项
# ============================================================================
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
        /W4
        /permissive-
        /Zc:__cplusplus
        /utf-8
    )

    target_compile_definitions(${PROJECT_NAME} PRIVATE
        _CRT_SECURE_NO_WARNINGS
    )

else()
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_compile_options(${PROJECT_NAME} PRIVATE
            -O3
            -DNDEBUG
        )
    endif()

    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(${PROJECT_NAME} PRIVATE
            -g
            -O0
        )
    endif()
endif()

# ============================================================================
# 构建类型
# ============================================================================
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    message(STATUS "未指定构建类型，默认使用: Release")
endif()

# ============================================================================
# 显示构建信息
# ============================================================================
message(STATUS "========================================")
message(STATUS "项目: ${PROJECT_NAME}")
message(STATUS "版本: ${PROJECT_VERSION}")
message(STATUS "C++标准: C++${CMAKE_CXX_STANDARD}")
message(STATUS "编译器: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "========================================")

# ============================================================================
# 打印使用说明
# ============================================================================
message(STATUS "")
message(STATUS "构建说明:")
message(STATUS "  mkdir build && cd build")
message(STATUS "  cmake ..")
message(STATUS "  cmake --build .")
message(STATUS "")
message(STATUS "运行程序:")
if(WIN32)
    message(STATUS "  .\\bin\\${PROJECT_NAME}.exe")
else()
    message(STATUS "  ./bin/${PROJECT_NAME}")
endif()
message(STATUS "")
