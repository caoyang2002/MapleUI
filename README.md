# MapleUI 2.0 - DDD 架构设计

## 🎯 DDD 分层架构

基于 Domain-Driven Design 原则，结合响应式和声明式特性：

```
┌─────────────────────────────────────────────────────────┐
│  Presentation Layer (表现层)                             │
│  ├─ UIFacade (简化的门面)                                │
│  ├─ Declarative Builders (声明式构建器)                  │
│  └─ View Models (视图模型)                               │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│  Application Layer (应用层)                              │
│  ├─ Use Cases (用例 - 简化版)                            │
│  ├─ DTOs (数据传输对象)                                  │
│  ├─ Application Services (应用服务)                      │
│  └─ Command Handlers (命令处理器)                        │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│  Domain Layer (领域层 - 核心)                            │
│  ├─ Entities (实体)                                      │
│  │   ├─ Window (窗口)                                    │
│  │   ├─ Widget (控件)                                    │
│  │   └─ Component (组件)                                 │
│  ├─ Value Objects (值对象)                               │
│  │   ├─ Rectangle, Position, Size                       │
│  │   ├─ Color, Font                                     │
│  │   └─ Style                                            │
│  ├─ Domain Services (领域服务)                           │
│  │   ├─ ReactiveEngine (响应式引擎)                      │
│  │   ├─ VirtualTreeEngine (虚拟树引擎)                   │
│  │   └─ LayoutEngine (布局引擎)                          │
│  ├─ Domain Events (领域事件)                             │
│  │   ├─ WindowEvents                                    │
│  │   ├─ WidgetEvents                                    │
│  │   └─ StateEvents                                     │
│  ├─ Aggregates (聚合)                                    │
│  │   └─ UITree (UI 树聚合根)                            │
│  └─ Repositories Interfaces (仓储接口)                   │
└─────────────────────────────────────────────────────────┘
                         ↓
┌─────────────────────────────────────────────────────────┐
│  Infrastructure Layer (基础设施层)                       │
│  ├─ Repositories Implementation (仓储实现)               │
│  ├─ Platform Adapters (平台适配器)                       │
│  ├─ Event Bus (事件总线)                                 │
│  └─ External Services (外部服务)                         │
└─────────────────────────────────────────────────────────┘
```

## 📁 优化后的 DDD 项目结构

