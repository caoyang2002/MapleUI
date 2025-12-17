

// src/Infrastructure/Platform/Windows/WindowsPlatformWindow.cpp
#include "WindowsPlatformWindow.h"
#include "../../../Domain/UI/Button.h"
#include "../../../Domain/UI/Label.h"
#include "../../../Domain/Events/WindowEvent.h"
#include "../../../Domain/Events/ButtonEvent.h"
#include <commctrl.h>
#include <string>
#include <queue>
#include <mutex>

#pragma comment(lib, "comctl32.lib")

using namespace MapleUI::Domain;

namespace MapleUI::Infrastructure::Platform {

// Static members
HINSTANCE WindowsPlatformWindow::hInstance_ = GetModuleHandle(nullptr);
int WindowsPlatformWindow::windowClassCounter_ = 0;

// Message queue for thread-safe operations
static std::queue<std::function<void()>> g_taskQueue;
static std::mutex g_taskMutex;
static const UINT WM_RUN_TASK = WM_USER + 1;

WindowsPlatformWindow::WindowsPlatformWindow(std::shared_ptr<Events::EventDispatcher> dispatcher)
    : eventDispatcher_(dispatcher)
    , running_(false)
{
    // Initialize common controls
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_WIN95_CLASSES;
    InitCommonControlsEx(&icex);
}

WindowsPlatformWindow::~WindowsPlatformWindow() {
    for (auto& pair : windows_) {
        if (pair.second.hwnd) {
            DestroyWindow(pair.second.hwnd);
        }
    }
}

void WindowsPlatformWindow::create(const Entities::Window& window) {
    // Create unique window class name
    std::wstring className = L"MapleUIWindow_" + std::to_wstring(windowClassCounter_++);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance_;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = className.c_str();

    RegisterClassExW(&wc);

    // Convert title to wide string
    int titleLen = MultiByteToWideChar(CP_UTF8, 0, window.getTitle().c_str(), -1, nullptr, 0);
    std::wstring wTitle(titleLen, 0);
    MultiByteToWideChar(CP_UTF8, 0, window.getTitle().c_str(), -1, &wTitle[0], titleLen);

    // Calculate window style
    DWORD style = WS_OVERLAPPEDWINDOW;
    if (!window.isResizable()) {
        style &= ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
    }
    if (!window.isMinimizable()) {
        style &= ~WS_MINIMIZEBOX;
    }

    // Adjust window rect for client area
    RECT rect = {
        window.getBounds().position.x,
        window.getBounds().position.y,
        window.getBounds().position.x + (LONG)window.getBounds().size.width,
        window.getBounds().position.y + (LONG)window.getBounds().size.height
    };
    AdjustWindowRect(&rect, style, FALSE);

    // Create window
    HWND hwnd = CreateWindowExW(
        0,
        className.c_str(),
        wTitle.c_str(),
        style,
        rect.left, rect.top,
        rect.right - rect.left, rect.bottom - rect.top,
        nullptr,
        nullptr,
        hInstance_,
        this  // Pass this pointer for access in WindowProc
    );

    if (!hwnd) {
        return;
    }

    // Store window data
    WindowData data;
    data.hwnd = hwnd;
    data.wndClass = wc;
    data.windowId = window.getId();
    windows_[window.getId()] = data;
    hwndToWindowId_[hwnd] = window.getId();

    // Store this pointer in window data for event handling
    SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));

    // Dispatch creation event
    if (eventDispatcher_) {
        Events::WindowCreatedEvent event(window.getId());
        eventDispatcher_->dispatch(event);
    }
}

void WindowsPlatformWindow::show(Entities::WindowId id) {
    HWND hwnd = findHWND(id);
    if (hwnd) {
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
    }
}

void WindowsPlatformWindow::hide(Entities::WindowId id) {
    HWND hwnd = findHWND(id);
    if (hwnd) {
        ShowWindow(hwnd, SW_HIDE);
    }
}

void WindowsPlatformWindow::close(Entities::WindowId id) {
    HWND hwnd = findHWND(id);
    if (hwnd) {
        DestroyWindow(hwnd);
        hwndToWindowId_.erase(hwnd);
        windows_.erase(id);
    }
}

void WindowsPlatformWindow::setTitle(Entities::WindowId id, const std::string& title) {
    HWND hwnd = findHWND(id);
    if (hwnd) {
        int len = MultiByteToWideChar(CP_UTF8, 0, title.c_str(), -1, nullptr, 0);
        std::wstring wTitle(len, 0);
        MultiByteToWideChar(CP_UTF8, 0, title.c_str(), -1, &wTitle[0], len);
        SetWindowTextW(hwnd, wTitle.c_str());
    }
}

