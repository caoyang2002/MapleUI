// // ============================================================================
// // src/Infrastructure/Platform/WindowsImpl.h
// // ============================================================================
// #pragma once
// #ifdef _WIN32

// #include "IWindowPlatform.h"
// #define WIN32_LEAN_AND_MEAN
// #include <windows.h>

// namespace UILib::Infrastructure {

// class WindowsWindowHandle : public PlatformWindowHandle {
// public:
//     HWND hwnd{nullptr};
//     explicit WindowsWindowHandle(HWND h) : hwnd(h) {}
//     ~WindowsWindowHandle() override {
//         if (hwnd) {
//             DestroyWindow(hwnd);
//         }
//     }
// };

// class WindowsPlatform : public IWindowPlatform {
// private:
//     static LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
//     bool register_window_class();
//     bool class_registered_{false};

// public:
//     WindowsPlatform();
//     ~WindowsPlatform() override = default;

//     Domain::Expected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>
//     create_window(const Domain::Window& window) override;

//     Domain::Expected<void, PlatformErrorInfo>
//     show_window(PlatformWindowHandle& handle) override;

//     Domain::Expected<void, PlatformErrorInfo>
//     hide_window(PlatformWindowHandle& handle) override;

//     Domain::Expected<void, PlatformErrorInfo>
//     close_window(PlatformWindowHandle& handle) override;

//     Domain::Expected<void, PlatformErrorInfo>
//     resize_window(PlatformWindowHandle& handle, Domain::WindowSize size) override;

//     Domain::Expected<void, PlatformErrorInfo>
//     move_window(PlatformWindowHandle& handle, Domain::WindowPosition position) override;

//     Domain::Expected<void, PlatformErrorInfo>
//     set_title(PlatformWindowHandle& handle, const Domain::WindowTitle& title) override;

//     void run_event_loop() override;
//     bool process_events() override;
// };

// } // namespace UILib::Infrastructure

// #endif // _WIN32
