

// src/Domain/Entities/Window.h
#pragma once
#include <string>
#include <memory>
#include <vector>
#include "../ValueObjects/Rectangle.h"
#include "../ValueObjects/Position.h"
#include "../ValueObjects/Size.h"
#include "WindowId.h"

namespace MapleUI::Domain::UI {
    class Widget;
}

namespace MapleUI::Domain::Entities {

class Window {
private:
    WindowId id_;
    std::string title_;
    ValueObjects::Rectangle bounds_;
    bool visible_;
    bool closable_;
    bool resizable_;
    bool minimizable_;
    std::vector<std::shared_ptr<UI::Widget>> widgets_;

public:
    Window(WindowId id, const std::string& title, const ValueObjects::Rectangle& bounds);

    // Getters
    WindowId getId() const { return id_; }
    const std::string& getTitle() const { return title_; }
    const ValueObjects::Rectangle& getBounds() const { return bounds_; }
    bool isVisible() const { return visible_; }
    bool isClosable() const { return closable_; }
    bool isResizable() const { return resizable_; }
    bool isMinimizable() const { return minimizable_; }

    // Setters (Domain logic)
    void setTitle(const std::string& title);
    void setBounds(const ValueObjects::Rectangle& bounds);
    void setVisible(bool visible);
    void setClosable(bool closable);
    void setResizable(bool resizable);
    void setMinimizable(bool minimizable);

    // Widget management
    void addWidget(std::shared_ptr<UI::Widget> widget);
    void removeWidget(std::shared_ptr<UI::Widget> widget);
    const std::vector<std::shared_ptr<UI::Widget>>& getWidgets() const;

    // Domain behaviors
    void show();
    void hide();
    void center();
    void resize(const ValueObjects::Size& newSize);
    void move(const ValueObjects::Position& newPosition);
};

} // namespace MapleUI::Domain::Entities