void WindowsPlatformWindow::setBounds(Entities::WindowId id, const ValueObjects::Rectangle& bounds) {
    HWND hwnd = findHWND(id);
    if (hwnd) {
        SetWindowPos(hwnd, nullptr,
                    bounds.position.x, bounds.position.y,
                    bounds.size.width, bounds.size.height,
                    SWP_NOZORDER);
    }
}

void WindowsPlatformWindow::center(Entities::WindowId id) {
    HWND hwnd = findHWND(id);
    if (hwnd) {
        RECT rc;
        GetWindowRect(hwnd, &rc);
        int width = rc.right - rc.left;
        int height = rc.bottom - rc.top;

        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        int screenHeight = GetSystemMetrics(SM_CYSCREEN);

        int x = (screenWidth - width) / 2;
        int y = (screenHeight - height) / 2;

        SetWindowPos(hwnd, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    }
}

void WindowsPlatformWindow::addWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) {
    HWND hwnd = findHWND(windowId);
    if (!hwnd) return;

    HWND widgetHwnd = createNativeWidget(hwnd, widget);
    if (widgetHwnd) {
        windows_[windowId].widgetMap[widget] = widgetHwnd;
        hwndToWidget_[widgetHwnd] = widget;
    }
}

void WindowsPlatformWindow::updateWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) {
    auto& data = windows_[windowId];
    auto it = data.widgetMap.find(widget);
    if (it == data.widgetMap.end()) return;

    HWND widgetHwnd = it->second;

    if (widget->getType() == UI::WidgetType::Button) {
        auto btn = std::static_pointer_cast<UI::Button>(widget);
        updateNativeButton(widgetHwnd, btn);
    } else if (widget->getType() == UI::WidgetType::Label) {
        auto label = std::static_pointer_cast<UI::Label>(widget);
        updateNativeLabel(widgetHwnd, label);
    }
}

void WindowsPlatformWindow::removeWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) {
    auto& data = windows_[windowId];
    auto it = data.widgetMap.find(widget);
    if (it != data.widgetMap.end()) {
        hwndToWidget_.erase(it->second);
        DestroyWindow(it->second);
        data.widgetMap.erase(it);
    }
}