```
MapleUI/
├── src/
│   ├── Domain/                                 # 领域层（核心业务逻辑）
│   │   ├── Entities/                          # 实体
│   │   │   ├── Window.h/cpp                   # 窗口实体
│   │   │   ├── Widget.h/cpp                   # 控件基类
│   │   │   ├── Component.h/cpp                # 组件实体
│   │   │   └── UITree.h/cpp                   # UI树聚合根
│   │   │
│   │   ├── ValueObjects/                      # 值对象
│   │   │   ├── Rectangle.h                    # 矩形
│   │   │   ├── Position.h                     # 位置
│   │   │   ├── Size.h                         # 尺寸
│   │   │   ├── Color.h                        # 颜色
│   │   │   ├── Font.h                         # 字体
│   │   │   └── Style.h                        # 样式
│   │   │
│   │   ├── Aggregates/                        # 聚合
│   │   │   ├── UITreeAggregate.h/cpp         # UI树聚合
│   │   │   └── WindowAggregate.h/cpp         # 窗口聚合
│   │   │
│   │   ├── Services/                          # 领域服务
│   │   │   ├── Reactive/                      # 响应式服务
│   │   │   │   ├── IReactiveEngine.h         # 响应式引擎接口
│   │   │   │   ├── Signal.h                   # 响应式信号
│   │   │   │   ├── Computed.h                 # 计算属性
│   │   │   │   └── ReactiveContext.h         # 响应式上下文
│   │   │   │
│   │   │   ├── VirtualTree/                   # 虚拟树服务
│   │   │   │   ├── IVirtualTreeEngine.h      # 虚拟树引擎接口
│   │   │   │   ├── VNode.h                    # 虚拟节点
│   │   │   │   ├── DiffEngine.h               # Diff 算法
│   │   │   │   └── PatchEngine.h              # 补丁引擎
│   │   │   │
│   │   │   ├── Layout/                        # 布局服务
│   │   │   │   ├── ILayoutEngine.h           # 布局引擎接口
│   │   │   │   ├── FlexLayout.h               # Flex 布局
│   │   │   │   └── GridLayout.h               # 网格布局
│   │   │   │
│   │   │   ├── IEventLoop.h                   # 事件循环接口
│   │   │   └── IRenderingService.h            # 渲染服务接口
│   │   │
│   │   ├── Events/                            # 领域事件
│   │   │   ├── DomainEvent.h                  # 领域事件基类
│   │   │   ├── WindowEvents.h                 # 窗口事件
│   │   │   ├── WidgetEvents.h                 # 控件事件
│   │   │   ├── StateEvents.h                  # 状态事件
│   │   │   └── EventDispatcher.h              # 事件分发器
│   │   │
│   │   └── Repositories/                      # 仓储接口
│   │       ├── IWindowRepository.h            # 窗口仓储接口
│   │       ├── IWidgetRepository.h            # 控件仓储接口
│   │       └── IComponentRepository.h         # 组件仓储接口
│   │
│   ├── Application/                           # 应用层（用例编排）
│   │   ├── UseCases/                          # 用例
│   │   │   ├── Window/                        # 窗口用例
│   │   │   │   ├── CreateWindowUseCase.h/cpp
│   │   │   │   ├── ShowWindowUseCase.h/cpp
│   │   │   │   ├── CloseWindowUseCase.h/cpp
│   │   │   │   └── UpdateWindowUseCase.h/cpp
│   │   │   │
│   │   │   ├── Widget/                        # 控件用例
│   │   │   │   ├── AddWidgetUseCase.h/cpp
│   │   │   │   ├── UpdateWidgetUseCase.h/cpp
│   │   │   │   ├── RemoveWidgetUseCase.h/cpp
│   │   │   │   └── BatchUpdateUseCase.h/cpp
│   │   │   │
│   │   │   └── Reactive/                      # 响应式用例
│   │   │       ├── BindStateUseCase.h/cpp
│   │   │       ├── UpdateStateUseCase.h/cpp
│   │   │       └── ComputeStateUseCase.h/cpp
│   │   │
│   │   ├── DTOs/                              # 数据传输对象
│   │   │   ├── WindowDTO.h                    # 窗口 DTO
│   │   │   ├── WidgetDTO.h                    # 控件 DTO
│   │   │   └── StateDTO.h                     # 状态 DTO
│   │   │
│   │   ├── Services/                          # 应用服务
│   │   │   ├── ApplicationService.h/cpp       # 应用服务基类
│   │   │   ├── UIApplicationService.h/cpp     # UI 应用服务
│   │   │   └── StateManagementService.h/cpp   # 状态管理服务
│   │   │
│   │   └── Commands/                          # 命令
│   │       ├── Command.h                      # 命令基类
│   │       ├── CreateWindowCommand.h          # 创建窗口命令
│   │       ├── UpdateWidgetCommand.h          # 更新控件命令
│   │       └── CommandBus.h                   # 命令总线
│   │
│   ├── Presentation/                          # 表现层（用户界面）
│   │   ├── Declarative/                       # 声明式 UI
│   │   │   ├── Builders/                      # 构建器
│   │   │   │   ├── Builder.h                  # 构建器基类
│   │   │   │   ├── WindowBuilder.h            # 窗口构建器
│   │   │   │   ├── WidgetBuilders.h           # 控件构建器
│   │   │   │   └── LayoutBuilders.h           # 布局构建器
│   │   │   │
│   │   │   └── DSL/                           # 领域特定语言
│   │   │       ├── UIExpression.h             # UI 表达式
│   │   │       └── LayoutExpression.h         # 布局表达式
│   │   │
│   │   ├── ViewModels/                        # 视图模型
│   │   │   ├── ViewModel.h                    # 视图模型基类
│   │   │   ├── WindowViewModel.h              # 窗口视图模型
│   │   │   └── WidgetViewModel.h              # 控件视图模型
│   │   │
│   │   ├── UIFacade.h/cpp                     # UI 门面（简化版）
│   │   └── Application.h/cpp                  # 应用程序类
│   │
│   └── Infrastructure/                        # 基础设施层（技术实现）
│       ├── Repositories/                      # 仓储实现
│       │   ├── InMemory/                      # 内存仓储
│       │   │   ├── InMemoryWindowRepository.h/cpp
│       │   │   └── InMemoryWidgetRepository.h/cpp
│       │   │
│       │   └── Persistent/                    # 持久化仓储（可选）
│       │       └── FileSystemRepository.h/cpp
│       │
│       ├── Services/                          # 服务实现
│       │   ├── Reactive/                      # 响应式实现
│       │   │   ├── ReactiveEngineImpl.h/cpp
│       │   │   └── DependencyTracker.h/cpp
│       │   │
│       │   ├── VirtualTree/                   # 虚拟树实现
│       │   │   ├── VirtualTreeEngineImpl.h/cpp
│       │   │   └── DiffAlgorithm.h/cpp
│       │   │
│       │   └── Layout/                        # 布局实现
│       │       └── LayoutEngineImpl.h/cpp
│       │
│       ├── Platform/                          # 平台适配
│       │   ├── Interfaces/                    # 平台接口
│       │   │   ├── IPlatformWindow.h
│       │   │   ├── IPlatformRenderer.h
│       │   │   └── IPlatformEventLoop.h
│       │   │
│       │   ├── MacOS/                         # macOS 实现
│       │   │   ├── MacOSPlatformWindow.h/mm
│       │   │   ├── MacOSRenderer.h/mm
│       │   │   └── MacOSEventLoop.h/mm
│       │   │
│       │   ├── Windows/                       # Windows 实现
│       │   │   ├── WindowsPlatformWindow.h/cpp
│       │   │   ├── WindowsRenderer.h/cpp
│       │   │   └── WindowsEventLoop.h/cpp
│       │   │
│       │   ├── Linux/                         # Linux 实现
│       │   │   ├── LinuxPlatformWindow.h/cpp
│       │   │   ├── LinuxRenderer.h/cpp
│       │   │   └── LinuxEventLoop.h/cpp
│       │   │
│       │   └── PlatformFactory.h/cpp          # 平台工厂
│       │
│       ├── EventBus/                          # 事件总线
│       │   ├── EventBus.h/cpp                 # 事件总线实现
│       │   └── EventStore.h/cpp               # 事件存储
│       │
│       └── Persistence/                       # 持久化（可选）
│           ├── Serialization.h/cpp            # 序列化
│           └── StateSnapshot.h/cpp            # 状态快照
│
├── tests/                                      # 测试
│   ├── Domain/                                # 领域层测试
│   │   ├── Entities/
│   │   ├── Services/
│   │   └── ValueObjects/
│   │
│   ├── Application/                           # 应用层测试
│   │   └── UseCases/
│   │
│   └── Infrastructure/                        # 基础设施测试
│       └── Repositories/
│
├── examples/                                   # 示例
│   ├── basic/                                 # 基础示例
│   ├── advanced/                              # 高级示例
│   └── real_world/                            # 真实场景
│
└── docs/                                       # 文档
    ├── ddd/                                   # DDD 文档
    │   ├── ubiquitous_language.md            # 通用语言
    │   ├── bounded_contexts.md               # 限界上下文
    │   └── domain_model.md                   # 领域模型
    │
    └── architecture/                          # 架构文档
        ├── layers.md                          # 分层说明
        ├── dependencies.md                    # 依赖关系
        └── patterns.md                        # 设计模式
```

