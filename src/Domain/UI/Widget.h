// // src/Domain/UI/Widget.h
// #pragma once
// #include <memory>
// #include <functional>
// #include "../ValueObjects/Rectangle.h"
// #include "../ValueObjects/Position.h"

// namespace MapleUI::Domain::UI {

// enum class WidgetType {
//     Button,
//     Label,
//     TextInput,
//     Canvas
// };

// class Widget {
// protected:
//     ValueObjects::Rectangle bounds_;
//     bool visible_;
//     bool enabled_;
//     WidgetType type_;

// public:
//     Widget(WidgetType type, const ValueObjects::Rectangle& bounds)
//         : bounds_(bounds), visible_(true), enabled_(true), type_(type) {}

//     virtual ~Widget() = default;

//     WidgetType getType() const { return type_; }
//     const ValueObjects::Rectangle& getBounds() const { return bounds_; }
//     bool isVisible() const { return visible_; }
//     bool isEnabled() const { return enabled_; }

//     void setBounds(const ValueObjects::Rectangle& bounds) { bounds_ = bounds; }
//     void setVisible(bool visible) { visible_ = visible; }
//     void setEnabled(bool enabled) { enabled_ = enabled; }

//     virtual void render() = 0;
// };

// } // namespace MapleUI::Domain::UI
