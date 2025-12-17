// // ============================================================================
// // src/Infrastructure/Platform/LinuxImpl.h
// // ============================================================================
// #pragma once
// #ifdef __linux__

// #include "IWindowPlatform.h"
// #include <X11/Xlib.h>
// #include <X11/Xutil.h>
// #include <X11/Xatom.h>

// namespace UILib::Infrastructure {

// class LinuxWindowHandle : public PlatformWindowHandle {
// public:
//     Display* display{nullptr};
//     ::Window window{0};

//     LinuxWindowHandle(Display* d, ::Window w) : display(d), window(w) {}
//     ~LinuxWindowHandle() override {
//         if (display && window) {
//             XDestroyWindow(display, window);
//         }
//     }
// };

// class LinuxPlatform : public IWindowPlatform {
// private:
//     Display* display_{nullptr};
//     Atom wm_delete_window_;
//     bool initialized_{false};

//     void initialize();

// public:
//     LinuxPlatform();
//     ~LinuxPlatform() override;

//     std::expected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>
//     create_window(const Domain::Window& window) override;

//     std::expected<void, PlatformErrorInfo>
//     show_window(PlatformWindowHandle& handle) override;

//     std::expected<void, PlatformErrorInfo>
//     hide_window(PlatformWindowHandle& handle) override;

//     std::expected<void, PlatformErrorInfo>
//     close_window(PlatformWindowHandle& handle) override;

//     std::expected<void, PlatformErrorInfo>
//     resize_window(PlatformWindowHandle& handle, Domain::WindowSize size) override;

//     std::expected<void, PlatformErrorInfo>
//     move_window(PlatformWindowHandle& handle, Domain::WindowPosition position) override;

//     std::expected<void, PlatformErrorInfo>
//     set_title(PlatformWindowHandle& handle, const Domain::WindowTitle& title) override;

//     void run_event_loop() override;
//     bool process_events() override;
// };

// } // namespace UILib::Infrastructure

// #endif // __linux__
