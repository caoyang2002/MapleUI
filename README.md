# DDD架构跨平台UI库 - C++20实现

```bash
┌─────────────────────────────────────────────────────────────┐
│                    Presentation Layer                       │
│                     (UIFacade)                              │
└─────────────────────────────────────────────────────────────┘
                              │
┌─────────────────────────────────────────────────────────────┐
│                   Application Layer                         │
│              (UseCases, Services, DTOs)                     │
└─────────────────────────────────────────────────────────────┘
                              │
┌─────────────────────────────────────────────────────────────┐
│                     Domain Layer                            │
│   ┌─────────────┐  ┌──────────────────┐  ┌──────────────┐   │
│   │  Entities   │  │    Services      │  │ Value Objects│   │
│   │  (Window)   │  │(IRenderService)  │  │   (Size...)  │   │
│   └─────────────┘  └──────────────────┘  └──────────────┘   │
│   ┌─────────────┐  ┌────────────────┐                       │
│   │     UI      │  │     Events     │                       │
│   │  (Widget)   │  │(MouseEvent...) │                       │
│   └─────────────┘  └────────────────┘                       │
└─────────────────────────────────────────────────────────────┘
                              │
┌─────────────────────────────────────────────────────────────┐
│                Infrastructure Layer                         │
│   ┌──────────────────────────────────────────────────┐      │
│   │         Platform Implementations                 │      │
│   │  ┌────────┐      ┌────────┐      ┌────────┐      │      │
│   │  │ macOS  │      │Windows │      │ Linux  │      │      │
│   │  │(NSView)│      │ (Win32)│      │ (GTK)  │      │      │
│   │  └────────┘      └────────┘      └────────┘      │      │
│   └──────────────────────────────────────────────────┘      │
└─────────────────────────────────────────────────────────────┘
```


## 🎯 项目概述

这是一个基于**领域驱动设计(DDD)**架构原则的跨平台UI库，使用C++20最新特性实现。

### 核心特性

- ✅ **纯DDD架构**: 清晰的领域层、应用层、基础设施层、表示层分离
- ✅ **C++20特性**: concepts, constexpr, std::expected, 三路比较运算符, designated initializers
- ✅ **跨平台支持**: Windows, macOS, Linux
- ✅ **类型安全**: 强类型值对象，编译期检查
- ✅ **事件驱动**: 完整的领域事件系统
- ✅ **依赖注入**: 通过接口实现平台抽象
- ✅ **错误处理**: 使用std::expected进行优雅的错误处理

## 📁 项目结构

```
MapleUI/
├── CMakeLists.txt                          # CMake构建配置
├── build.sh                                # Linux/macOS构建脚本
├── build.bat                               # Windows构建脚本
├── README.md                               # 本文件
├── main.cpp                                # 程序入口
│
└── src/
    ├── Domain/                             # 领域层 - 核心业务逻辑
    │   ├── ValueObjects/ # 值对象
    │   │   ├── Size.h                      # 尺寸值对象
    │   │   ├── Position.h                  # 位置值对象
    │   │   └── WindowTitle.h               # 窗口标题值对象
    │   ├── Entities/ # 实体
    │   │   ├── WindowId.h                  # 窗口标识符
    │   │   ├── Rectangle.h                 # 矩形实体
    │   │   └── Window.h                    # 窗口聚合根
    │   ├── Events/ # 事件
    │   │   ├── WindowEvent.h               # 窗口事件定义
    │   │   └── EventDispatcher.h           # 事件分发器
    │   └── Services/ # 服务
    │       └── WindowService.h             # 领域服务
    │
    ├── Application/                        # 应用层 - 用例编排
    │   ├── DTOs/ # 数据传输对象
    │   │   └── WindowDTO.h                 # 数据传输对象
    │   └── UseCases/ # 用例
    │       ├── CreateWindowUseCase.h       # 创建窗口用例
    │       ├── ShowWindowUseCase.h         # 显示窗口用例
    │       ├── CloseWindowUseCase.h        # 关闭窗口用例
    │       └── ResizeWindowUseCase.h       # 调整大小用例
    │
    ├── Infrastructure/                     # 基础设施层 - 技术实现
    │   ├── Platform/ # 平台
    │   │   ├── IWindowPlatform.h           # 平台抽象接口
    │   │   ├── WindowsImpl.h/cpp           # Windows实现
    │   │   ├── MacOSImpl.h/cpp             # macOS实现
    │   │   ├── LinuxImpl.h/cpp             # Linux实现
    │   │   └── PlatformFactory.cpp         # 平台工厂
    │   └── Repositories/ # 仓储
    │       └── IWindowRepository.h         # 仓储接口和实现
    │
    └── Presentation/                       # 表示层 - 用户接口
        ├── WindowBuilder.h                 # 窗口构建器
        └── UIFacade.h                      # UI门面
```

## 🏗️ DDD架构层次

### 1. Domain层（领域层）
- **职责**: 封装核心业务逻辑和规则
- **特点**: 不依赖任何外部框架或技术
- **组件**:
  - 值对象: Size, Position, WindowTitle（不可变、类型安全）
  - 实体: Window（有唯一标识）
  - 领域事件: WindowCreated, WindowResized等
  - 领域服务: 窗口验证规则

### 2. Application层（应用层）
- **职责**: 协调领域对象完成用例
- **特点**: 薄层，不包含业务逻辑
- **组件**:
  - 用例: CreateWindow, ShowWindow, ResizeWindow
  - DTO: 数据传输对象

