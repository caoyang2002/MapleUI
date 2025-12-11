
// ============================================================================
// src/Infrastructure/Platform/WindowsImpl.cpp
// ============================================================================
#ifdef _WIN32

#include "WindowsImpl.h"
#include <iostream>

namespace UILib::Infrastructure {

WindowsPlatform::WindowsPlatform() {
    if (!register_window_class()) {
        throw std::runtime_error("Failed to register Windows window class");
    }
}

bool WindowsPlatform::register_window_class() {
    if (class_registered_) return true;

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = window_proc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = L"UILibWindowClass";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClassExW(&wc)) {
        return false;
    }

    class_registered_ = true;
    return true;
}

LRESULT CALLBACK WindowsPlatform::window_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    switch (msg) {
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_SIZE:
            return 0;

        case WM_MOVE:
            return 0;
    }

    return DefWindowProcW(hwnd, msg, wparam, lparam);
}

Domain::Expected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>
WindowsPlatform::create_window(const Domain::Window& window) {
    const auto& title = window.title().value();
    int title_len = MultiByteToWideChar(CP_UTF8, 0, title.c_str(), -1, nullptr, 0);
    auto w_title = std::make_unique<wchar_t[]>(title_len);
    MultiByteToWideChar(CP_UTF8, 0, title.c_str(), -1, w_title.get(), title_len);

    HWND hwnd = CreateWindowExW(
        0,
        L"UILibWindowClass",
        w_title.get(),
        WS_OVERLAPPEDWINDOW,
        window.position().x(),
        window.position().y(),
        window.size().width(),
        window.size().height(),
        nullptr,
        nullptr,
        GetModuleHandle(nullptr),
        nullptr
    );

    if (!hwnd) {
        return Domain::unexpected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>(
            PlatformErrorInfo{
                .error = PlatformError::CreationFailed,
                .message = "Failed to create Windows window"
            }
        );
    }

    std::unique_ptr<PlatformWindowHandle> handle = std::make_unique<WindowsWindowHandle>(hwnd);
    return handle;
}

Domain::Expected<void, PlatformErrorInfo>
WindowsPlatform::show_window(PlatformWindowHandle& handle) {
    auto* win_handle = dynamic_cast<WindowsWindowHandle*>(&handle);
    if (!win_handle || !win_handle->hwnd) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    ShowWindow(win_handle->hwnd, SW_SHOW);
    UpdateWindow(win_handle->hwnd);
    return {};
}

Domain::Expected<void, PlatformErrorInfo>
WindowsPlatform::hide_window(PlatformWindowHandle& handle) {
    auto* win_handle = dynamic_cast<WindowsWindowHandle*>(&handle);
    if (!win_handle || !win_handle->hwnd) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    ShowWindow(win_handle->hwnd, SW_HIDE);
    return {};
}

Domain::Expected<void, PlatformErrorInfo>
WindowsPlatform::close_window(PlatformWindowHandle& handle) {
    auto* win_handle = dynamic_cast<WindowsWindowHandle*>(&handle);
    if (!win_handle || !win_handle->hwnd) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    PostMessage(win_handle->hwnd, WM_CLOSE, 0, 0);
    return {};
}

Domain::Expected<void, PlatformErrorInfo>
WindowsPlatform::resize_window(PlatformWindowHandle& handle, Domain::WindowSize size) {
    auto* win_handle = dynamic_cast<WindowsWindowHandle*>(&handle);
    if (!win_handle || !win_handle->hwnd) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    SetWindowPos(win_handle->hwnd, nullptr, 0, 0,
                size.width(), size.height(),
                SWP_NOMOVE | SWP_NOZORDER);
    return {};
}

Domain::Expected<void, PlatformErrorInfo>
WindowsPlatform::move_window(PlatformWindowHandle& handle, Domain::WindowPosition position) {
    auto* win_handle = dynamic_cast<WindowsWindowHandle*>(&handle);
    if (!win_handle || !win_handle->hwnd) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    SetWindowPos(win_handle->hwnd, nullptr,
                position.x(), position.y(), 0, 0,
                SWP_NOSIZE | SWP_NOZORDER);
    return {};
}

Domain::Expected<void, PlatformErrorInfo>
WindowsPlatform::set_title(PlatformWindowHandle& handle, const Domain::WindowTitle& title) {
    auto* win_handle = dynamic_cast<WindowsWindowHandle*>(&handle);
    if (!win_handle || !win_handle->hwnd) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    const auto& title_str = title.value();
    int title_len = MultiByteToWideChar(CP_UTF8, 0, title_str.c_str(), -1, nullptr, 0);
    auto w_title = std::make_unique<wchar_t[]>(title_len);
    MultiByteToWideChar(CP_UTF8, 0, title_str.c_str(), -1, w_title.get(), title_len);

    SetWindowTextW(win_handle->hwnd, w_title.get());
    return {};
}

void WindowsPlatform::run_event_loop() {
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

bool WindowsPlatform::process_events() {
    MSG msg;
    if (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            return false;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
        return true;
    }
    return true;
}

} // namespace UILib::Infrastructure

#endif // _WIN32
