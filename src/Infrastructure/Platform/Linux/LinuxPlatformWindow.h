// src/Infrastructure/Platform/Linux/LinuxPlatformWindow.h
#pragma once
#include "../../../Domain/Services/IPlatformWindow.h"
#include "../../../Domain/Services/IEventLoop.h"
#include "../../../Domain/Events/EventDispatcher.h"
#include <unordered_map>
#include <memory>
#include <queue>
#include <mutex>

#ifdef __linux__
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#endif

namespace MapleUI::Infrastructure::Platform {

class LinuxPlatformWindow : public Domain::Services::IPlatformWindow,
                             public Domain::Services::IEventLoop {
private:
    struct WidgetData {
        Window xWindow;
        std::shared_ptr<Domain::UI::Widget> widget;
        GC gc;
    };

    struct WindowData {
        Window xWindow;
        Domain::Entities::WindowId windowId;
        std::vector<WidgetData> widgets;
        Atom wmDeleteMessage;
    };

    Display* display_;
    int screen_;
    std::unordered_map<Domain::Entities::WindowId, WindowData> windows_;
    std::unordered_map<Window, Domain::Entities::WindowId> xWindowToWindowId_;
    std::unordered_map<Window, std::shared_ptr<Domain::UI::Widget>> xWindowToWidget_;
    std::shared_ptr<Domain::Events::EventDispatcher> eventDispatcher_;
    bool running_;

    // Thread-safe task queue
    std::queue<std::function<void()>> taskQueue_;
    std::mutex taskMutex_;

    // Atoms for window management
    Atom wmProtocols_;
    Atom wmDeleteWindow_;

    // Font
    XFontStruct* defaultFont_;

public:
    explicit LinuxPlatformWindow(std::shared_ptr<Domain::Events::EventDispatcher> dispatcher);
    ~LinuxPlatformWindow();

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
    Window findXWindow(Domain::Entities::WindowId id);
    void createNativeWidget(Domain::Entities::WindowId windowId, std::shared_ptr<Domain::UI::Widget> widget);
    void renderWidget(const WidgetData& widgetData);
    void renderButton(Window xWindow, GC gc, std::shared_ptr<Domain::UI::Button> button);
    void renderLabel(Window xWindow, GC gc, std::shared_ptr<Domain::UI::Label> label);
    void handleExposeEvent(Window xWindow);
    void handleButtonPress(const XButtonEvent& event);
    void processTasks();
};

} // namespace MapleUI::Infrastructure::Platform