### 3. Infrastructure层（基础设施层）
- **职责**: 提供技术实现和外部接口
- **特点**: 依赖倒置，实现Domain定义的接口
- **组件**:
  - 平台实现: Windows/macOS/Linux特定代码
  - 仓储: 窗口存储和检索

### 4. Presentation层（表示层）
- **职责**: 提供用户友好的API
- **特点**: 门面模式，简化复杂性
- **组件**:
  - UIFacade: 统一入口
  - WindowBuilder: 流畅接口

## 🚀 快速开始

### 前置要求

**Windows:**
- Visual Studio 2019或更高版本（支持C++20）
- CMake 3.20+

**macOS:**
```bash
# Xcode命令行工具
xcode-select --install

# 或安装完整Xcode（支持C++20）
```

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get update
sudo apt-get install build-essential cmake libx11-dev
```

### 构建项目

**Linux/macOS:**
```bash
chmod +x build.sh
./build.sh
./build/bin/MapleUI
```

**Windows:**
```cmd
build.bat
build\bin\Release\MapleUI.exe
```

**手动构建:**
```bash
mkdir build && cd build
cmake ..
cmake --build .
./bin/MapleUI
```

## 💡 使用示例

### 基本用法

```cpp
#include "src/Presentation/UIFacade.h"

int main() {
    UILib::Presentation::UIFacade ui;
    
    // 使用构建器创建窗口
    auto result = ui.create_and_show_window(
        UILib::Presentation::UIFacade::builder()
            .with_title("我的窗口")
            .with_size(800, 600)
            .at_position(100, 100)
            .build()
    );
    
    if (result) {
        auto window = result.value();
        std::cout << "窗口创建成功！" << std::endl;
        ui.run();  // 运行事件循环
    }
    
    return 0;
}
```

### 事件订阅

```cpp
window->subscribe_event<Domain::Events::WindowResizedEvent>(
    [](const auto& event) {
        std::cout << "窗口大小改变为: " 
                  << event.new_size.width() << "x" 
                  << event.new_size.height() << std::endl;
    }
);
```

### 错误处理

```cpp
auto result = ui.resize_window(window_id, 1024, 768);
if (!result) {
    std::cerr << "调整大小失败: " << result.error() << std::endl;
}
```

## 🎨 C++20特性应用

### Concepts（概念）
```cpp
template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template<Numeric T>
class Size { /* ... */ };
```

### std::expected（预期结果）
```cpp
std::expected<std::shared_ptr<Window>, std::string>
create_window(const WindowDTO& dto);
```

### 三路比较运算符
```cpp
constexpr bool operator==(const Size&) const = default;
constexpr auto operator<=>(const Size&) const = default;
```

### Designated Initializers（指定初始化器）
```cpp
WindowCreatedEvent{
    .window_id = id,
    .size = size,
    .position = position
};
```

## 🔧 扩展开发

### 添加新的窗口操作

1. **在Domain层添加领域方法**:
```cpp
// Window.h
void minimize() {
    if (state_ == WindowState::Normal) {
        state_ = WindowState::Minimized;
    }
}
```

2. **在Infrastructure层实现平台方法**:
```cpp
// IWindowPlatform.h
virtual std::expected<void, PlatformErrorInfo>
minimize_window(PlatformWindowHandle& handle) = 0;
```

3. **创建应用层用例**:
```cpp
// MinimizeWindowUseCase.h
class MinimizeWindowUseCase { /* ... */ };
```

4. **在Presentation层暴露API**:
```cpp
// UIFacade.h
std::expected<void, std::string>
minimize_window(const WindowId& id);
```

## 📚 设计模式应用

- **Repository模式**: 窗口存储抽象
- **Factory模式**: 平台特定实现创建
- **Builder模式**: 窗口配置构建
- **Facade模式**: 统一API接口
- **Observer模式**: 事件订阅机制
- **Strategy模式**: 平台策略选择

## 🧪 测试建议

```cpp
// 单元测试示例（使用Google Test）
TEST(WindowTest, CreateWindow) {
    WindowTitle title{"Test Window"};
    WindowSize size{800, 600};
    Window window{title, size};
    
    EXPECT_EQ(window.title().value(), "Test Window");
    EXPECT_EQ(window.size().width(), 800);
}
```

## 📖 学习资源

- [领域驱动设计](https://domainlanguage.com/ddd/)
- [C++20特性](https://en.cppreference.com/w/cpp/20)
- [Clean Architecture](https://blog.cleancoder.com/uncle-bob/2012/08/13/the-clean-architecture.html)

## 🤝 贡献指南

1. 遵循DDD原则，保持层次清晰
2. 使用C++20现代特性
3. 编写单元测试
4. 保持代码整洁和文档完善

## 📄 许可证

MIT License

---

**构建脚本内容**

`build.sh` (Linux/macOS):
```bash
#!/bin/bash
set -e

echo "=== 构建DDD UI库 ==="

# 创建构建目录
mkdir -p build
cd build

# 配置CMake
cmake -DCMAKE_BUILD_TYPE=Release ..

# 构建
cmake --build . --config Release -j$(nproc 2>/dev/null || sysctl -n hw.ncpu)

echo "=== 构建完成 ==="
echo "运行程序: ./bin/MapleUI"
```

`build.bat` (Windows):
```batch
@echo off
echo === 构建DDD UI库 ===

if not exist build mkdir build
cd build

cmake -G "Visual Studio 16 2019" -A x64 ..
cmake --build . --config Release

echo === 构建完成 ===
echo 运行程序: build\bin\Release\MapleUI.exe
cd ..
```
