// // ============================================================================
// // src/Infrastructure/Platform/MacOSImpl.cpp
// // ============================================================================
// #ifdef __APPLE__

// #include "MacOSImpl.h"
// #include <iostream>
// #include <thread>
// #include <chrono>

// namespace UILib::Infrastructure {

// MacOSPlatform::MacOSPlatform() : should_close_(false) {
//     initialize_app();
// }

// MacOSPlatform::~MacOSPlatform() {
//     // 清理资源
// }

// void MacOSPlatform::initialize_app() {
//     Class ns_app_class = (Class)objc_getClass("NSApplication");
//     SEL shared_app_sel = sel_registerName("sharedApplication");
//     app_ = ((id(*)(Class, SEL))objc_msgSend)(ns_app_class, shared_app_sel);

//     SEL set_activation_policy_sel = sel_registerName("setActivationPolicy:");
//     ((void(*)(id, SEL, long))objc_msgSend)(app_, set_activation_policy_sel, 0);
// }

// Domain::Expected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>
// MacOSPlatform::create_window(const Domain::Window& window) {
//     Class window_class = (Class)objc_getClass("NSWindow");
//     SEL alloc_sel = sel_registerName("alloc");
//     id window_alloc = ((id(*)(Class, SEL))objc_msgSend)(window_class, alloc_sel);

//     CGRect frame = CGRectMake(
//         window.position().x(),
//         window.position().y(),
//         window.size().width(),
//         window.size().height()
//     );

//     unsigned long style_mask = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3);

//     SEL init_sel = sel_registerName("initWithContentRect:styleMask:backing:defer:");
//     id ns_window = ((id(*)(id, SEL, CGRect, unsigned long, unsigned long, BOOL))objc_msgSend)(
//         window_alloc, init_sel, frame, style_mask, 2, NO
//     );

//     if (!ns_window) {
//         return Domain::unexpected<std::unique_ptr<PlatformWindowHandle>, PlatformErrorInfo>(
//             PlatformErrorInfo{
//                 .error = PlatformError::CreationFailed,
//                 .message = "Failed to create macOS window"
//             }
//         );
//     }

//     Class string_class = (Class)objc_getClass("NSString");
//     SEL string_with_utf8_sel = sel_registerName("stringWithUTF8String:");
//     id title_str = ((id(*)(Class, SEL, const char*))objc_msgSend)(
//         string_class, string_with_utf8_sel, window.title().value().c_str()
//     );

//     SEL set_title_sel = sel_registerName("setTitle:");
//     ((void(*)(id, SEL, id))objc_msgSend)(ns_window, set_title_sel, title_str);

//     // 关键修复：转换为基类指针
//     std::unique_ptr<PlatformWindowHandle> handle = std::make_unique<MacOSWindowHandle>(ns_window);
//     return handle;
// }

// Domain::Expected<void, PlatformErrorInfo>
// MacOSPlatform::show_window(PlatformWindowHandle& handle) {
//     auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
//     if (!macos_handle || !macos_handle->window) {
//         return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     SEL make_key_sel = sel_registerName("makeKeyAndOrderFront:");
//     ((void(*)(id, SEL, id))objc_msgSend)(macos_handle->window, make_key_sel, macos_handle->window);

//     SEL activate_sel = sel_registerName("activateIgnoringOtherApps:");
//     ((void(*)(id, SEL, BOOL))objc_msgSend)(app_, activate_sel, YES);

//     return {};
// }

// Domain::Expected<void, PlatformErrorInfo>
// MacOSPlatform::hide_window(PlatformWindowHandle& handle) {
//     auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
//     if (!macos_handle || !macos_handle->window) {
//         return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     SEL order_out_sel = sel_registerName("orderOut:");
//     ((void(*)(id, SEL, id))objc_msgSend)(macos_handle->window, order_out_sel, nullptr);

//     return {};
// }

// Domain::Expected<void, PlatformErrorInfo>
// MacOSPlatform::close_window(PlatformWindowHandle& handle) {
//     auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
//     if (!macos_handle || !macos_handle->window) {
//         return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     SEL close_sel = sel_registerName("close");
//     ((void(*)(id, SEL))objc_msgSend)(macos_handle->window, close_sel);

