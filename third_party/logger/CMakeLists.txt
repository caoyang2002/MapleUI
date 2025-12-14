# ============================================================================
# Logger 库 CMakeLists.txt
# ============================================================================
cmake_minimum_required(VERSION 3.20)

message(STATUS "配置 Logger 库...")

project(logger
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "模块化日志系统库"
)

# C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================================================================
# 源文件
# ============================================================================
set(LOGGER_SOURCES
    log.cpp
)

set(LOGGER_HEADERS
    log.h
    logger.h
    log_level.h
    log_color.h
    log_formatter.h
    log_type_handler.h
    log_output.h
    log_macros.h
    include.h
)

# ============================================================================
# 创建静态库
# ============================================================================
add_library(logger STATIC ${LOGGER_SOURCES})

# ============================================================================
# 包含目录
# ============================================================================
target_include_directories(logger
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# ============================================================================
# 编译选项
# ============================================================================
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang")
    target_compile_options(logger PRIVATE
        -Wall
        -Wextra
        -Wno-c++17-extensions
    )
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(logger PRIVATE
        -Wall
        -Wextra
    )
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(logger PRIVATE
        /W4
        /utf-8
    )
endif()

# ============================================================================
# 线程库（Logger 需要线程支持）
# ============================================================================
find_package(Threads REQUIRED)
target_link_libraries(logger PUBLIC Threads::Threads)

# ============================================================================
# 安装规则（可选）
# ============================================================================
install(TARGETS logger
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

install(FILES ${LOGGER_HEADERS}
    DESTINATION include/logger
)

message(STATUS "Logger 库配置完成")