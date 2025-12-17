// src/Infrastructure/Platform/MacOS/MacOSPlatformWindow.h
#pragma once
#include "../../../Domain/Services/IPlatformWindow.h"
#include "../../../Domain/Services/IEventLoop.h"
#include "../../../Domain/Events/EventDispatcher.h"
#include "../../../Domain/UI/Button.h"
#include "../../../Domain/UI/Label.h"
#include <unordered_map>

#ifdef __OBJC__
@class NSWindow;
@class NSButton;
@class NSTextField;
@class MacOSWindowDelegate;
#else
typedef void NSWindow;
typedef void NSButton;
typedef void NSTextField;
typedef void MacOSWindowDelegate;
#endif

namespace MapleUI::Infrastructure::Platform {

class MacOSPlatformWindow : public Domain::Services::IPlatformWindow,
                             public Domain::Services::IEventLoop {
private:
    struct WindowData {
        NSWindow* nsWindow;
        MacOSWindowDelegate* delegate;
        std::unordered_map<std::shared_ptr<Domain::UI::Widget>, void*> widgetMap;
    };

    std::unordered_map<Domain::Entities::WindowId, WindowData> windows_;
    std::shared_ptr<Domain::Events::EventDispatcher> eventDispatcher_;
    bool running_;

public:
    explicit MacOSPlatformWindow(std::shared_ptr<Domain::Events::EventDispatcher> dispatcher);
    ~MacOSPlatformWindow();

    // IPlatformWindow implementation
    void create(const Domain::Entities::Window& window) override;
    void show(Domain::Entities::WindowId id) override;
    void hide(Domain::Entities::WindowId id) override;
    void close(Domain::Entities::WindowId id) override;
    void setTitle(Domain::Entities::WindowId id, const std::string& title) override;
    void setBounds(Domain::Entities::WindowId id, const Domain::ValueObjects::Rectangle& bounds) override;
    void center(Domain::Entities::WindowId id) override;

    void addWidget(Domain::Entities::WindowId windowId, std::shared_ptr<Domain::UI::Widget> widget) override;
    void updateWidget(Domain::Entities::WindowId windowId, std::shared_ptr<Domain::UI::Widget> widget) override;
    void removeWidget(Domain::Entities::WindowId windowId, std::shared_ptr<Domain::UI::Widget> widget) override;

    // IEventLoop implementation
    void run() override;
    void stop() override;
    bool isRunning() const override { return running_; }
    void runOnMainThread(std::function<void()> task) override;

private:
    NSWindow* findNSWindow(Domain::Entities::WindowId id);
    void* createNativeWidget(Domain::Entities::WindowId windowId, std::shared_ptr<Domain::UI::Widget> widget);
    void updateNativeButton(NSButton* button, std::shared_ptr<Domain::UI::Button> btnWidget);
    void updateNativeLabel(NSTextField* label, std::shared_ptr<Domain::UI::Label> labelWidget);
};

} // namespace MapleUI::Infrastructure::Platform
