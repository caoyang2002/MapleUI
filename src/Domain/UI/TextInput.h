

// // src/Domain/UI/TextInput.h
// #pragma once
// #include "Widget.h"
// #include <string>
// #include <functional>

// namespace MapleUI::Domain::UI {

// class TextInput : public Widget {
// private:
//     std::string text_;
//     std::string placeholder_;
//     bool editable_;
//     std::function<void(const std::string&)> changeHandler_;

// public:
//     TextInput(const ValueObjects::Rectangle& bounds)
//         : Widget(WidgetType::TextInput, bounds)
//         , editable_(true)
//     {}

//     const std::string& getText() const { return text_; }
//     void setText(const std::string& text) {
//         text_ = text;
//         if (changeHandler_) {
//             changeHandler_(text_);
//         }
//     }

//     const std::string& getPlaceholder() const { return placeholder_; }
//     void setPlaceholder(const std::string& placeholder) {
//         placeholder_ = placeholder;
//     }

//     bool isEditable() const { return editable_; }
//     void setEditable(bool editable) { editable_ = editable; }

//     void setOnChange(std::function<void(const std::string&)> handler) {
//         changeHandler_ = handler;
//     }

//     void render() override {
//         // Rendering handled by platform
//     }
// };

// } // namespace MapleUI::Domain::UI