//     should_close_ = true;  // 标记窗口应该关闭

//     return {};
// }

// Domain::Expected<void, PlatformErrorInfo>
// MacOSPlatform::resize_window(PlatformWindowHandle& handle, Domain::WindowSize size) {
//     auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
//     if (!macos_handle || !macos_handle->window) {
//         return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     SEL frame_sel = sel_registerName("frame");
//     CGRect frame = ((CGRect(*)(id, SEL))objc_msgSend)(macos_handle->window, frame_sel);
//     frame.size.width = size.width();
//     frame.size.height = size.height();

//     SEL set_frame_sel = sel_registerName("setFrame:display:");
//     ((void(*)(id, SEL, CGRect, BOOL))objc_msgSend)(macos_handle->window, set_frame_sel, frame, YES);

//     return {};
// }

// Domain::Expected<void, PlatformErrorInfo>
// MacOSPlatform::move_window(PlatformWindowHandle& handle, Domain::WindowPosition position) {
//     auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
//     if (!macos_handle || !macos_handle->window) {
//         return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     SEL frame_sel = sel_registerName("frame");
//     CGRect frame = ((CGRect(*)(id, SEL))objc_msgSend)(macos_handle->window, frame_sel);
//     frame.origin.x = position.x();
//     frame.origin.y = position.y();

//     SEL set_frame_sel = sel_registerName("setFrame:display:");
//     ((void(*)(id, SEL, CGRect, BOOL))objc_msgSend)(macos_handle->window, set_frame_sel, frame, YES);

//     return {};
// }

// Domain::Expected<void, PlatformErrorInfo>
// MacOSPlatform::set_title(PlatformWindowHandle& handle, const Domain::WindowTitle& title) {
//     auto* macos_handle = dynamic_cast<MacOSWindowHandle*>(&handle);
//     if (!macos_handle || !macos_handle->window) {
//         return Domain::unexpected_void<PlatformErrorInfo>(PlatformErrorInfo{
//             .error = PlatformError::InvalidHandle,
//             .message = "Invalid window handle"
//         });
//     }

//     Class string_class = (Class)objc_getClass("NSString");
//     SEL string_with_utf8_sel = sel_registerName("stringWithUTF8String:");
//     id title_str = ((id(*)(Class, SEL, const char*))objc_msgSend)(
//         string_class, string_with_utf8_sel, title.value().c_str()
//     );

//     SEL set_title_sel = sel_registerName("setTitle:");
//     ((void(*)(id, SEL, id))objc_msgSend)(macos_handle->window, set_title_sel, title_str);

//     return {};
// }

// void MacOSPlatform::run_event_loop() {
//     // 不使用 NSApp 的 run 方法，因为它会阻塞
//     // 而是使用我们自己的事件循环
//     while (!should_close_) {
//         if (!process_events()) {
//             break;
//         }
//     }
// }

// bool MacOSPlatform::process_events() {
//     Class date_class = (Class)objc_getClass("NSDate");
//     SEL distant_past_sel = sel_registerName("distantPast");
//     id distant_past = ((id(*)(Class, SEL))objc_msgSend)(date_class, distant_past_sel);

//     SEL next_event_sel = sel_registerName("nextEventMatchingMask:untilDate:inMode:dequeue:");
//     id default_mode = ((id(*)(Class, SEL, const char*))objc_msgSend)(
//         (Class)objc_getClass("NSString"), sel_registerName("stringWithUTF8String:"), "kCFRunLoopDefaultMode"
//     );

//     id event = ((id(*)(id, SEL, unsigned long, id, id, BOOL))objc_msgSend)(
//         app_, next_event_sel, ULONG_MAX, distant_past, default_mode, YES
//     );

//     if (event) {
//         // 检查是否是键盘事件
//         SEL type_sel = sel_registerName("type");
//         unsigned long event_type = ((unsigned long(*)(id, SEL))objc_msgSend)(event, type_sel);

