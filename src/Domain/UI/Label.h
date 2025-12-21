// // src/Domain/UI/Label.h
// #pragma once
// #include "Widget.h"
// #include <string>

// namespace MapleUI::Domain::UI {

// enum class TextAlignment {
//     Left,
//     Center,
//     Right
// };

// class Label : public Widget {
// private:
//     std::string text_;
//     TextAlignment alignment_;
//     int fontSize_;

// public:
//     Label(const ValueObjects::Rectangle& bounds, const std::string& text)
//         : Widget(WidgetType::Label, bounds)
//         , text_(text)
//         , alignment_(TextAlignment::Center)
//         , fontSize_(14)
//     {}

//     const std::string& getText() const { return text_; }
//     void setText(const std::string& text) { text_ = text; }

//     TextAlignment getAlignment() const { return alignment_; }
//     void setAlignment(TextAlignment alignment) { alignment_ = alignment; }

//     int getFontSize() const { return fontSize_; }
//     void setFontSize(int size) { fontSize_ = size; }

//     void render() override {
//         // Rendering handled by platform
//     }
// };

// } // namespace MapleUI::Domain::UI
