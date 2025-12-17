

// src/Domain/Events/WindowEvent.h
#pragma once
#include "Event.h"
#include "../Entities/WindowId.h"
#include "../ValueObjects/Size.h"
#include "../ValueObjects/Position.h"

namespace MapleUI::Domain::Events {

class WindowEvent : public Event {
protected:
    Entities::WindowId windowId_;

public:
    WindowEvent(EventType type, Entities::WindowId windowId)
        : Event(type), windowId_(windowId)
    {}

    Entities::WindowId getWindowId() const { return windowId_; }
};

class WindowCreatedEvent : public WindowEvent {
public:
    explicit WindowCreatedEvent(Entities::WindowId windowId)
        : WindowEvent(EventType::WindowCreated, windowId)
    {}
};

class WindowClosedEvent : public WindowEvent {
public:
    explicit WindowClosedEvent(Entities::WindowId windowId)
        : WindowEvent(EventType::WindowClosed, windowId)
    {}
};

class WindowResizedEvent : public WindowEvent {
private:
    ValueObjects::Size newSize_;

public:
    WindowResizedEvent(Entities::WindowId windowId, const ValueObjects::Size& size)
        : WindowEvent(EventType::WindowResized, windowId)
        , newSize_(size)
    {}

    const ValueObjects::Size& getNewSize() const { return newSize_; }
};

class WindowMovedEvent : public WindowEvent {
private:
    ValueObjects::Position newPosition_;

public:
    WindowMovedEvent(Entities::WindowId windowId, const ValueObjects::Position& pos)
        : WindowEvent(EventType::WindowMoved, windowId)
        , newPosition_(pos)
    {}

    const ValueObjects::Position& getNewPosition() const { return newPosition_; }
};

} // namespace MapleUI::Domain::Events