//         // 只记录键盘事件，过滤掉鼠标移动等事件
//         // 10 = NSEventTypeKeyDown, 11 = NSEventTypeKeyUp
//         if (event_type == 10 && key_callback_) {
//             // 键盘按下事件
//             SEL keycode_sel = sel_registerName("keyCode");
//             unsigned short keycode = ((unsigned short(*)(id, SEL))objc_msgSend)(event, keycode_sel);

//             SEL modifiers_sel = sel_registerName("modifierFlags");
//             unsigned long modifiers = ((unsigned long(*)(id, SEL))objc_msgSend)(event, modifiers_sel);

//             // 转换为我们的事件格式
//             Domain::Events::Key key = convert_keycode(keycode);
//             Domain::Events::KeyModifier mods = convert_modifiers(modifiers);

//             Domain::Events::KeyPressedEvent key_event(
//                 Domain::Entities::WindowId(0),  // TODO: 获取实际窗口ID
//                 key,
//                 mods,
//                 0,  // unicode char
//                 false  // is_repeat
//             );

//             key_callback_(key_event);
//         }
//         else if (event_type == 11 && key_release_callback_) {
//             // 键盘释放事件（静默处理）
//             SEL keycode_sel = sel_registerName("keyCode");
//             unsigned short keycode = ((unsigned short(*)(id, SEL))objc_msgSend)(event, keycode_sel);

//             SEL modifiers_sel = sel_registerName("modifierFlags");
//             unsigned long modifiers = ((unsigned long(*)(id, SEL))objc_msgSend)(event, modifiers_sel);

//             Domain::Events::Key key = convert_keycode(keycode);
//             Domain::Events::KeyModifier mods = convert_modifiers(modifiers);

//             Domain::Events::KeyReleasedEvent key_event(
//                 Domain::Entities::WindowId(0),
//                 key,
//                 mods
//             );

//             key_release_callback_(key_event);
//         }

//         SEL send_event_sel = sel_registerName("sendEvent:");
//         ((void(*)(id, SEL, id))objc_msgSend)(app_, send_event_sel, event);

//         SEL update_windows_sel = sel_registerName("updateWindows");
//         ((void(*)(id, SEL))objc_msgSend)(app_, update_windows_sel);
//         return true;
//     }

//     // 短暂休眠避免 CPU 占用过高
//     std::this_thread::sleep_for(std::chrono::milliseconds(10));
//     return true;
// }

// bool MacOSPlatform::should_close() const {
//     return should_close_;
// }

// void MacOSPlatform::set_key_callback(KeyCallback callback) {
//     key_callback_ = std::move(callback);
// }

// void MacOSPlatform::set_key_release_callback(KeyReleaseCallback callback) {
//     key_release_callback_ = std::move(callback);
// }

// void MacOSPlatform::set_text_input_callback(TextInputCallback callback) {
//     text_input_callback_ = std::move(callback);
// }

// // ============================================================================
// // 辅助函数：转换 macOS 键码到我们的 Key 枚举
// // ============================================================================
// Domain::Events::Key MacOSPlatform::convert_keycode(unsigned short keycode) {
//     // macOS 键码映射
//     // 参考：https://developer.apple.com/documentation/appkit/nsevent/1535851-keycode
//     switch (keycode) {
//         case 0x00: return Domain::Events::Key::A;
//         case 0x0B: return Domain::Events::Key::B;
//         case 0x08: return Domain::Events::Key::C;
//         case 0x02: return Domain::Events::Key::D;
//         case 0x0E: return Domain::Events::Key::E;
//         case 0x03: return Domain::Events::Key::F;
//         case 0x05: return Domain::Events::Key::G;
//         case 0x04: return Domain::Events::Key::H;
//         case 0x22: return Domain::Events::Key::I;
//         case 0x26: return Domain::Events::Key::J;
//         case 0x28: return Domain::Events::Key::K;
//         case 0x25: return Domain::Events::Key::L;
//         case 0x2E: return Domain::Events::Key::M;
//         case 0x2D: return Domain::Events::Key::N;
//         case 0x1F: return Domain::Events::Key::O;
//         case 0x23: return Domain::Events::Key::P;
//         case 0x0C: return Domain::Events::Key::Q;
//         case 0x0F: return Domain::Events::Key::R;
//         case 0x01: return Domain::Events::Key::S;
//         case 0x11: return Domain::Events::Key::T;
//         case 0x20: return Domain::Events::Key::U;
//         case 0x09: return Domain::Events::Key::V;
//         case 0x0D: return Domain::Events::Key::W;
//         case 0x07: return Domain::Events::Key::X;
//         case 0x10: return Domain::Events::Key::Y;
//         case 0x06: return Domain::Events::Key::Z;