void WindowsPlatformWindow::run() {
    running_ = true;

    MSG msg = {};
    while (running_ && GetMessage(&msg, nullptr, 0, 0)) {
        // Handle custom messages
        if (msg.message == WM_RUN_TASK) {
            std::lock_guard<std::mutex> lock(g_taskMutex);
            if (!g_taskQueue.empty()) {
                auto task = g_taskQueue.front();
                g_taskQueue.pop();
                task();
            }
            continue;
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    running_ = false;
}

void WindowsPlatformWindow::stop() {
    running_ = false;
    PostQuitMessage(0);
}

void WindowsPlatformWindow::runOnMainThread(std::function<void()> task) {
    {
        std::lock_guard<std::mutex> lock(g_taskMutex);
        g_taskQueue.push(task);
    }

    // Post message to trigger task execution
    if (!windows_.empty()) {
        PostMessage(windows_.begin()->second.hwnd, WM_RUN_TASK, 0, 0);
    }
}

HWND WindowsPlatformWindow::findHWND(Entities::WindowId id) {
    auto it = windows_.find(id);
    return (it != windows_.end()) ? it->second.hwnd : nullptr;
}

HWND WindowsPlatformWindow::createNativeWidget(HWND parentHwnd, std::shared_ptr<UI::Widget> widget) {
    const auto& bounds = widget->getBounds();

    if (widget->getType() == UI::WidgetType::Button) {
        auto btn = std::static_pointer_cast<UI::Button>(widget);

        int len = MultiByteToWideChar(CP_UTF8, 0, btn->getTitle().c_str(), -1, nullptr, 0);
        std::wstring wTitle(len, 0);
        MultiByteToWideChar(CP_UTF8, 0, btn->getTitle().c_str(), -1, &wTitle[0], len);

        HWND hwnd = CreateWindowW(
            L"BUTTON",
            wTitle.c_str(),
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            bounds.position.x, bounds.position.y,
            bounds.size.width, bounds.size.height,
            parentHwnd,
            nullptr,
            hInstance_,
            nullptr
        );

        return hwnd;

    } else if (widget->getType() == UI::WidgetType::Label) {
        auto label = std::static_pointer_cast<UI::Label>(widget);

        int len = MultiByteToWideChar(CP_UTF8, 0, label->getText().c_str(), -1, nullptr, 0);
        std::wstring wText(len, 0);
        MultiByteToWideChar(CP_UTF8, 0, label->getText().c_str(), -1, &wText[0], len);

        DWORD style = WS_VISIBLE | WS_CHILD | SS_CENTER;

        HWND hwnd = CreateWindowW(
            L"STATIC",
            wText.c_str(),
            style,
            bounds.position.x, bounds.position.y,
            bounds.size.width, bounds.size.height,
            parentHwnd,
            nullptr,
            hInstance_,
            nullptr
        );

        // Set font
        HFONT hFont = CreateFont(
            label->getFontSize(), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"
        );
        SendMessage(hwnd, WM_SETFONT, (WPARAM)hFont, TRUE);

        return hwnd;
    }

    return nullptr;
}

void WindowsPlatformWindow::updateNativeButton(HWND hwnd, std::shared_ptr<UI::Button> button) {
    int len = MultiByteToWideChar(CP_UTF8, 0, button->getTitle().c_str(), -1, nullptr, 0);
    std::wstring wTitle(len, 0);
    MultiByteToWideChar(CP_UTF8, 0, button->getTitle().c_str(), -1, &wTitle[0], len);

    SetWindowTextW(hwnd, wTitle.c_str());
    EnableWindow(hwnd, button->isEnabled());
    ShowWindow(hwnd, button->isVisible() ? SW_SHOW : SW_HIDE);
}

void WindowsPlatformWindow::updateNativeLabel(HWND hwnd, std::shared_ptr<UI::Label> label) {
    int len = MultiByteToWideChar(CP_UTF8, 0, label->getText().c_str(), -1, nullptr, 0);
    std::wstring wText(len, 0);
    MultiByteToWideChar(CP_UTF8, 0, label->getText().c_str(), -1, &wText[0], len);

    SetWindowTextW(hwnd, wText.c_str());
    ShowWindow(hwnd, label->isVisible() ? SW_SHOW : SW_HIDE);
}

LRESULT CALLBACK WindowsPlatformWindow::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    WindowsPlatformWindow* platform = reinterpret_cast<WindowsPlatformWindow*>(
        GetWindowLongPtr(hwnd, GWLP_USERDATA)
    );

    switch (uMsg) {
        case WM_CREATE: {
            CREATESTRUCT* cs = reinterpret_cast<CREATESTRUCT*>(lParam);
            SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return 0;
        }

        case WM_COMMAND: {
            if (HIWORD(wParam) == BN_CLICKED && platform) {
                HWND buttonHwnd = (HWND)lParam;
                auto it = platform->hwndToWidget_.find(buttonHwnd);
                if (it != platform->hwndToWidget_.end()) {
                    auto widget = it->second;
                    if (widget->getType() == UI::WidgetType::Button) {
                        auto button = std::static_pointer_cast<UI::Button>(widget);
                        button->click();

                        if (platform->eventDispatcher_) {
                            Events::ButtonClickedEvent event(button, button->getClickCount());
                            platform->eventDispatcher_->dispatch(event);
                        }

                        // Update button text with click count
                        std::string newTitle = button->getTitle() + " (" +
                                             std::to_string(button->getClickCount()) + ")";
                        button->setTitle(newTitle);
                        platform->updateNativeButton(buttonHwnd, button);
                    }
                }
            }
            return 0;
        }

        case WM_SIZE: {
            if (platform && platform->eventDispatcher_) {
                auto it = platform->hwndToWindowId_.find(hwnd);
                if (it != platform->hwndToWindowId_.end()) {
                    ValueObjects::Size newSize(LOWORD(lParam), HIWORD(lParam));
                    Events::WindowResizedEvent event(it->second, newSize);
                    platform->eventDispatcher_->dispatch(event);
                }
            }
            return 0;
        }

        case WM_CLOSE: {
            if (platform && platform->eventDispatcher_) {
                auto it = platform->hwndToWindowId_.find(hwnd);
                if (it != platform->hwndToWindowId_.end()) {
                    Events::WindowClosedEvent event(it->second);
                    platform->eventDispatcher_->dispatch(event);
                }
            }
            DestroyWindow(hwnd);
            return 0;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

} // namespace MapleUI::Infrastructure::Platform
