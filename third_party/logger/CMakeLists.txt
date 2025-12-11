# ============================================================================
# src/utils/CMakeLists.txt - Utils 库
# ============================================================================

# ============================================================================
# 1. 核心工具库（不依赖 GUI）
# ============================================================================

set(UTILS_CORE_HEADERS
        logger.h
)

set(UTILS_CORE_SOURCES
        logger.cpp
)

add_library(focuscut_utils_core STATIC
        ${UTILS_CORE_SOURCES}
        ${UTILS_CORE_HEADERS}
        debug_helpers.h debug_helpers.cpp
)

# 设置库别名
add_library(Noducte::UtilsCore ALIAS focuscut_utils_core)

# 设置输出名称
set_target_properties(focuscut_utils_core PROPERTIES
        OUTPUT_NAME "focusedit_utils_core"
        DEBUG_POSTFIX "d"
)

# 包含目录
target_include_directories(focuscut_utils_core
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include/focusedit>
)

# 链接 Qt 依赖（仅核心模块）
target_link_libraries(focuscut_utils_core
        PUBLIC
        Qt6::Gui
        Qt6::Core

)

# 编译选项
target_compile_features(focuscut_utils_core PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(focuscut_utils_core PRIVATE /W4)
else()
    target_compile_options(focuscut_utils_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

message(STATUS "Utils Core: 仅依赖 Qt6::Core（无 GUI）")

# ============================================================================
# 2. GUI 工具库（依赖 Widgets）
# ============================================================================

set(UTILS_GUI_HEADERS
        svg_utils.h
        # style_utils.h
)

set(UTILS_GUI_SOURCES
        svg_utils.cpp
        # style_utils.cpp
)

add_library(focuscut_utils_gui STATIC
        ${UTILS_GUI_SOURCES}
        ${UTILS_GUI_HEADERS}
)

# 设置库别名
add_library(Noducte::UtilsGui ALIAS focuscut_utils_gui)

# 设置输出名称
set_target_properties(focuscut_utils_gui PROPERTIES
        OUTPUT_NAME "focusedit_utils_gui"
        DEBUG_POSTFIX "d"
        AUTOMOC ON  # 如果使用 Q_OBJECT 宏
)

# 包含目录
target_include_directories(focuscut_utils_gui
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include/focusedit>
)

# 链接 Qt 依赖（包含 GUI 模块）
target_link_libraries(focuscut_utils_gui
        PUBLIC
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets  # 添加 Widgets 以支持 QStyle
        Qt6::Svg
        Qt6::Xml
        focuscut_utils_core  # 依赖核心库
)

# 编译选项
target_compile_features(focuscut_utils_gui PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(focuscut_utils_gui PRIVATE /W4)
else()
    target_compile_options(focuscut_utils_gui PRIVATE -Wall -Wextra -Wpedantic)
endif()

message(STATUS "Utils GUI: 依赖 Qt6::Widgets + Qt6::Svg（包含 GUI）")

# ============================================================================
# 3. 便捷别名库（可选，方便同时使用两者）
# ============================================================================

add_library(focuscut_utils INTERFACE)
add_library(Noducte::Utils ALIAS focuscut_utils)

target_link_libraries(focuscut_utils
        INTERFACE
        focuscut_utils_core
        focuscut_utils_gui
)

message(STATUS "Utils: 创建统一接口库（同时包含 Core 和 GUI）")

# ============================================================================
# 4. 安装规则
# ============================================================================

include(GNUInstallDirs)

# 安装核心库
install(TARGETS focuscut_utils_core
        EXPORT NoducteUtilsTargets
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# 安装 GUI 库
install(TARGETS focuscut_utils_gui
        EXPORT NoducteUtilsTargets
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# 安装接口库
install(TARGETS focuscut_utils
        EXPORT NoducteUtilsTargets
)

# 安装头文件
install(FILES ${UTILS_CORE_HEADERS}
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/focusedit/utils
)

install(FILES ${UTILS_GUI_HEADERS}
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/focusedit/utils
)

# 导出配置
install(EXPORT NoducteUtilsTargets
        FILE NoducteUtilsTargets.cmake
        NAMESPACE Noducte::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/NoducteUtils
)

# 生成配置文件
include(CMakePackageConfigHelpers)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/NoducteUtilsConfig.cmake"
        "# NoducteUtils CMake 配置文件
        include(CMakeFindDependencyMacro)

        # 核心库依赖
        find_dependency(Qt6 COMPONENTS Core)

        # GUI 库额外依赖
        find_dependency(Qt6 COMPONENTS Gui Widgets Svg)

        include(\"\${CMAKE_CURRENT_LIST_DIR}/NoducteUtilsTargets.cmake\")
        ")

write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/NoducteUtilsConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
)

install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/NoducteUtilsConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/NoducteUtilsConfigVersion.cmake"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/NoducteUtils
)

# ============================================================================
# 5. 打印配置信息
# ============================================================================

message(STATUS "")
message(STATUS "============================================")
message(STATUS "Utils 库配置完成:")
message(STATUS "  - focuscut_utils_core: 核心功能（无 GUI）")
message(STATUS "  - focuscut_utils_gui:  GUI 功能（含 Widgets）")
message(STATUS "  - focuscut_utils:      统一接口（推荐使用）")
message(STATUS "============================================")
message(STATUS "")
