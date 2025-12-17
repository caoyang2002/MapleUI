# MapleUI - 跨平台 UI 框架（DDD 架构）

一个基于领域驱动设计（Domain-Driven Design）的现代化跨平台 UI 框架，使用 C++ 实现。

## 🏗️ 架构概览

MapleUI 采用清晰的分层架构，遵循 DDD 原则：

```
┌─────────────────────────────────────────┐
│         Presentation Layer              │
│  (UIFacade - 统一的用户接口)             │
└─────────────────────────────────────────┘
                    ↓
┌─────────────────────────────────────────┐
│         Application Layer               │
│  (Use Cases - 应用逻辑编排)              │
└─────────────────────────────────────────┘
                    ↓
┌─────────────────────────────────────────┐
│          Domain Layer                   │
│  (Entities, Value Objects, Events)      │
│  - Window, Button, Label                │
│  - Position, Size, Rectangle            │
│  - EventDispatcher                      │
└─────────────────────────────────────────┘
                    ↓
┌─────────────────────────────────────────┐
│      Infrastructure Layer               │
│  (Platform Implementation)              │
│  - macOS (AppKit)                       │
│  - Windows (Win32 API)                  │
│  - Linux (X11/Wayland)                  │
└─────────────────────────────────────────┘
```

## 📁 项目结构

```
MapleUI/
├── src/
│   ├── Domain/              # 领域层（核心业务逻辑）
│   │   ├── Entities/        # 实体
│   │   │   ├── Window.h/cpp
│   │   │   └── WindowId.h
│   │   ├── ValueObjects/    # 值对象
│   │   │   ├── Position.h
│   │   │   ├── Size.h
│   │   │   └── Rectangle.h
│   │   ├── UI/              # UI 组件
│   │   │   ├── Widget.h
│   │   │   ├── Button.h
│   │   │   └── Label.h
│   │   ├── Events/          # 领域事件
│   │   │   ├── Event.h
│   │   │   ├── WindowEvent.h
│   │   │   ├── ButtonEvent.h
│   │   │   └── EventDispatcher.h
│   │   └── Services/        # 领域服务接口
│   │       ├── IWindowRepository.h
│   │       ├── IPlatformWindow.h
│   │       └── IEventLoop.h
│   │
│   ├── Application/         # 应用层（用例）
│   │   └── UseCases/
│   │       ├── CreateWindowUseCase.h/cpp
│   │       ├── ShowWindowUseCase.h/cpp
│   │       ├── AddWidgetUseCase.h/cpp
│   │       └── UpdateWidgetUseCase.h/cpp
│   │
│   ├── Infrastructure/      # 基础设施层（平台实现）
│   │   ├── Repositories/
│   │   │   └── WindowRepository.h/cpp
│   │   └── Platform/
│   │       ├── MacOS/
│   │       │   └── MacOSPlatformWindow.h/mm
│   │       ├── Windows/
│   │       │   └── WindowsPlatformWindow.h/cpp
│   │       └── Linux/
│   │           └── LinuxPlatformWindow.h/cpp
│   │
│   └── Presentation/        # 表现层（外观模式）
│       └── UIFacade.h/cpp
│
├── examples/                # 示例程序
├── tests/                   # 单元测试
├── main.cpp                 # 主程序入口
└── CMakeLists.txt          # 构建配置
```

## 🎯 核心概念

### 1. Domain Layer（领域层）

领域层包含应用程序的核心业务逻辑，完全独立于任何平台实现。

**实体（Entities）**
- `Window`: 窗口实体，具有唯一标识和生命周期
- `WindowId`: 窗口的唯一标识符

**值对象（Value Objects）**
- `Position`: 2D 位置（x, y）
- `Size`: 尺寸（width, height）
- `Rectangle`: 矩形区域

**UI 组件**
- `Widget`: 所有 UI 组件的基类
- `Button`: 按钮组件
- `Label`: 标签组件
- `TextInput`: 文本输入组件

**领域事件**
- `WindowCreatedEvent`: 窗口创建事件
- `WindowClosedEvent`: 窗口关闭事件
- `ButtonClickedEvent`: 按钮点击事件
- `EventDispatcher`: 事件分发器

