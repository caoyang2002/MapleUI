#!/bin/bash
# build.sh - Unix/Linux/macOS 构建脚本

echo "🚀 MapleUI 构建脚本"
echo "===================="
echo ""

# 检测操作系统
if [[ "$OSTYPE" == "darwin"* ]]; then
    PLATFORM="macOS"
elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
    PLATFORM="Linux"
else
    echo "❌ 不支持的操作系统: $OSTYPE"
    exit 1
fi

echo "📌 检测到平台: $PLATFORM"
echo ""

# 检查依赖
echo "🔍 检查依赖..."

# 检查 CMake
if ! command -v cmake &> /dev/null; then
    echo "❌ CMake 未安装"
    echo "请安装 CMake: https://cmake.org/download/"
    exit 1
fi
echo "✅ CMake 已安装: $(cmake --version | head -n1)"

# 检查编译器
if command -v g++ &> /dev/null; then
    echo "✅ GCC 已安装: $(g++ --version | head -n1)"
elif command -v clang++ &> /dev/null; then
    echo "✅ Clang 已安装: $(clang++ --version | head -n1)"
else
    echo "❌ 未找到 C++ 编译器"
    exit 1
fi

# Linux 特定检查
if [[ "$PLATFORM" == "Linux" ]]; then
    if ! ldconfig -p | grep -q libX11; then
        echo "⚠️  警告: X11 开发库可能未安装"
        echo "请运行: sudo apt-get install libx11-dev (Ubuntu/Debian)"
        echo "      或: sudo yum install libX11-devel (CentOS/RHEL)"
        echo ""
        read -p "继续构建? (y/N) " -n 1 -r
        echo
        if [[ ! $REPLY =~ ^[Yy]$ ]]; then
            exit 1
        fi
    fi
fi

echo ""

# 清理旧构建
if [ -d "build" ]; then
    echo "🧹 清理旧构建目录..."
    rm -rf build
fi

# 创建构建目录
echo "📁 创建构建目录..."
mkdir -p build
cd build

# 配置
echo ""
echo "⚙️  配置项目..."
if ! cmake ..; then
    echo "❌ CMake 配置失败"
    exit 1
fi

# 编译
echo ""
echo "🔨 编译项目..."
JOBS=$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
echo "使用 $JOBS 个并行任务"

if ! cmake --build . -j $JOBS; then
    echo "❌ 编译失败"
    exit 1
fi

echo ""
echo "✅ 编译成功！"
echo ""
echo "运行程序:"
echo "  cd build"
echo "./build/MapleUIApp.app/Contents/MacOS/MapleUIApp"
echo ""

# 询问是否立即运行
read -p "现在运行程序? (Y/n) " -n 1 -r
echo
if [[ $REPLY =~ ^[Yy]$ ]] || [[ -z $REPLY ]]; then
    echo ""
    echo "🎬 启动应用程序..."
    echo "===================="
    ./MapleUIApp.app/Contents/MacOS/MapleUIApp
fi

# build.bat - Windows 构建脚本（保存为 build.bat）
