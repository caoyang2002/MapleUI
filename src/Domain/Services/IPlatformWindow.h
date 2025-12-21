

// // src/Domain/Services/IPlatformWindow.h
// #pragma once
// #include <memory>
// #include "../Entities/Window.h"
// #include "../UI/Widget.h"
// #include "IEventLoop.h"

// namespace MapleUI::Domain::Services {

// class IPlatformWindow : public IEventLoop {  // 继承自 IEventLoop{
// public:
//     virtual ~IPlatformWindow() = default;

//     virtual void create(const Entities::Window& window) = 0;
//     virtual void show(Entities::WindowId id) = 0;
//     virtual void hide(Entities::WindowId id) = 0;
//     virtual void close(Entities::WindowId id) = 0;
//     virtual void setTitle(Entities::WindowId id, const std::string& title) = 0;
//     virtual void setBounds(Entities::WindowId id, const ValueObjects::Rectangle& bounds) = 0;
//     virtual void center(Entities::WindowId id) = 0;

//     // Widget management
//     virtual void addWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) = 0;
//     virtual void updateWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) = 0;
//     virtual void removeWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) = 0;
// };

// } // namespace MapleUI::Domain::Services