## 🎯 DDD 核心概念映射

### 1. 限界上下文 (Bounded Contexts)

```
┌──────────────────────────────────────────────────────┐
│  UI Context (UI 上下文)                               │
│  - Window, Widget, Component                         │
│  - Layout, Style, Theme                             │
└──────────────────────────────────────────────────────┘
                     ↓ ↑
┌──────────────────────────────────────────────────────┐
│  Reactive Context (响应式上下文)                      │
│  - Signal, Computed, Observer                        │
│  - Dependency Tracking                              │
└──────────────────────────────────────────────────────┘
                     ↓ ↑
┌──────────────────────────────────────────────────────┐
│  Rendering Context (渲染上下文)                       │
│  - VirtualTree, Diff, Patch                         │
│  - Platform Abstraction                             │
└──────────────────────────────────────────────────────┘
```

### 2. 聚合 (Aggregates)

#### UITree Aggregate (UI树聚合根)
```cpp
// src/Domain/Aggregates/UITreeAggregate.h
#pragma once
#include "../Entities/Window.h"
#include "../Entities/Widget.h"
#include "../Services/VirtualTree/VNode.h"
#include <memory>
#include <vector>

namespace MapleUI::Domain::Aggregates {

// UI树聚合根 - 保证一致性边界
class UITreeAggregate {
private:
    // 聚合根 ID
    Entities::WindowId rootId_;
    
    // 根窗口实体
    std::shared_ptr<Entities::Window> rootWindow_;
    
    // 虚拟树表示
    std::shared_ptr<Services::VirtualTree::VNode> virtualTree_;
    
    // 脏标记（需要更新）
    bool isDirty_ = false;
    
    // 版本号（乐观锁）
    uint64_t version_ = 0;
    
public:
    explicit UITreeAggregate(std::shared_ptr<Entities::Window> window);
    
    // 聚合根 ID
    Entities::WindowId getId() const { return rootId_; }
    
    // 业务方法（保证一致性）
    void addWidget(std::shared_ptr<Entities::Widget> widget);
    void removeWidget(Entities::WidgetId widgetId);
    void updateWidget(std::shared_ptr<Entities::Widget> widget);
    
    // 批量操作（事务性）
    void batchUpdate(std::function<void(UITreeAggregate&)> operation);
    
    // 虚拟树操作
    std::shared_ptr<Services::VirtualTree::VNode> getVirtualTree() const;
    void rebuildVirtualTree();
    
    // 验证不变量
    bool isValid() const;
    
    // 领域事件
    std::vector<Events::DomainEvent> pullDomainEvents();
    
private:
    void markDirty();
    void incrementVersion();
    void validateInvariants();
    
    // 领域事件队列
    std::vector<Events::DomainEvent> domainEvents_;
    void addDomainEvent(Events::DomainEvent event);
};

} // namespace MapleUI::Domain::Aggregates
```

