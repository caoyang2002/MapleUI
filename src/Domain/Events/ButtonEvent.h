

// // src/Domain/Events/ButtonEvent.h
// #pragma once
// #include "Event.h"
// #include <memory>

// namespace MapleUI::Domain::UI {
//     class Button;
// }

// namespace MapleUI::Domain::Events {

//     class ButtonClickedEvent : public Event {
//         private:
//         std::weak_ptr<UI::Button> button_;
//         int clickCount_;

//         public:
//         ButtonClickedEvent(std::shared_ptr<UI::Button> button, int count)
//         : Event(EventType::ButtonClicked)
//         , button_(button)
//         , clickCount_(count)
//         {}

//         std::shared_ptr<UI::Button> getButton() const { return button_.lock(); }
//         int getClickCount() const { return clickCount_; }
//     };

// } // namespace MapleUI::Domain::Events
