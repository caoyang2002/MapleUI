# CMakeLists.txt - MapleUI 2.0 DDD Architecture (Fixed)
cmake_minimum_required(VERSION 3.20)
project(MapleUI VERSION 2.0.0 LANGUAGES CXX)

# ============================================================================
# C++20 Standard
# ============================================================================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================================================================
# Compiler Options
# ============================================================================
if(MSVC)
    add_compile_options(/W4 /utf-8)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ============================================================================
# Platform Detection
# ============================================================================
if(APPLE)
    set(MAPLEUI_PLATFORM "macOS")
    enable_language(OBJCXX)
    set(CMAKE_OBJCXX_STANDARD 20)
elseif(WIN32)
    set(MAPLEUI_PLATFORM "Windows")
elseif(UNIX)
    set(MAPLEUI_PLATFORM "Linux")
endif()

message(STATUS "Building MapleUI 2.0 for platform: ${MAPLEUI_PLATFORM}")

# ============================================================================
# Domain Layer (Core Business Logic)
# ============================================================================
set(DOMAIN_SOURCES
    src/Domain/Entities/Window.cpp
    src/Domain/Entities/Widget.cpp
    src/Domain/Aggregates/UITreeAggregate.cpp
)

add_library(MapleUI_Domain STATIC ${DOMAIN_SOURCES})

