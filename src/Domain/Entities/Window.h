// ============================================================================
// src/Domain/Entities/Window.h
// ============================================================================
#pragma once
#include "../Common/EntityBase.h"
#include "../ValueObjects/Rectangle.h"
#include "../ValueObjects/Style.h"
#include "WindowId.h"
#include "WidgetId.h"
#include <string>
#include <vector>
#include <stdexcept>

namespace MapleUI::Domain::Entities {

class Window : public Common::EntityBase<WindowId> {
public:
    enum class State {
        Created,
        Shown,
        Hidden,
        Minimized,
        Maximized,
        Closed
    };

    struct Properties {
        bool closable = true;
        bool resizable = true;
        bool minimizable = true;
        bool maximizable = true;
        bool alwaysOnTop = false;

        bool operator==(const Properties& other) const {
            return closable == other.closable &&
                   resizable == other.resizable &&
                   minimizable == other.minimizable &&
                   maximizable == other.maximizable &&
                   alwaysOnTop == other.alwaysOnTop;
        }
    };

private:
    std::string title_;
    ValueObjects::Rectangle bounds_;
    ValueObjects::Style style_;
    State state_;
    Properties properties_;
    std::vector<WidgetId> widgetIds_;

public:
    Window(WindowId id, std::string title, ValueObjects::Rectangle bounds);

    // Business methods
    void show();
    void hide();
    void minimize();
    void maximize();
    void close();

    void setTitle(std::string title);
    void setBounds(ValueObjects::Rectangle bounds);
    void setStyle(ValueObjects::Style style);
    void setProperties(Properties properties);

    // Query methods
    const std::string& getTitle() const { return title_; }
    const ValueObjects::Rectangle& getBounds() const { return bounds_; }
    const ValueObjects::Style& getStyle() const { return style_; }
    State getState() const { return state_; }
    const Properties& getProperties() const { return properties_; }
    const std::vector<WidgetId>& getWidgetIds() const { return widgetIds_; }

    bool isVisible() const { return state_ == State::Shown; }
    bool isClosed() const { return state_ == State::Closed; }
    bool isMinimized() const { return state_ == State::Minimized; }
    bool isMaximized() const { return state_ == State::Maximized; }

    // Widget management
    void attachWidget(WidgetId widgetId);
    void detachWidget(WidgetId widgetId);

    // Validation
    bool validate() const override;

private:
    void ensureNotClosed() const;
    void validateBounds(const ValueObjects::Rectangle& bounds) const;
};

} // namespace MapleUI::Domain::Entities
