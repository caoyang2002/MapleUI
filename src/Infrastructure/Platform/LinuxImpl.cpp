

// // ============================================================================
// // src/Infrastructure/Platform/LinuxImpl.cpp
// // ============================================================================
// #ifdef __linux__

// #include "LinuxImpl.h"
// #include <iostream>

// namespace UILib::Infrastructure {

// LinuxPlatform::LinuxPlatform() {
//     initialize();
// }

// LinuxPlatform::~LinuxPlatform() {
//     if (display_) {
//         XCloseDisplay(display_);
//     }
// }

// void LinuxPlatform::initialize() {
//     display_ = XOpenDisplay(nullptr);
//     if (!display_) {
//         throw std::runtime_error("Cannot open X display");
//     }

//     wm_delete_window_ = XInternAtom(display_, "WM_DELETE_WINDOW", False);
//     initialized_ = true;
// }

// std::expected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>
// LinuxPlatform::create_window(const Domain::Window& window) {
//     if (!initialized_) {
//         return std::unexpected(PlatformErrorInfo{
//             .error = PlatformError::InitializationFailed,
//             .message = "Platform not initialized"
//         });
//     }

//     int screen = DefaultScreen(display_);

//     ::Window x_window = XCreateSimpleWindow(
//         display_,
//         RootWindow(display_, screen),
//         window.position().x(),
//         window.position().y(),
//         window.size().width(),
//         window.size().height(),
//         1,
//         BlackPixel(display_, screen),
//         WhitePixel(display_, screen)
//     );

//     if (!x_window) {
//         return std::unexpected(PlatformErrorInfo{
//             .error = PlatformError::CreationFailed,
//             .message = "Failed to create X11 window"
//         });
//     }

//     // 设置窗口标题
//     XStoreName(display_, x_window, window.title().value().c_str());

//     // 选择事件
//     XSelectInput(display_, x_window,
//         ExposureMask | KeyPressMask | ButtonPressMask |
//         StructureNotifyMask | FocusChangeMask);

//     // 设置WM协议
//     XSetWMProtocols(display_, x_window, &wm_delete_window_, 1);

//     // 设置窗口大小提示
//     XSizeHints* size_hints = XAllocSizeHints();
//     if (size_hints) {
//         size_hints->flags = PMinSize | PMaxSize;
//         size_hints->min_width = 100;
//         size_hints->min_height = 100;
//         size_hints->max_width = 4096;
//         size_hints->max_height = 4096;
//         XSetWMNormalHints(display_, x_window, size_hints);
//         XFree(size_hints);
//     }

//     return std::make_unique<LinuxWindowHandle>(display_, x_window);
// }

// std::expected<void, PlatformErrorInfo>
// LinuxPlatform::show_window(PlatformWindowHandle& handle) {
//     auto* linux_handle = dynamic_cast<LinuxWindowHandle*>(&handle);
//     if (!linux_handle || !linux_handle->display || !linux_handle->window) {
//         return std::unexpected(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     XMapWindow(linux_handle->display, linux_handle->window);
//     XFlush(linux_handle->display);

//     return {};
// }

// std::expected<void, PlatformErrorInfo>
// LinuxPlatform::hide_window(PlatformWindowHandle& handle) {
//     auto* linux_handle = dynamic_cast<LinuxWindowHandle*>(&handle);
//     if (!linux_handle || !linux_handle->display || !linux_handle->window) {
//         return std::unexpected(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     XUnmapWindow(linux_handle->display, linux_handle->window);
//     XFlush(linux_handle->display);

//     return {};
// }

// std::expected<void, PlatformErrorInfo>
// LinuxPlatform::close_window(PlatformWindowHandle& handle) {
//     auto* linux_handle = dynamic_cast<LinuxWindowHandle*>(&handle);
//     if (!linux_handle || !linux_handle->display || !linux_handle->window) {
//         return std::unexpected(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     // 发送关闭事件
//     XEvent event;
//     event.type = ClientMessage;
//     event.xclient.window = linux_handle->window;
//     event.xclient.message_type = XInternAtom(linux_handle->display, "WM_PROTOCOLS", False);
//     event.xclient.format = 32;
//     event.xclient.data.l[0] = wm_delete_window_;
//     event.xclient.data.l[1] = CurrentTime;

//     XSendEvent(linux_handle->display, linux_handle->window, False, NoEventMask, &event);
//     XFlush(linux_handle->display);

//     return {};
// }

// std::expected<void, PlatformErrorInfo>
// LinuxPlatform::resize_window(PlatformWindowHandle& handle, Domain::WindowSize size) {
//     auto* linux_handle = dynamic_cast<LinuxWindowHandle*>(&handle);
//     if (!linux_handle || !linux_handle->display || !linux_handle->window) {
//         return std::unexpected(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     XResizeWindow(linux_handle->display, linux_handle->window,
//                  size.width(), size.height());
//     XFlush(linux_handle->display);

//     return {};
// }

// std::expected<void, PlatformErrorInfo>
// LinuxPlatform::move_window(PlatformWindowHandle& handle, Domain::WindowPosition position) {
//     auto* linux_handle = dynamic_cast<LinuxWindowHandle*>(&handle);
//     if (!linux_handle || !linux_handle->display || !linux_handle->window) {
//         return std::unexpected(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     XMoveWindow(linux_handle->display, linux_handle->window,
//                position.x(), position.y());
//     XFlush(linux_handle->display);

//     return {};
// }

// std::expected<void, PlatformErrorInfo>
// LinuxPlatform::set_title(PlatformWindowHandle& handle, const Domain::WindowTitle& title) {
//     auto* linux_handle = dynamic_cast<LinuxWindowHandle*>(&handle);
//     if (!linux_handle || !linux_handle->display || !linux_handle->window) {
//         return std::unexpected(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     XStoreName(linux_handle->display, linux_handle->window, title.value().c_str());
//     XFlush(linux_handle->display);

//     return {};
// }

// void LinuxPlatform::run_event_loop() {
//     XEvent event;
//     bool running = true;

//     while (running) {
//         XNextEvent(display_, &event);

//         switch (event.type) {
//             case Expose:
//                 // 重绘事件
//                 break;

//             case ClientMessage:
//                 if (static_cast<Atom>(event.xclient.data.l[0]) == wm_delete_window_) {
//                     running = false;
//                 }
//                 break;

//             case DestroyNotify:
//                 running = false;
//                 break;

//             case ConfigureNotify:
//                 // 窗口配置改变（大小、位置）
//                 break;

//             case FocusIn:
//             case FocusOut:
//                 // 焦点事件
//                 break;
//         }
//     }
// }

// bool LinuxPlatform::process_events() {
//     if (XPending(display_) > 0) {
//         XEvent event;
//         XNextEvent(display_, &event);

//         switch (event.type) {
//             case ClientMessage:
//                 if (static_cast<Atom>(event.xclient.data.l[0]) == wm_delete_window_) {
//                     return false;
//                 }
//                 break;

//             case DestroyNotify:
//                 return false;
//         }
//     }

//     return true;
// }

// } // namespace UILib::Infrastructure

// #endif // __linux__
