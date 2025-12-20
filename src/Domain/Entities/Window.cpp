

// ============================================================================
// src/Domain/Entities/Window.cpp
// ============================================================================
#include "Window.h"
#include "../Events/WindowEvent.h"
#include <algorithm>

namespace MapleUI::Domain::Entities {

Window::Window(WindowId id, std::string title, ValueObjects::Rectangle bounds)
    : EntityBase(id)
    , title_(std::move(title))
    , bounds_(bounds)
    , state_(State::Created)
{
    if (title_.empty()) {
        throw std::invalid_argument("Window title cannot be empty");
    }
    validateBounds(bounds);
}

void Window::show() {
    ensureNotClosed();
    if (state_ == State::Shown) return;

    state_ = State::Shown;
    incrementVersion();
    addDomainEvent(std::make_shared<Events::WindowShownEvent>(getEntityId()));

}

void Window::hide() {
    ensureNotClosed();
    if (state_ == State::Hidden) return;

    state_ = State::Hidden;
    incrementVersion();
    addDomainEvent(std::make_shared<Events::WindowHiddenEvent>(getEntityId()));
}

void Window::minimize() {
    ensureNotClosed();
    if (!properties_.minimizable) {
        throw std::logic_error("Window is not minimizable");
    }

    state_ = State::Minimized;
    incrementVersion();
    addDomainEvent(std::make_shared<Events::WindowMinimizedEvent>(getEntityId()));
}

void Window::maximize() {
    ensureNotClosed();
    if (!properties_.maximizable) {
        throw std::logic_error("Window is not maximizable");
    }

    state_ = State::Maximized;
    incrementVersion();
    addDomainEvent(std::make_shared<Events::WindowMaximizedEvent>(getEntityId()));
}

void Window::close() {
    if (!properties_.closable) {
        throw std::logic_error("Window is not closable");
    }

    state_ = State::Closed;
    incrementVersion();
    addDomainEvent(std::make_shared<Events::WindowClosedEvent>(getEntityId()));
}

void Window::setTitle(std::string title) {
    ensureNotClosed();
    if (title.empty()) {
        throw std::invalid_argument("Window title cannot be empty");
    }

    if (title_ != title) {
        auto oldTitle = title_;
        title_ = std::move(title);
        incrementVersion();
        addDomainEvent(std::make_shared<Events::WindowTitleChangedEvent>(
            getEntityId(), oldTitle, title_));
    }
}

void Window::setBounds(ValueObjects::Rectangle bounds) {
    ensureNotClosed();
    validateBounds(bounds);

    if (bounds_ != bounds) {
        auto oldBounds = bounds_;
        bounds_ = bounds;
        incrementVersion();
        addDomainEvent(std::make_shared<Events::WindowBoundsChangedEvent>(
            getEntityId(), oldBounds, bounds_));
    }
}

void Window::setStyle(ValueObjects::Style style) {
    ensureNotClosed();
    if (style_ != style) {
        style_ = std::move(style);
        incrementVersion();
    }
}

void Window::setProperties(Properties properties) {
    ensureNotClosed();
    if (!(properties_ == properties)) {
        properties_ = properties;
        incrementVersion();
    }
}

void Window::attachWidget(WidgetId widgetId) {
    ensureNotClosed();

    auto it = std::find(widgetIds_.begin(), widgetIds_.end(), widgetId);
    if (it == widgetIds_.end()) {
        widgetIds_.push_back(widgetId);
        incrementVersion();
        addDomainEvent(std::make_shared<Events::WidgetAttachedEvent>(getEntityId(), widgetId));
    }
}

void Window::detachWidget(WidgetId widgetId) {
    ensureNotClosed();

    auto it = std::find(widgetIds_.begin(), widgetIds_.end(), widgetId);
    if (it != widgetIds_.end()) {
        widgetIds_.erase(it);
        incrementVersion();
        addDomainEvent(std::make_shared<Events::WidgetDetachedEvent>(getEntityId(), widgetId));
    }
}

bool Window::validate() const {
    return !title_.empty() &&
           bounds_.size.isValid() &&
           state_ != State::Closed;
}

void Window::ensureNotClosed() const {
    if (state_ == State::Closed) {
        throw std::logic_error("Cannot operate on a closed window");
    }
}

void Window::validateBounds(const ValueObjects::Rectangle& bounds) const {
    if (!bounds.size.isValid()) {
        throw std::invalid_argument("Invalid window bounds");
    }

    if (bounds.size.width < 100 || bounds.size.height < 100) {
        throw std::invalid_argument("Window size too small (min 100x100)");
    }

    if (bounds.size.width > 10000 || bounds.size.height > 10000) {
        throw std::invalid_argument("Window size too large (max 10000x10000)");
    }
}

} // namespace MapleUI::Domain::Entities
