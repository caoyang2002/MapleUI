

// ============================================================================
// 问题 2: LinuxPlatformWindow.cpp 中的类型使用
// ============================================================================

// src/Infrastructure/Platform/Linux/LinuxPlatformWindow.cpp (修正后的关键部分)

void LinuxPlatformWindow::create(const Domain::Entities::Window& window) {
    if (!display_) return;

    X11Window root = RootWindow(display_, screen_);  // 使用 X11Window

    // Create window
    X11Window xWindow = XCreateSimpleWindow(  // 使用 X11Window
        display_,
        root,
        window.getBounds().position.x,
        window.getBounds().position.y,
        window.getBounds().size.width,
        window.getBounds().size.height,
        1,
        BlackPixel(display_, screen_),
        WhitePixel(display_, screen_)
    );

    // Set window title
    XStoreName(display_, xWindow, window.getTitle().c_str());

    // Set window properties
    XSizeHints* sizeHints = XAllocSizeHints();
    if (sizeHints) {
        if (!window.isResizable()) {
            sizeHints->flags = PMinSize | PMaxSize;
            sizeHints->min_width = sizeHints->max_width = window.getBounds().size.width;
            sizeHints->min_height = sizeHints->max_height = window.getBounds().size.height;
        }
        XSetWMNormalHints(display_, xWindow, sizeHints);
        XFree(sizeHints);
    }

    // Set WM protocols for window close
    X11Atom wmDelete = XInternAtom(display_, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(display_, xWindow, &wmDelete, 1);

    // Select events
    XSelectInput(display_, xWindow,
                 ExposureMask | KeyPressMask | ButtonPressMask |
                 StructureNotifyMask | SubstructureNotifyMask);

    // Store window data
    WindowData data;
    data.xWindow = xWindow;
    data.windowId = window.getId();
    data.wmDeleteMessage = wmDelete;
    windows_[window.getId()] = data;
    xWindowToWindowId_[xWindow] = window.getId();

    // Dispatch creation event
    if (eventDispatcher_) {
        Domain::Events::WindowCreatedEvent event(window.getId());
        eventDispatcher_->dispatch(event);
    }
}

X11Window LinuxPlatformWindow::findXWindow(Domain::Entities::WindowId id) {
    auto it = windows_.find(id);
    return (it != windows_.end()) ? it->second.xWindow : 0;
}

// ============================================================================
// 问题 3: Windows 平台的内存泄漏和资源管理
// ============================================================================

// src/Infrastructure/Platform/Windows/WindowsPlatformWindow.cpp (改进版)

namespace MapleUI::Infrastructure::Platform {

// Static members
HINSTANCE WindowsPlatformWindow::hInstance_ = GetModuleHandle(nullptr);
int WindowsPlatformWindow::windowClassCounter_ = 0;

// Message queue for thread-safe operations
static std::queue<std::function<void()>> g_taskQueue;
static std::mutex g_taskMutex;
static const UINT WM_RUN_TASK = WM_USER + 1;

WindowsPlatformWindow::WindowsPlatformWindow(std::shared_ptr<Domain::Events::EventDispatcher> dispatcher)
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
            // 注意：不需要手动 UnregisterClass，Windows 会在进程结束时清理
        }
    }

    // 清理 widget 映射
    hwndToWidget_.clear();
}

void WindowsPlatformWindow::create(const Domain::Entities::Window& window) {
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

    if (!RegisterClassExW(&wc)) {
        DWORD error = GetLastError();
        if (error != ERROR_CLASS_ALREADY_EXISTS) {
            std::cerr << "Failed to register window class. Error: " << error << std::endl;
            return;
        }
    }

    // Convert title to wide string
    int titleLen = MultiByteToWideChar(CP_UTF8, 0, window.getTitle().c_str(), -1, nullptr, 0);
    if (titleLen <= 0) {
        std::cerr << "Failed to convert title to wide string" << std::endl;
        return;
    }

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
        static_cast<LONG>(window.getBounds().position.x),
        static_cast<LONG>(window.getBounds().position.y),
        static_cast<LONG>(window.getBounds().position.x + window.getBounds().size.width),
        static_cast<LONG>(window.getBounds().position.y + window.getBounds().size.height)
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
        DWORD error = GetLastError();
        std::cerr << "Failed to create window. Error: " << error << std::endl;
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
        Domain::Events::WindowCreatedEvent event(window.getId());
        eventDispatcher_->dispatch(event);
    }
}