### 2. Application Layer（应用层）

应用层包含用例（Use Cases），编排领域对象来完成特定的应用功能。

- `CreateWindowUseCase`: 创建窗口
- `ShowWindowUseCase`: 显示窗口
- `AddWidgetUseCase`: 添加组件
- `UpdateWidgetUseCase`: 更新组件

### 3. Infrastructure Layer（基础设施层）

基础设施层提供技术实现，包括：

- **仓储（Repositories）**: 数据持久化
- **平台适配器**: 各平台的具体实现
  - macOS: 使用 AppKit/Cocoa
  - Windows: 使用 Win32 API
  - Linux: 使用 X11/Wayland

### 4. Presentation Layer（表现层）

表现层提供统一的外观（Facade），简化 API 调用。

## 🚀 快速开始

### 编译

```bash
# 创建构建目录
mkdir build && cd build

# 配置
cmake ..

# 编译
make

# 运行
./bin/MapleUI
```

### 基本用法

```cpp
#include "src/Presentation/UIFacade.h"

int main() {
    // 1. 初始化基础设施
    auto eventDispatcher = std::make_shared<EventDispatcher>();
    auto repository = std::make_shared<WindowRepository>();
    auto platform = std::make_shared<MacOSPlatformWindow>(eventDispatcher);
    
    // 2. 创建用例
    auto createWindow = std::make_shared<CreateWindowUseCase>(repository, platform);
    auto showWindow = std::make_shared<ShowWindowUseCase>(repository, platform);
    auto addWidget = std::make_shared<AddWidgetUseCase>(repository, platform);
    auto updateWidget = std::make_shared<UpdateWidgetUseCase>(repository, platform);
    
    // 3. 创建 Facade
    auto ui = std::make_shared<UIFacade>(
        createWindow, showWindow, addWidget, updateWidget,
        platform, eventDispatcher
    );
    
    // 4. 创建窗口
    auto window = ui->createWindow("我的应用", 100, 100, 400, 300);
    
    // 5. 添加按钮
    auto button = ui->createButton(window->getId(), 150, 120, 100, 40, "点击我");
    button->setOnClick([]() {
        std::cout << "按钮被点击！" << std::endl;
    });
    
    // 6. 显示窗口
    ui->showWindow(window->getId());
    
    // 7. 运行事件循环
    ui->run();
    
    return 0;
}
```

## 🎨 特性

### ✅ 已实现
- 跨平台窗口管理（macOS）
- 基本 UI 组件（Button, Label）
- 事件系统（EventDispatcher）
- DDD 分层架构
- 类型安全的 API
- 内存安全（智能指针）

### 🚧 开发中
- Windows 平台支持
- Linux 平台支持
- 更多 UI 组件（TextInput, Canvas, etc.）
- 布局管理器
- 样式系统
- 动画支持

### 📋 计划中
- 数据绑定
- 主题系统
- 国际化支持
- 性能优化
- 文档生成

## 🧪 测试

```bash
# 编译测试
cmake -DBUILD_TESTS=ON ..
make

# 运行测试
ctest
```

## 📖 设计原则

1. **依赖倒置（DIP）**: 高层模块不依赖低层模块，都依赖于抽象
2. **单一职责（SRP）**: 每个类只有一个改变的理由
3. **开放封闭（OCP）**: 对扩展开放，对修改封闭
4. **里氏替换（LSP）**: 子类能够替换父类
5. **接口隔离（ISP）**: 客户端不应该依赖它不需要的接口

## 🤝 贡献

欢迎贡献代码、报告问题或提出建议！

1. Fork 项目
2. 创建特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启 Pull Request

## 📄 许可证

本项目采用 MIT 许可证 - 详见 [LICENSE](LICENSE) 文件

## 🙏 致谢

- 灵感来源于现代 DDD 架构实践
- macOS 平台使用 Apple 的 AppKit 框架
- 感谢所有贡献者

---

**Made with ❤️ using C++ and DDD**
