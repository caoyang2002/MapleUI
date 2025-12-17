// src/Infrastructure/Platform/Windows/WindowsPlatformWindow.h
#pragma once
#include "../../../Domain/Services/IPlatformWindow.h"
#include "../../../Domain/Services/IEventLoop.h"
#include "../../../Domain/Events/EventDispatcher.h"
#include <unordered_map>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#include <windowsx.h>
#endif

namespace MapleUI::Infrastructure::Platform {

class WindowsPlatformWindow : public Domain::Services::IPlatformWindow,
                               public Domain::Services::IEventLoop {
private:
    struct WindowData {
        HWND hwnd;
        WNDCLASSEXW wndClass;
        std::unordered_map<std::shared_ptr<Domain::UI::Widget>, HWND> widgetMap;
        Domain::Entities::WindowId windowId;
    };

    std::unordered_map<Domain::Entities::WindowId, WindowData> windows_;
    std::unordered_map<HWND, Domain::Entities::WindowId> hwndToWindowId_;
    std::shared_ptr<Domain::Events::EventDispatcher> eventDispatcher_;
    bool running_;
    static HINSTANCE hInstance_;
    static int windowClassCounter_;

    // Widget tracking for event handling
    std::unordered_map<HWND, std::shared_ptr<Domain::UI::Widget>> hwndToWidget_;

public:
    explicit WindowsPlatformWindow(std::shared_ptr<Domain::Events::EventDispatcher> dispatcher);
    ~WindowsPlatformWindow();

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
    HWND findHWND(Domain::Entities::WindowId id);
    HWND createNativeWidget(HWND parentHwnd, std::shared_ptr<Domain::UI::Widget> widget);
    void updateNativeButton(HWND hwnd, std::shared_ptr<Domain::UI::Button> button);
    void updateNativeLabel(HWND hwnd, std::shared_ptr<Domain::UI::Label> label);

    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK ButtonProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                       UINT_PTR uIdSubclass, DWORD_PTR dwRefData);
};

} // namespace MapleUI::Infrastructure::Platform