### 3. 实体 (Entities)

#### Window Entity (优化版)
```cpp
// src/Domain/Entities/Window.h
#pragma once
#include "EntityBase.h"
#include "WindowId.h"
#include "../ValueObjects/Rectangle.h"
#include "../ValueObjects/Style.h"
#include <string>
#include <vector>

namespace MapleUI::Domain::Entities {

// 窗口实体 - 具有身份标识
class Window : public EntityBase<WindowId> {
private:
    std::string title_;
    ValueObjects::Rectangle bounds_;
    ValueObjects::Style style_;
    
    // 窗口状态
    enum class State {
        Created,
        Shown,
        Hidden,
        Minimized,
        Maximized,
        Closed
    };
    State state_ = State::Created;
    
    // 窗口属性
    struct Properties {
        bool closable = true;
        bool resizable = true;
        bool minimizable = true;
        bool maximizable = true;
        bool alwaysOnTop = false;
    } properties_;
    
    // 子控件（由聚合管理）
    std::vector<WidgetId> widgetIds_;
    
public:
    Window(WindowId id, std::string title, ValueObjects::Rectangle bounds);
    
    // 业务方法
    void show();
    void hide();
    void minimize();
    void maximize();
    void close();
    
    void setTitle(std::string title);
    void setBounds(ValueObjects::Rectangle bounds);
    void setStyle(ValueObjects::Style style);
    
    // 查询方法
    const std::string& getTitle() const { return title_; }
    const ValueObjects::Rectangle& getBounds() const { return bounds_; }
    const ValueObjects::Style& getStyle() const { return style_; }
    bool isVisible() const { return state_ == State::Shown; }
    State getState() const { return state_; }
    
    // 控件管理（委托给聚合）
    void attachWidget(WidgetId widgetId);
    void detachWidget(WidgetId widgetId);
    const std::vector<WidgetId>& getWidgetIds() const { return widgetIds_; }
    
    // 验证
    bool validate() const override;
    
private:
    void ensureCanShow() const;
    void ensureCanClose() const;
};

} // namespace MapleUI::Domain::Entities
```

### 4. 值对象 (Value Objects)

#### Style Value Object
```cpp
// src/Domain/ValueObjects/Style.h
#pragma once
#include "Color.h"
#include "Font.h"
#include <optional>

namespace MapleUI::Domain::ValueObjects {

// 样式值对象 - 不可变
class Style {
private:
    std::optional<Color> backgroundColor_;
    std::optional<Color> foregroundColor_;
    std::optional<Font> font_;
    std::optional<int> borderWidth_;
    std::optional<Color> borderColor_;
    std::optional<int> borderRadius_;
    std::optional<int> padding_;
    std::optional<int> margin_;
    
public:
    Style() = default;
    
    // Builder 模式
    Style withBackgroundColor(Color color) const {
        Style newStyle = *this;
        newStyle.backgroundColor_ = color;
        return newStyle;
    }
    
    Style withForegroundColor(Color color) const {
        Style newStyle = *this;
        newStyle.foregroundColor_ = color;
        return newStyle;
    }
    
    Style withFont(Font font) const {
        Style newStyle = *this;
        newStyle.font_ = font;
        return newStyle;
    }
    
    // 查询方法
    std::optional<Color> getBackgroundColor() const { return backgroundColor_; }
    std::optional<Color> getForegroundColor() const { return foregroundColor_; }
    std::optional<Font> getFont() const { return font_; }
    
    // 值对象相等性
    bool operator==(const Style& other) const {
        return backgroundColor_ == other.backgroundColor_ &&
               foregroundColor_ == other.foregroundColor_ &&
               font_ == other.font_ &&
               borderWidth_ == other.borderWidth_ &&
               borderColor_ == other.borderColor_ &&
               borderRadius_ == other.borderRadius_ &&
               padding_ == other.padding_ &&
               margin_ == other.margin_;
    }
    
    // 合并样式
    Style merge(const Style& other) const;
};

} // namespace MapleUI::Domain::ValueObjects
```

