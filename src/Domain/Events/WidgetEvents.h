
// ============================================================================
//  src/Domain/Events/WidgetEvents.h
// ============================================================================
#pragma once
#include "../Entities/WidgetId.h"
#include "../Entities/WindowId.h"
#include <string>
#include <any>
#include <chrono>
#include <cstdint>

namespace MapleUI::Domain::Events {

// ============================================================================
// 基础领域事件（唯一定义）
// ============================================================================
class DomainEvent {
protected:
    std::chrono::system_clock::time_point occurredAt_;
       std::string eventType_;  // 添加事件类型成员

public:
    DomainEvent() : occurredAt_(std::chrono::system_clock::now()) {}

    // 带事件类型的构造函数
        DomainEvent(std::string eventType)
            : eventType_(std::move(eventType))
            , occurredAt_(std::chrono::system_clock::now()) {}


    virtual ~DomainEvent() = default;

    std::chrono::system_clock::time_point occurredAt() const {
        return occurredAt_;
    }
};

// ============================================================================
// Widget 相关事件
// ============================================================================

// Widget 属性变化事件
class WidgetPropertyChanged : public DomainEvent {
private:
    Entities::WindowId windowId_;
    Entities::WidgetId widgetId_;
    std::string propertyName_;
    std::any newValue_;

public:
    WidgetPropertyChanged(
        Entities::WindowId windowId,
        Entities::WidgetId widgetId,
        std::string propertyName,
        std::any newValue
    ) : windowId_(windowId)
      , widgetId_(widgetId)
      , propertyName_(std::move(propertyName))
      , newValue_(std::move(newValue))
    {}

    Entities::WindowId getWindowId() const { return windowId_; }
    Entities::WidgetId getWidgetId() const { return widgetId_; }
    const std::string& getPropertyName() const { return propertyName_; }
    const std::any& getNewValue() const { return newValue_; }
};

// ============================================================================
// Window 相关事件
// ============================================================================

// Window 需要重新渲染事件
class WindowNeedsRender : public DomainEvent {
private:
    Entities::WindowId windowId_;

public:
    explicit WindowNeedsRender(Entities::WindowId windowId)
        : windowId_(windowId) {}

    Entities::WindowId getWindowId() const { return windowId_; }
};

// Window 显示事件
class WindowShownEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;

public:
    explicit WindowShownEvent(Entities::WindowId id)
        : windowId_(id) {}

    Entities::WindowId getWindowId() const { return windowId_; }
};

// Window 关闭事件
class WindowClosedEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;

public:
    explicit WindowClosedEvent(Entities::WindowId id)
        : windowId_(id) {}

    Entities::WindowId getWindowId() const { return windowId_; }
};

// Widget 添加到树事件
class WidgetAddedToTreeEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;
    Entities::WidgetId widgetId_;

public:
    WidgetAddedToTreeEvent(Entities::WindowId windowId, Entities::WidgetId widgetId)
        : windowId_(windowId), widgetId_(widgetId) {}

    Entities::WindowId getWindowId() const { return windowId_; }
    Entities::WidgetId getWidgetId() const { return widgetId_; }
};

} // namespace MapleUI::Domain::Events
