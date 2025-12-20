

// ============================================================================
// 步骤 3: 简化 src/Domain/Events/WindowEvent.h（删除重复定义）
// ============================================================================
#pragma once
#include "WidgetEvents.h"  // 🔧 只包含 WidgetEvents.h
#include "../Entities/WindowId.h"
#include "../Entities/WidgetId.h"
#include "../ValueObjects/Rectangle.h"
#include <string>

namespace MapleUI::Domain::Events {

// 只保留 WidgetEvents.h 中没有定义的特殊事件

// Window 隐藏事件
class WindowHiddenEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;

public:
    explicit WindowHiddenEvent(Entities::WindowId id)
        : windowId_(id) {}

    Entities::WindowId getWindowId() const { return windowId_; }
};

// Window 最小化事件
class WindowMinimizedEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;

public:
    explicit WindowMinimizedEvent(Entities::WindowId id)
        : windowId_(id) {}

    Entities::WindowId getWindowId() const { return windowId_; }
};

// Window 最大化事件
class WindowMaximizedEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;

public:
    explicit WindowMaximizedEvent(Entities::WindowId id)
        : windowId_(id) {}

    Entities::WindowId getWindowId() const { return windowId_; }
};

// Window 标题改变事件
class WindowTitleChangedEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;
    std::string oldTitle_;
    std::string newTitle_;

public:
    WindowTitleChangedEvent(
        Entities::WindowId id,
        std::string oldTitle,
        std::string newTitle
    ) : windowId_(id)
      , oldTitle_(std::move(oldTitle))
      , newTitle_(std::move(newTitle))
    {}

    Entities::WindowId getWindowId() const { return windowId_; }
    const std::string& getOldTitle() const { return oldTitle_; }
    const std::string& getNewTitle() const { return newTitle_; }
};

// Window 边界改变事件
class WindowBoundsChangedEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;
    ValueObjects::Rectangle oldBounds_;
    ValueObjects::Rectangle newBounds_;

public:
    WindowBoundsChangedEvent(
        Entities::WindowId id,
        ValueObjects::Rectangle oldBounds,
        ValueObjects::Rectangle newBounds
    ) : windowId_(id)
      , oldBounds_(oldBounds)
      , newBounds_(newBounds)
    {}

    Entities::WindowId getWindowId() const { return windowId_; }
    const ValueObjects::Rectangle& getOldBounds() const { return oldBounds_; }
    const ValueObjects::Rectangle& getNewBounds() const { return newBounds_; }
};

// Widget 附加事件
class WidgetAttachedEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;
    Entities::WidgetId widgetId_;

public:
    WidgetAttachedEvent(Entities::WindowId windowId, Entities::WidgetId widgetId)
        : windowId_(windowId), widgetId_(widgetId) {}

    Entities::WindowId getWindowId() const { return windowId_; }
    Entities::WidgetId getWidgetId() const { return widgetId_; }
};

// Widget 分离事件
class WidgetDetachedEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;
    Entities::WidgetId widgetId_;

public:
    WidgetDetachedEvent(Entities::WindowId windowId, Entities::WidgetId widgetId)
        : windowId_(windowId), widgetId_(widgetId) {}

    Entities::WindowId getWindowId() const { return windowId_; }
    Entities::WidgetId getWidgetId() const { return widgetId_; }
};

// Widget 从树移除事件
class WidgetRemovedFromTreeEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;
    Entities::WidgetId widgetId_;

public:
    WidgetRemovedFromTreeEvent(Entities::WindowId windowId, Entities::WidgetId widgetId)
        : windowId_(windowId), widgetId_(widgetId) {}

    Entities::WindowId getWindowId() const { return windowId_; }
    Entities::WidgetId getWidgetId() const { return widgetId_; }
};

} // namespace MapleUI::Domain::Events

// ============================================================================
// 步骤 4: 删除重复文件
// ============================================================================
// 需要手动删除以下文件（如果存在）：
// - src/Domain/Common/DomainEvent.h
// - src/Domain/Events/DomainEvent.h（旧版本）
//
// 命令：
// rm -f src/Domain/Common/DomainEvent.h
// rm -f src/Domain/Events/DomainEvent.h.backup  # 如果之前备份了

// ============================================================================
// 步骤 5: 验证所有包含的头文件
// ============================================================================
// 确保以下文件正确包含 WidgetEvents.h：
// - src/Domain/Common/EntityBase.h  ✅
// - src/Domain/Events/WindowEvent.h  ✅
// - src/Domain/Services/EventBus.h  ✅
// - src/Application/Services/ReactiveUIService.h  ✅
// - src/Presentation/UIFacade.h  ✅