// ============================================================================
// 问题 4: 改进的错误处理和资源管理
// ============================================================================

HWND WindowsPlatformWindow::createNativeWidget(HWND parentHwnd, std::shared_ptr<Domain::UI::Widget> widget) {
    const auto& bounds = widget->getBounds();

    if (widget->getType() == Domain::UI::WidgetType::Button) {
        auto btn = std::static_pointer_cast<Domain::UI::Button>(widget);

        int len = MultiByteToWideChar(CP_UTF8, 0, btn->getTitle().c_str(), -1, nullptr, 0);
        if (len <= 0) {
            std::cerr << "Failed to convert button title" << std::endl;
            return nullptr;
        }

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

        if (!hwnd) {
            std::cerr << "Failed to create button. Error: " << GetLastError() << std::endl;
        }

        return hwnd;

    } else if (widget->getType() == Domain::UI::WidgetType::Label) {
        auto label = std::static_pointer_cast<Domain::UI::Label>(widget);

        int len = MultiByteToWideChar(CP_UTF8, 0, label->getText().c_str(), -1, nullptr, 0);
        if (len <= 0) {
            std::cerr << "Failed to convert label text" << std::endl;
            return nullptr;
        }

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

        if (!hwnd) {
            std::cerr << "Failed to create label. Error: " << GetLastError() << std::endl;
            return nullptr;
        }

        // Set font
        HFONT hFont = CreateFont(
            label->getFontSize(), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"
        );

        if (hFont) {
            SendMessage(hwnd, WM_SETFONT, (WPARAM)hFont, TRUE);
        }

        return hwnd;
    }

    return nullptr;
}

// ============================================================================
// 问题 5: PlatformFactory 中的重复代码
// ============================================================================

// src/Infrastructure/Platform/PlatformFactory.cpp (简化版)

#include "PlatformFactory.h"

#ifdef __APPLE__
#include "MacOS/MacOSPlatformWindow.h"
#define CURRENT_PLATFORM PlatformType::MacOS
#elif defined(_WIN32) || defined(_WIN64)
#include "Windows/WindowsPlatformWindow.h"
#define CURRENT_PLATFORM PlatformType::Windows
#elif defined(__linux__)
#include "Linux/LinuxPlatformWindow.h"
#define CURRENT_PLATFORM PlatformType::Linux
#else
#error "Unsupported platform"
#endif

#include <iostream>

namespace MapleUI::Infrastructure::Platform {

std::shared_ptr<Domain::Services::IPlatformWindow> PlatformFactory::createPlatformWindow(
    std::shared_ptr<Domain::Events::EventDispatcher> dispatcher,
    PlatformType type
) {
    if (type == PlatformType::Auto) {
        type = detectPlatform();
    }

    std::cout << "🎨 Creating platform window for: " << getPlatformName(type) << std::endl;

    try {
        switch (type) {
#ifdef __APPLE__
            case PlatformType::MacOS:
                return std::make_shared<MacOSPlatformWindow>(dispatcher);
#endif

#ifdef _WIN32
            case PlatformType::Windows:
                return std::make_shared<WindowsPlatformWindow>(dispatcher);
#endif

#ifdef __linux__
            case PlatformType::Linux:
                return std::make_shared<LinuxPlatformWindow>(dispatcher);
#endif

            default:
                std::cerr << "❌ Unsupported platform type" << std::endl;
                return nullptr;
        }
    } catch (const std::exception& e) {
        std::cerr << "❌ Failed to create platform window: " << e.what() << std::endl;
        return nullptr;
    }
}

std::shared_ptr<Domain::Services::IEventLoop> PlatformFactory::createEventLoop(
    std::shared_ptr<Domain::Events::EventDispatcher> dispatcher,
    PlatformType type
) {
    // In our design, the platform window also implements the event loop
    auto platformWindow = createPlatformWindow(dispatcher, type);
    return std::static_pointer_cast<Domain::Services::IEventLoop>(platformWindow);
}

PlatformType PlatformFactory::detectPlatform() {
    return CURRENT_PLATFORM;
}

std::string PlatformFactory::getPlatformName(PlatformType type) {
    switch (type) {
        case PlatformType::MacOS:
            return "macOS (AppKit/Cocoa)";
        case PlatformType::Windows:
            return "Windows (Win32 API)";
        case PlatformType::Linux:
            return "Linux (X11)";
        case PlatformType::Auto:
            return "Auto-detect";
        default:
            return "Unknown";
    }
}

} // namespace MapleUI::Infrastructure::Platform
