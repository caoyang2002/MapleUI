// // ============================================================================
// // src/Infrastructure/Platform/MacOSImpl.h
// // ============================================================================
// #pragma once
// #ifdef __APPLE__

// #include "IWindowPlatform.h"
// #include "../../Domain/Events/KeyboardEvent.h"
// #include <objc/objc.h>
// #include <objc/runtime.h>
// #include <objc/message.h>
// #include <CoreGraphics/CoreGraphics.h>
// #include <functional>

// namespace UILib::Infrastructure {

// /**
//  * @brief macOS 窗口句柄
//  */
// class MacOSWindowHandle : public PlatformWindowHandle {
// public:
//     id window{nullptr};

//     explicit MacOSWindowHandle(id w) : window(w) {}

//     ~MacOSWindowHandle() override {
//         if (window) {
//             SEL close_sel = sel_registerName("close");
//             ((void(*)(id, SEL))objc_msgSend)(window, close_sel);
//         }
//     }
// };

// /**
//  * @brief macOS 平台实现
//  */
// class MacOSPlatform : public IWindowPlatform {
// private:
//     id app_{nullptr};
//     bool should_close_{false};

//     // 键盘事件回调
//     KeyCallback key_callback_;
//     KeyReleaseCallback key_release_callback_;
//     TextInputCallback text_input_callback_;

//     // 初始化应用
//     void initialize_app();

//     // 辅助函数：键码转换
//     Domain::Events::Key convert_keycode(unsigned short keycode);
//     Domain::Events::KeyModifier convert_modifiers(unsigned long modifiers);

// public:
//     MacOSPlatform();
//     ~MacOSPlatform() override;

//     // 窗口操作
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

//     // 事件循环
//     void run_event_loop() override;
//     bool process_events() override;
//     bool should_close() const override;

//     // 键盘事件回调设置
//     void set_key_callback(KeyCallback callback) override;
//     void set_key_release_callback(KeyReleaseCallback callback) override;
//     void set_text_input_callback(TextInputCallback callback) override;
// };

// } // namespace UILib::Infrastructure

// #endif // __APPLE__
