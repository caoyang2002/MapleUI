

// ============================================================================
// src/Domain/Events/WindowEvent.h
// ============================================================================
#pragma once
#include <variant>
#include <memory>
#include "../Entities/WindowId.h"
#include "../ValueObjects/Size.h"
#include "../ValueObjects/Position.h"

namespace UILib::Domain::Events {

enum class EventType {
    Created,
    Closed,
    Resized,
    Moved,
    FocusGained,
    FocusLost,
    Minimized,
    Maximized,
    Restored
};

struct WindowCreatedEvent {
    WindowId window_id;
    WindowSize size;
    WindowPosition position;
};

struct WindowClosedEvent {
    WindowId window_id;
};

struct WindowResizedEvent {
    WindowId window_id;
    WindowSize old_size;
    WindowSize new_size;
};

struct WindowMovedEvent {
    WindowId window_id;
    WindowPosition old_position;
    WindowPosition new_position;
};

struct WindowFocusEvent {
    WindowId window_id;
    bool gained;
};

using WindowEvent = std::variant<
    WindowCreatedEvent,
    WindowClosedEvent,
    WindowResizedEvent,
    WindowMovedEvent,
    WindowFocusEvent
>;

} // namespace UILib::Domain::Events
