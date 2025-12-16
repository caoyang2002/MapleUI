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
# C++标准配置
# ============================================================================
# 启用编译命令数据库（用于 clangd）
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 检查编译器支持
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang")
    message(STATUS "使用 Clang 编译器，版本: ${CMAKE_CXX_COMPILER_VERSION}")

    if(CMAKE_SYSTEM_NAME MATCHES "Darwin")
        # macOS 上的 Apple Clang
        add_compile_options(-std=c++20 -stdlib=libc++)
        add_link_options(-stdlib=libc++)
        # 添加特定警告抑制
        add_compile_options(-Wno-c++17-extensions)
    else()
        # 其他平台的 Clang
        add_compile_options(-std=c++20)
    endif()

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(STATUS "使用 GCC 编译器，版本: ${CMAKE_CXX_COMPILER_VERSION}")
    add_compile_options(-std=c++20)

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    message(STATUS "使用 MSVC 编译器")
    add_compile_options(/std:c++20)
endif()

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ============================================================================
# 添加第三方库
# ============================================================================
message("添加第三方库")
# 添加 logger 库
message("添加 logger 库")
add_subdirectory(third_party/logger)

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
        src/Infrastructure/Platform/MacOSRenderPlatform.mm
        src/Infrastructure/Services/MacOSNativeRenderService.mm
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
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)

# ============================================================================
# 链接 logger 库
# ============================================================================
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        logger
)

# ============================================================================
# 为目标显式设置编译选项
# ============================================================================
# 添加警告抑制选项
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang|GNU")
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wno-c++17-extensions
    )
endif()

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
        "-framework Foundation"
           "-framework AppKit"
           "-framework Cocoa"
           "-framework CoreGraphics"
           "-framework QuartzCore"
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
# Doxygen 文档
# ============================================================================
message(STATUS "查找  Doxygen...")
find_package(Doxygen)

if(DOXYGEN_FOUND)
    message(STATUS "找到 Doxygen")
    find_program(DOT_EXECUTABLE dot)

    if(DOT_EXECUTABLE)
        get_filename_component(DOT_PATH ${DOT_EXECUTABLE} DIRECTORY)
        set(DOXYGEN_HAVE_DOT "YES")
        set(DOXYGEN_CALL_GRAPH "YES")
        set(DOXYGEN_CALLER_GRAPH "YES")
        set(DOXYGEN_CLASS_DIAGRAMS "YES")
        message(STATUS "Graphviz dot 路径: ${DOT_PATH}")
    else()
        set(DOT_PATH "")
        set(DOXYGEN_HAVE_DOT "NO")
        set(DOXYGEN_CALL_GRAPH "NO")
        set(DOXYGEN_CALLER_GRAPH "NO")
        set(DOXYGEN_CLASS_DIAGRAMS "NO")
        message(STATUS "未找到 Graphviz dot，禁用图表生成")
    endif()

    set(DOXYGEN_INPUT_DIR "${PROJECT_SOURCE_DIR}/src")
    set(DOXYGEN_OUTPUT_DIR "${PROJECT_SOURCE_DIR}/docs")

    configure_file(
        "${PROJECT_SOURCE_DIR}/Doxyfile.in"
        "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile"
        @ONLY
    )

    add_custom_target(docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        COMMENT "生成 Doxygen 文档"
        VERBATIM
    )

    message(STATUS "Doxygen 文档目标已添加（运行 'make docs' 生成）")
    # 将文档生成作为默认构建目标的一部分
    add_custom_target(docs_always ALL DEPENDS docs)

    message(STATUS "Doxygen 文档目标已添加，将在每次构建时自动生成")
else()
    message(STATUS "Doxygen 未找到")
endif()

# ============================================================================
# 显示构建信息
# ============================================================================
message(STATUS "========================================")
message(STATUS "项目: ${PROJECT_NAME}")
message(STATUS "版本: ${PROJECT_VERSION}")
message(STATUS "C++标准: C++${CMAKE_CXX_STANDARD}")
message(STATUS "编译器: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "编译命令数据库: ${CMAKE_BINARY_DIR}/compile_commands.json")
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
