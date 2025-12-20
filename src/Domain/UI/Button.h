

// // src/Domain/UI/Button.h
// #pragma once
// #include "Widget.h"
// #include <string>
// #include <functional>

// namespace MapleUI::Domain::UI {

// class Button : public Widget {
// private:
//     std::string title_;
//     std::function<void()> clickHandler_;
//     int clickCount_;

// public:
//     Button(const ValueObjects::Rectangle& bounds, const std::string& title)
//         : Widget(WidgetType::Button, bounds)
//         , title_(title)
//         , clickCount_(0)
//     {}

//     const std::string& getTitle() const { return title_; }
//     void setTitle(const std::string& title) { title_ = title; }

//     int getClickCount() const { return clickCount_; }

//     void setOnClick(std::function<void()> handler) {
//         clickHandler_ = handler;
//     }

//     void click() {
//         if (enabled_ && clickHandler_) {
//             clickCount_++;
//             clickHandler_();
//         }
//     }

//     void render() override {
//         // Rendering handled by platform
//     }
// };

// } // namespace MapleUI::Domain::UI
