// src/Domain/Events/Event.h
#pragma once
#include <string>
#include <chrono>


namespace MapleUI::Domain::Events {

enum class EventType {
    WindowCreated,
    WindowClosed,
    WindowResized,
    WindowMoved,
    ButtonClicked,
    TextChanged,
    KeyPressed,
    KeyReleased,
    MouseMoved,
    MouseClicked
};

class Event {
protected:
    EventType type_;
    std::chrono::system_clock::time_point timestamp_;

public:
    explicit Event(EventType type)
        : type_(type)
        , timestamp_(std::chrono::system_clock::now())
    {}

    virtual ~Event() = default;

    EventType getType() const { return type_; }
    std::chrono::system_clock::time_point getTimestamp() const { return timestamp_; }
};

} // namespace MapleUI::Domain::Events