### 5. 领域服务 (Domain Services)

#### ReactiveEngine Domain Service
```cpp
// src/Domain/Services/Reactive/IReactiveEngine.h
#pragma once
#include <memory>
#include <functional>

namespace MapleUI::Domain::Services::Reactive {

// 响应式引擎领域服务接口
class IReactiveEngine {
public:
    virtual ~IReactiveEngine() = default;
    
    // 创建响应式信号
    template<typename T>
    std::shared_ptr<Signal<T>> createSignal(T initialValue) = 0;
    
    // 创建计算属性
    template<typename T>
    std::shared_ptr<Computed<T>> createComputed(std::function<T()> computation) = 0;
    
    // 批量更新
    virtual void batchUpdate(std::function<void()> updates) = 0;
    
    // 追踪依赖
    virtual void trackDependency(void* dependent, void* dependency) = 0;
    
    // 触发更新
    virtual void triggerUpdate(void* source) = 0;
};

} // namespace MapleUI::Domain::Services::Reactive
```

## 🔄 完整的 DDD 工作流程

```cpp
// main.cpp - DDD 风格的应用程序
#include "MapleUI_DDD.h"

using namespace MapleUI;

int main() {
    // 1. 基础设施层 - 创建仓储和服务
    auto windowRepo = std::make_shared<Infrastructure::Repositories::InMemoryWindowRepository>();
    auto widgetRepo = std::make_shared<Infrastructure::Repositories::InMemoryWidgetRepository>();
    
    // 2. 领域服务
    auto reactiveEngine = std::make_shared<Infrastructure::Services::ReactiveEngineImpl>();
    auto virtualTreeEngine = std::make_shared<Infrastructure::Services::VirtualTreeEngineImpl>();
    auto layoutEngine = std::make_shared<Infrastructure::Services::LayoutEngineImpl>();
    
    // 3. 平台适配器
    auto platformRenderer = Infrastructure::Platform::PlatformFactory::createRenderer();
    
    // 4. 应用服务
    auto uiService = std::make_shared<Application::Services::UIApplicationService>(
        windowRepo,
        widgetRepo,
        reactiveEngine,
        virtualTreeEngine,
        platformRenderer
    );
    
    // 5. 用例
    auto createWindowUseCase = std::make_shared<Application::UseCases::CreateWindowUseCase>(uiService);
    auto addWidgetUseCase = std::make_shared<Application::UseCases::AddWidgetUseCase>(uiService);
    
    // 6. 表现层 - UI Facade（简化接口）
    auto uiFacade = std::make_shared<Presentation::UIFacade>(
        createWindowUseCase,
        addWidgetUseCase,
        reactiveEngine
    );
    
    // 7. 使用声明式 API
    using namespace Presentation::Declarative;
    
    auto count = reactiveEngine->createSignal<int>(0);
    
    auto ui = Window()
        .title("MapleUI DDD Demo")
        .size(500, 400)
        .child(
            Column()
                .spacing(20)
                .children({
                    Label()
                        .text("Counter: ")
                        .bind(count, [](int c) { return "Count: " + std::to_string(c); }),
                    
                    Button()
                        .text("Increment")
                        .onClick([count, uiFacade]() {
                            // 通过用例更新状态
                            count->set(count->get() + 1);
                            uiFacade->requestRender();
                        })
                })
        );
    
    // 8. 运行应用
    return uiFacade->run(ui);
}
```

## 📋 DDD 最佳实践

### 1. 依赖规则
```
Presentation → Application → Domain ← Infrastructure
     ↓              ↓            ↑
     └──────────────┴────────────┘
```

### 2. 聚合设计规则
- 一个聚合一个仓储
- 通过 ID 引用其他聚合
- 小聚合优于大聚合
- 聚合内保证一致性

### 3. 领域事件使用
- 聚合状态改变时发布事件
- 异步处理副作用
- 解耦不同聚合

### 4. 值对象不变性
- 所有值对象不可变
- 使用 Builder 模式创建
- 相等性基于值

这个优化的 DDD 架构保持了：
- ✅ **声明式 UI** 的简洁性
- ✅ **响应式系统** 的自动化
- ✅ **DDD 原则** 的严谨性
- ✅ **高性能** 的优化策略

需要我继续实现具体的代码吗？