target_include_directories(MapleUI_Domain PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# ============================================================================
# Application Layer (Use Cases & Services)
# ============================================================================
set(APPLICATION_SOURCES
    src/Application/UseCases/CreateWindowUseCase.cpp
    src/Application/UseCases/AddWidgetUseCase.cpp
    src/Application/Services/UIApplicationService.cpp
)

add_library(MapleUI_Application STATIC ${APPLICATION_SOURCES})

target_link_libraries(MapleUI_Application PUBLIC
    MapleUI_Domain
)

target_include_directories(MapleUI_Application PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# ============================================================================
# Infrastructure Layer (Platform Specific)
# ============================================================================
set(INFRASTRUCTURE_SOURCES
    src/Infrastructure/Repositories/InMemoryWindowRepository.cpp
    src/Infrastructure/Platform/PlatformFactory.cpp
)

# macOS Platform
if(APPLE)
    list(APPEND INFRASTRUCTURE_SOURCES
        src/Infrastructure/Platform/MacOS/MacOSRenderer.mm
    )

    find_library(COCOA_LIBRARY Cocoa REQUIRED)
    find_library(APPKIT_LIBRARY AppKit REQUIRED)

    set(PLATFORM_LIBS ${COCOA_LIBRARY} ${APPKIT_LIBRARY})

    set_source_files_properties(
        src/Infrastructure/Platform/MacOS/MacOSRenderer.mm
        PROPERTIES COMPILE_FLAGS "-fobjc-arc"
    )
endif()

# Windows Platform
if(WIN32)
    list(APPEND INFRASTRUCTURE_SOURCES
        src/Infrastructure/Platform/Windows/WindowsRenderer.cpp
    )

    set(PLATFORM_LIBS user32 gdi32 comctl32)
endif()

# Linux Platform
if(UNIX AND NOT APPLE)
    find_package(X11 REQUIRED)

    list(APPEND INFRASTRUCTURE_SOURCES
        src/Infrastructure/Platform/Linux/LinuxRenderer.cpp
    )

    set(PLATFORM_LIBS ${X11_LIBRARIES})
    include_directories(${X11_INCLUDE_DIR})
endif()

add_library(MapleUI_Infrastructure STATIC ${INFRASTRUCTURE_SOURCES})

target_link_libraries(MapleUI_Infrastructure PUBLIC
    MapleUI_Domain
    MapleUI_Application
    ${PLATFORM_LIBS}
)

target_include_directories(MapleUI_Infrastructure PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# ============================================================================
# Presentation Layer (UI Facade & Builders)
# ============================================================================
set(PRESENTATION_SOURCES
    src/Presentation/UIFacade.cpp
)

add_library(MapleUI_Presentation STATIC ${PRESENTATION_SOURCES})

target_link_libraries(MapleUI_Presentation PUBLIC
    MapleUI_Domain
    MapleUI_Application
    MapleUI_Infrastructure
)

target_include_directories(MapleUI_Presentation PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# ============================================================================
# Complete MapleUI Library
# ============================================================================
add_library(MapleUI INTERFACE)

target_link_libraries(MapleUI INTERFACE
    MapleUI_Domain
    MapleUI_Application
    MapleUI_Infrastructure
    MapleUI_Presentation
)

# ============================================================================
# Main Application
# ============================================================================
add_executable(MapleUIApp main.cpp)

target_link_libraries(MapleUIApp PRIVATE
    MapleUI
)

# macOS specific settings
if(APPLE)
    set_target_properties(MapleUIApp PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.mapleui.app"
        MACOSX_BUNDLE_BUNDLE_NAME "MapleUI App"
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
        MACOSX_BUNDLE_LONG_VERSION_STRING ${PROJECT_VERSION}
    )
endif()

# Windows specific settings
if(WIN32)
    set_target_properties(MapleUIApp PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# ============================================================================
# Examples
# ============================================================================
option(BUILD_EXAMPLES "Build example applications" OFF)

if(BUILD_EXAMPLES AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/examples)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/examples/simple_counter.cpp)
        add_executable(example_simple_counter examples/simple_counter.cpp)
        target_link_libraries(example_simple_counter PRIVATE MapleUI)
    endif()

    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/examples/todo_app.cpp)
        add_executable(example_todo_app examples/todo_app.cpp)
        target_link_libraries(example_todo_app PRIVATE MapleUI)
    endif()

    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/examples/complex_app.cpp)
        add_executable(example_complex_app examples/complex_app.cpp)
        target_link_libraries(example_complex_app PRIVATE MapleUI)
    endif()
endif()

# ============================================================================
# Tests
# ============================================================================
option(BUILD_TESTS "Build unit tests" OFF)

if(BUILD_TESTS AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tests)
    enable_testing()

    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tests/Domain)
        add_executable(test_domain
            tests/Domain/EntityTests.cpp
        )
        target_link_libraries(test_domain PRIVATE MapleUI_Domain)
        add_test(NAME DomainTests COMMAND test_domain)
    endif()
endif()

# ============================================================================
# Installation
# ============================================================================
install(TARGETS
    MapleUI_Domain
    MapleUI_Application
    MapleUI_Infrastructure
    MapleUI_Presentation
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY src/Domain/
    DESTINATION include/MapleUI/Domain
    FILES_MATCHING PATTERN "*.h"
)

install(DIRECTORY src/Application/
    DESTINATION include/MapleUI/Application
    FILES_MATCHING PATTERN "*.h"
)

install(DIRECTORY src/Infrastructure/
    DESTINATION include/MapleUI/Infrastructure
    FILES_MATCHING PATTERN "*.h"
)

install(DIRECTORY src/Presentation/
    DESTINATION include/MapleUI/Presentation
    FILES_MATCHING PATTERN "*.h"
)

# ============================================================================
# Summary
# ============================================================================
message(STATUS "")
message(STATUS "MapleUI 2.0 Configuration Summary:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Platform: ${MAPLEUI_PLATFORM}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Examples: ${BUILD_EXAMPLES}")
message(STATUS "  Build Tests: ${BUILD_TESTS}")
message(STATUS "  Install Prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "")

# ============================================================================
# Custom Targets
# ============================================================================

# Format code
find_program(CLANG_FORMAT clang-format)
if(CLANG_FORMAT)
    file(GLOB_RECURSE ALL_SOURCE_FILES
        ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h
        ${CMAKE_CURRENT_SOURCE_DIR}/src/*.mm
    )

    add_custom_target(format
        COMMAND ${CLANG_FORMAT} -i ${ALL_SOURCE_FILES}
        COMMENT "Formatting source code with clang-format"
    )
endif()

# Run all tests
if(BUILD_TESTS)
    add_custom_target(check
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
        COMMENT "Running all tests"
    )
endif()

# Generate documentation
find_program(DOXYGEN doxygen)
if(DOXYGEN)
    add_custom_target(docs
        COMMAND ${DOXYGEN} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Generating documentation with Doxygen"
    )
endif()
