// ============================================================================
// src/Infrastructure/Platform/MacOSImpl.cpp
// ============================================================================
#ifdef __APPLE__

#include "MacOSImpl.h"
#include <iostream>

namespace UILib::Infrastructure {

MacOSPlatform::MacOSPlatform() {
    initialize_app();
}

void MacOSPlatform::initialize_app() {
    Class ns_app_class = (Class)objc_getClass("NSApplication");
    SEL shared_app_sel = sel_registerName("sharedApplication");
    app_ = ((id(*)(Class, SEL))objc_msgSend)(ns_app_class, shared_app_sel);

    SEL set_activation_policy_sel = sel_registerName("setActivationPolicy:");
    ((void(*)(id, SEL, long))objc_msgSend)(app_, set_activation_policy_sel, 0);
}

Domain::Expected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>
MacOSPlatform::create_window(const Domain::Window& window) {
    Class window_class = (Class)objc_getClass("NSWindow");
    SEL alloc_sel = sel_registerName("alloc");
    id window_alloc = ((id(*)(Class, SEL))objc_msgSend)(window_class, alloc_sel);

    CGRect frame = CGRectMake(
        window.position().x(),
        window.position().y(),
        window.size().width(),
        window.size().height()
    );

    unsigned long style_mask = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3);

    SEL init_sel = sel_registerName("initWithContentRect:styleMask:backing:defer:");
    id ns_window = ((id(*)(id, SEL, CGRect, unsigned long, unsigned long, BOOL))objc_msgSend)(
        window_alloc, init_sel, frame, style_mask, 2, NO
    );

    if (!ns_window) {
        return Domain::unexpected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>(
            PlatformErrorInfo{
                .error = PlatformError::CreationFailed,
                .message = "Failed to create macOS window"
            }
        );
    }

    Class string_class = (Class)objc_getClass("NSString");
    SEL string_with_utf8_sel = sel_registerName("stringWithUTF8String:");
    id title_str = ((id(*)(Class, SEL, const char*))objc_msgSend)(
        string_class, string_with_utf8_sel, window.title().value().c_str()
    );

    SEL set_title_sel = sel_registerName("setTitle:");
    ((void(*)(id, SEL, id))objc_msgSend)(ns_window, set_title_sel, title_str);

    // 关键修复：转换为基类指针
    std::unique_ptr<PlatformWindowHandle> handle = std::make_unique<MacOSWindowHandle>(ns_window);
    return handle;
}

Domain::Expected<void, PlatformErrorInfo>
MacOSPlatform::show_window(PlatformWindowHandle& handle) {
    auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
    if (!macos_handle || !macos_handle->window) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    SEL make_key_sel = sel_registerName("makeKeyAndOrderFront:");
    ((void(*)(id, SEL, id))objc_msgSend)(macos_handle->window, make_key_sel, macos_handle->window);

    SEL activate_sel = sel_registerName("activateIgnoringOtherApps:");
    ((void(*)(id, SEL, BOOL))objc_msgSend)(app_, activate_sel, YES);

    return {};
}

Domain::Expected<void, PlatformErrorInfo>
MacOSPlatform::hide_window(PlatformWindowHandle& handle) {
    auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
    if (!macos_handle || !macos_handle->window) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    SEL order_out_sel = sel_registerName("orderOut:");
    ((void(*)(id, SEL, id))objc_msgSend)(macos_handle->window, order_out_sel, nullptr);

    return {};
}

Domain::Expected<void, PlatformErrorInfo>
MacOSPlatform::close_window(PlatformWindowHandle& handle) {
    auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
    if (!macos_handle || !macos_handle->window) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    SEL close_sel = sel_registerName("close");
    ((void(*)(id, SEL))objc_msgSend)(macos_handle->window, close_sel);

    return {};
}

Domain::Expected<void, PlatformErrorInfo>
MacOSPlatform::resize_window(PlatformWindowHandle& handle, Domain::WindowSize size) {
    auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
    if (!macos_handle || !macos_handle->window) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    SEL frame_sel = sel_registerName("frame");
    CGRect frame = ((CGRect(*)(id, SEL))objc_msgSend)(macos_handle->window, frame_sel);
    frame.size.width = size.width();
    frame.size.height = size.height();

    SEL set_frame_sel = sel_registerName("setFrame:display:");
    ((void(*)(id, SEL, CGRect, BOOL))objc_msgSend)(macos_handle->window, set_frame_sel, frame, YES);

    return {};
}

Domain::Expected<void, PlatformErrorInfo>
MacOSPlatform::move_window(PlatformWindowHandle& handle, Domain::WindowPosition position) {
    auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
    if (!macos_handle || !macos_handle->window) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    SEL frame_sel = sel_registerName("frame");
    CGRect frame = ((CGRect(*)(id, SEL))objc_msgSend)(macos_handle->window, frame_sel);
    frame.origin.x = position.x();
    frame.origin.y = position.y();

    SEL set_frame_sel = sel_registerName("setFrame:display:");
    ((void(*)(id, SEL, CGRect, BOOL))objc_msgSend)(macos_handle->window, set_frame_sel, frame, YES);

    return {};
}

Domain::Expected<void, PlatformErrorInfo>
MacOSPlatform::set_title(PlatformWindowHandle& handle, const Domain::WindowTitle& title) {
    auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
    if (!macos_handle || !macos_handle->window) {
        return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
            .error = PlatformError::InvalidHandle,
            .message = "Invalid window handle"
        });
    }

    Class string_class = (Class)objc_getClass("NSString");
    SEL string_with_utf8_sel = sel_registerName("stringWithUTF8String:");
    id title_str = ((id(*)(Class, SEL, const char*))objc_msgSend)(
        string_class, string_with_utf8_sel, title.value().c_str()
    );

    SEL set_title_sel = sel_registerName("setTitle:");
    ((void(*)(id, SEL, id))objc_msgSend)(macos_handle->window, set_title_sel, title_str);

    return {};
}

void MacOSPlatform::run_event_loop() {
    SEL run_sel = sel_registerName("run");
    ((void(*)(id, SEL))objc_msgSend)(app_, run_sel);
}

bool MacOSPlatform::process_events() {
    Class date_class = (Class)objc_getClass("NSDate");
    SEL distant_past_sel = sel_registerName("distantPast");
    id distant_past = ((id(*)(Class, SEL))objc_msgSend)(date_class, distant_past_sel);

    SEL next_event_sel = sel_registerName("nextEventMatchingMask:untilDate:inMode:dequeue:");
    id default_mode = ((id(*)(Class, SEL, const char*))objc_msgSend)(
        (Class)objc_getClass("NSString"), sel_registerName("stringWithUTF8String:"), "kCFRunLoopDefaultMode"
    );

    id event = ((id(*)(id, SEL, unsigned long, id, id, BOOL))objc_msgSend)(
        app_, next_event_sel, ULONG_MAX, distant_past, default_mode, YES
    );

    if (event) {
        SEL send_event_sel = sel_registerName("sendEvent:");
        ((void(*)(id, SEL, id))objc_msgSend)(app_, send_event_sel, event);

        SEL update_windows_sel = sel_registerName("updateWindows");
        ((void(*)(id, SEL))objc_msgSend)(app_, update_windows_sel);
        return true;
    }

    return true;
}

} // namespace UILib::Infrastructure

#endif // __APPLE__
