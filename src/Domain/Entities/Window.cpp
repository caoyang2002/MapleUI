

// src/Domain/Entities/Window.cpp
#include "Window.h"

namespace MapleUI::Domain::Entities {

Window::Window(WindowId id, const std::string& title, const ValueObjects::Rectangle& bounds)
    : id_(id)
    , title_(title)
    , bounds_(bounds)
    , visible_(false)
    , closable_(true)
    , resizable_(true)
    , minimizable_(true)
{}

void Window::setTitle(const std::string& title) {
    title_ = title;
}

void Window::setBounds(const ValueObjects::Rectangle& bounds) {
    if (bounds.size.isValid()) {
        bounds_ = bounds;
    }
}

void Window::setVisible(bool visible) {
    visible_ = visible;
}

void Window::setClosable(bool closable) {
    closable_ = closable;
}

void Window::setResizable(bool resizable) {
    resizable_ = resizable;
}

void Window::setMinimizable(bool minimizable) {
    minimizable_ = minimizable;
}

void Window::addWidget(std::shared_ptr<UI::Widget> widget) {
    widgets_.push_back(widget);
}

void Window::removeWidget(std::shared_ptr<UI::Widget> widget) {
    widgets_.erase(
        std::remove(widgets_.begin(), widgets_.end(), widget),
        widgets_.end()
    );
}

const std::vector<std::shared_ptr<UI::Widget>>& Window::getWidgets() const {
    return widgets_;
}

void Window::show() {
    visible_ = true;
}

void Window::hide() {
    visible_ = false;
}

void Window::center() {
    // Logic for centering will be handled by platform implementation
}

void Window::resize(const ValueObjects::Size& newSize) {
    if (resizable_ && newSize.isValid()) {
        bounds_.size = newSize;
    }
}

void Window::move(const ValueObjects::Position& newPosition) {
    bounds_.position = newPosition;
}

} // namespace MapleUI::Domain::Entities
