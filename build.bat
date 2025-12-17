: <<'BATCH_SCRIPT'
@echo off
setlocal enabledelayedexpansion

echo ================================================
echo   MapleUI - Windows Build Script
echo ================================================
echo.

REM 检查 CMake
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERROR] CMake not found
    echo Please install CMake from: https://cmake.org/download/
    pause
    exit /b 1
)
echo [OK] CMake found:
cmake --version | findstr /R "version"
echo.

REM 检查 Visual Studio
where cl >nul 2>nul
if %errorlevel% neq 0 (
    echo [WARNING] Visual Studio compiler not in PATH
    echo Trying to find Visual Studio...

    if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
        call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    ) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" (
        call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"
    ) else (
        echo [ERROR] Could not find Visual Studio
        echo Please install Visual Studio with C++ support
        pause
        exit /b 1
    )
)
echo [OK] Visual Studio compiler found
echo.

REM 清理旧构建
if exist build (
    echo [INFO] Cleaning old build directory...
    rmdir /s /q build
)

REM 创建构建目录
echo [INFO] Creating build directory...
mkdir build
cd build

REM 配置
echo.
echo ================================================
echo   Configuring project...
echo ================================================
cmake .. -G "Visual Studio 17 2022" -A x64
if %errorlevel% neq 0 (
    echo [ERROR] CMake configuration failed
    cd ..
    pause
    exit /b 1
)

REM 编译
echo.
echo ================================================
echo   Building project...
echo ================================================
cmake --build . --config Release -j
if %errorlevel% neq 0 (
    echo [ERROR] Build failed
    cd ..
    pause
    exit /b 1
)

echo.
echo ================================================
echo   Build successful!
echo ================================================
echo.
echo To run the application:
echo   cd build
echo   .\bin\Release\MapleUI.exe
echo.

REM 询问是否运行
set /p RUN="Run the application now? (Y/n): "
if /i "%RUN%"=="n" goto :end
if /i "%RUN%"=="" (
    echo.
    echo Starting application...
    echo ================================================
    .\bin\Release\MapleUI.exe
)

:end
cd ..
pause
BATCH_SCRIPT

# rebuild.sh - 快速重新构建脚本
: <<'REBUILD_SCRIPT'
#!/bin/bash
# rebuild.sh - 快速重新构建

echo "🔄 快速重新构建..."
cd build 2>/dev/null || { echo "❌ build 目录不存在，请先运行 ./build.sh"; exit 1; }

JOBS=$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

if cmake --build . -j $JOBS; then
    echo "✅ 重新编译成功！"
    echo ""
    ./bin/MapleUI
else
    echo "❌ 编译失败"
    exit 1
fi
REBUILD_SCRIPT

# clean.sh - 清理脚本
: <<'CLEAN_SCRIPT'
#!/bin/bash
# clean.sh - 清理构建文件

echo "🧹 清理构建文件..."

if [ -d "build" ]; then
    rm -rf build
    echo "✅ build/ 已删除"
else
    echo "ℹ️  build/ 目录不存在"
fi

# 清理其他可能的临时文件
find . -name "*.o" -delete
find . -name "*.a" -delete
find . -name "*.so" -delete
find . -name "*.dylib" -delete
find . -name ".DS_Store" -delete

echo "✅ 清理完成"
CLEAN_SCRIPT
