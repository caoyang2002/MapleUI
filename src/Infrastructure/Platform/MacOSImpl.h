// ============================================================================
// src/Infrastructure/Platform/MacOSImpl.h
// ============================================================================
#pragma once
#ifdef __APPLE__

#include "IWindowPlatform.h"
#include <objc/objc.h>
#include <objc/runtime.h>
#include <objc/message.h>
#include <CoreGraphics/CoreGraphics.h>

namespace UILib::Infrastructure {

class MacOSWindowHandle : public PlatformWindowHandle {
public:
    id window{nullptr};
    explicit MacOSWindowHandle(id w) : window(w) {}
    ~MacOSWindowHandle() override {
        if (window) {
            SEL close_sel = sel_registerName("close");
            ((void(*)(id, SEL))objc_msgSend)(window, close_sel);
        }
    }
};

class MacOSPlatform : public IWindowPlatform {
private:
    id app_{nullptr};
    void initialize_app();

public:
    MacOSPlatform();
    ~MacOSPlatform() override = default;

    Domain::Expected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>
    create_window(const Domain::Window& window) override;

    Domain::Expected<void, PlatformErrorInfo>
    show_window(PlatformWindowHandle& handle) override;

    Domain::Expected<void, PlatformErrorInfo>
    hide_window(PlatformWindowHandle& handle) override;

    Domain::Expected<void, PlatformErrorInfo>
    close_window(PlatformWindowHandle& handle) override;

    Domain::Expected<void, PlatformErrorInfo>
    resize_window(PlatformWindowHandle& handle, Domain::WindowSize size) override;

    Domain::Expected<void, PlatformErrorInfo>
    move_window(PlatformWindowHandle& handle, Domain::WindowPosition position) override;

    Domain::Expected<void, PlatformErrorInfo>
    set_title(PlatformWindowHandle& handle, const Domain::WindowTitle& title) override;

    void run_event_loop() override;
    bool process_events() override;
};

} // namespace UILib::Infrastructure

#endif // __APPLE__
