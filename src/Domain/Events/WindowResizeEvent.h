// ============================================================================
// 第一部分: Domain 层 - 窗口大小变化事件
// src/Domain/Events/WindowResizeEvent.h
// ============================================================================
#pragma once
#include "WidgetEvents.h"  // 使用现有的 DomainEvent 基类
#include "../Entities/WindowId.h"
#include "../ValueObjects/Size.h"

namespace MapleUI::Domain::Events {

class WindowResizeEvent : public DomainEvent {
private:
    Entities::WindowId windowId_;
    ValueObjects::Size oldSize_;
    ValueObjects::Size newSize_;

public:
    WindowResizeEvent(
        Entities::WindowId windowId,
        ValueObjects::Size oldSize,
        ValueObjects::Size newSize
    ) : DomainEvent("WindowResize")
      , windowId_(windowId)
      , oldSize_(oldSize)
      , newSize_(newSize)
    {}

    Entities::WindowId getWindowId() const { return windowId_; }
    ValueObjects::Size getOldSize() const { return oldSize_; }
    ValueObjects::Size getNewSize() const { return newSize_; }

    std::string toString() const {
        return "WindowResizeEvent{window=" +
               std::to_string(windowId_.value()) +
               ", " + std::to_string(oldSize_.width) + "x" +
               std::to_string(oldSize_.height) + " -> " +
               std::to_string(newSize_.width) + "x" +
               std::to_string(newSize_.height) + "}";
    }
};

} // namespace MapleUI::Domain::Events
