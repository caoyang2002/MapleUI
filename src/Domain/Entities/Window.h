// ============================================================================
// src/Domain/Entities/Window.h
// ============================================================================
#pragma once
#include <memory>
#include <optional>
#include "WindowId.h"
#include "../ValueObjects/WindowTitle.h"
#include "../ValueObjects/Size.h"
#include "../ValueObjects/Position.h"
#include "Rectangle.h"
#include "../Events/WindowEvent.h"
#include "../Events/EventDispatcher.h"

namespace UILib::Domain {

enum class WindowState {
    Normal,
    Minimized,
    Maximized,
    Hidden,
    Closed
};

class Window {
private:
    Entities::WindowId id_;
    WindowTitle title_;
    WindowRectangle bounds_;
    WindowState state_;
    bool visible_;
    Events::EventDispatcher event_dispatcher_;

public:
    Window(WindowTitle title, WindowSize size, WindowPosition position = WindowPosition{100, 100})
        : id_{}
        , title_(std::move(title))
        , bounds_(position, size)
        , state_(WindowState::Hidden)
        , visible_(false)
    {}

    // 身份标识
    [[nodiscard]] const Entities::WindowId& id() const noexcept { return id_; }

    // 属性访问
    [[nodiscard]] const WindowTitle& title() const noexcept { return title_; }
    [[nodiscard]] const WindowRectangle& bounds() const noexcept { return bounds_; }
    [[nodiscard]] WindowSize size() const noexcept { return bounds_.size(); }
    [[nodiscard]] WindowPosition position() const noexcept { return bounds_.position(); }
    [[nodiscard]] WindowState state() const noexcept { return state_; }
    [[nodiscard]] bool is_visible() const noexcept { return visible_; }
    [[nodiscard]] bool is_closed() const noexcept { return state_ == WindowState::Closed; }

    // 业务方法
    void show() {
        if (!visible_ && state_ != WindowState::Closed) {
            visible_ = true;
            state_ = WindowState::Normal;

            event_dispatcher_.dispatch(Events::WindowCreatedEvent{
                .window_id = id_,
                .size = bounds_.size(),
                .position = bounds_.position()
            });
        }
    }

    void hide() {
        if (visible_) {
            visible_ = false;
            state_ = WindowState::Hidden;
        }
    }

    void close() {
        if (state_ != WindowState::Closed) {
            state_ = WindowState::Closed;
            visible_ = false;

            event_dispatcher_.dispatch(Events::WindowClosedEvent{
                .window_id = id_
            });
        }
    }

    void resize(WindowSize new_size) {
        if (state_ == WindowState::Closed) return;

        auto old_size = bounds_.size();
        bounds_ = WindowRectangle(bounds_.position(), new_size);

        event_dispatcher_.dispatch(Events::WindowResizedEvent{
            .window_id = id_,
            .old_size = old_size,
            .new_size = new_size
        });
    }

    void move(WindowPosition new_position) {
        if (state_ == WindowState::Closed) return;

        auto old_position = bounds_.position();
        bounds_ = WindowRectangle(new_position, bounds_.size());

        event_dispatcher_.dispatch(Events::WindowMovedEvent{
            .window_id = id_,
            .old_position = old_position,
            .new_position = new_position
        });
    }

    void minimize() {
        if (state_ == WindowState::Normal) {
            state_ = WindowState::Minimized;
        }
    }

    void maximize() {
        if (state_ == WindowState::Normal) {
            state_ = WindowState::Maximized;
        }
    }

    void restore() {
        if (state_ == WindowState::Minimized || state_ == WindowState::Maximized) {
            state_ = WindowState::Normal;
        }
    }

    void set_title(WindowTitle new_title) {
        title_ = std::move(new_title);
    }

    // 事件订阅
    template<typename Event>
    void subscribe_event(Events::EventHandler<Event> handler) {
        event_dispatcher_.subscribe(std::move(handler));
    }

    Events::EventDispatcher& event_dispatcher() { return event_dispatcher_; }
};

} // namespace UILib::Domain