//         // 数字键
//         case 0x1D: return Domain::Events::Key::Num0;
//         case 0x12: return Domain::Events::Key::Num1;
//         case 0x13: return Domain::Events::Key::Num2;
//         case 0x14: return Domain::Events::Key::Num3;
//         case 0x15: return Domain::Events::Key::Num4;
//         case 0x17: return Domain::Events::Key::Num5;
//         case 0x16: return Domain::Events::Key::Num6;
//         case 0x1A: return Domain::Events::Key::Num7;
//         case 0x1C: return Domain::Events::Key::Num8;
//         case 0x19: return Domain::Events::Key::Num9;

//         // 功能键
//         case 0x7A: return Domain::Events::Key::F1;
//         case 0x78: return Domain::Events::Key::F2;
//         case 0x63: return Domain::Events::Key::F3;
//         case 0x76: return Domain::Events::Key::F4;
//         case 0x60: return Domain::Events::Key::F5;
//         case 0x61: return Domain::Events::Key::F6;
//         case 0x62: return Domain::Events::Key::F7;
//         case 0x64: return Domain::Events::Key::F8;
//         case 0x65: return Domain::Events::Key::F9;
//         case 0x6D: return Domain::Events::Key::F10;
//         case 0x67: return Domain::Events::Key::F11;
//         case 0x6F: return Domain::Events::Key::F12;

//         // 特殊键
//         case 0x24: return Domain::Events::Key::Enter;
//         case 0x35: return Domain::Events::Key::Escape;
//         case 0x33: return Domain::Events::Key::Backspace;
//         case 0x30: return Domain::Events::Key::Tab;
//         case 0x31: return Domain::Events::Key::Space;

//         // 方向键
//         case 0x7B: return Domain::Events::Key::Left;
//         case 0x7C: return Domain::Events::Key::Right;
//         case 0x7E: return Domain::Events::Key::Up;
//         case 0x7D: return Domain::Events::Key::Down;

//         // 其他
//         case 0x75: return Domain::Events::Key::Delete;
//         case 0x73: return Domain::Events::Key::Home;
//         case 0x77: return Domain::Events::Key::End;
//         case 0x74: return Domain::Events::Key::PageUp;
//         case 0x79: return Domain::Events::Key::PageDown;

//         default: return Domain::Events::Key::Unknown;
//     }
// }

// // ============================================================================
// // 辅助函数：转换 macOS 修饰符到我们的 KeyModifier 枚举
// // ============================================================================
// Domain::Events::KeyModifier MacOSPlatform::convert_modifiers(unsigned long modifiers) {
//     Domain::Events::KeyModifier result = Domain::Events::KeyModifier::None;

//     // macOS 修饰符标志
//     // NSEventModifierFlagShift   = 1 << 17
//     // NSEventModifierFlagControl = 1 << 18
//     // NSEventModifierFlagOption  = 1 << 19 (Alt)
//     // NSEventModifierFlagCommand = 1 << 20 (Super)

//     if (modifiers & (1 << 17)) {
//         result = result | Domain::Events::KeyModifier::Shift;
//     }
//     if (modifiers & (1 << 18)) {
//         result = result | Domain::Events::KeyModifier::Control;
//     }
//     if (modifiers & (1 << 19)) {
//         result = result | Domain::Events::KeyModifier::Alt;
//     }
//     if (modifiers & (1 << 20)) {
//         result = result | Domain::Events::KeyModifier::Super;
//     }

//     return result;
// }

// } // namespace UILib::Infrastructure

// #endif // __APPLE__
