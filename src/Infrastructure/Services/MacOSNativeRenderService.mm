// // ============================================================================
// // src/Infrastructure/Services/MacOSNativeRenderService.mm
// // macOS原生控件渲染服务实现
// // ============================================================================
// #ifdef __APPLE__

// #include "MacOSNativeRenderService.h"
// #include "src/Domain/UI/Color.h"
// #import <Cocoa/Cocoa.h>
// #include <iostream>

// namespace UILib::Infrastructure {

// // 静态成员初始化
// std::map<int, std::function<void()>> MacOSNativeRenderService::button_callbacks_;
// std::map<int, std::function<void(const std::string&)>> MacOSNativeRenderService::text_input_callbacks_;
// int MacOSNativeRenderService::next_callback_id_ = 1;

// // ========== MacOSNativeControl 析构 ==========

// MacOSNativeControl::~MacOSNativeControl() {
//     if (ns_control) {
//         @autoreleasepool {
//             NSView* view = (__bridge NSView*)ns_control;
//             [view removeFromSuperview];
//         }
//     }
// }

// // ========== MacOSNativeRenderService 构造/析构 ==========

// MacOSNativeRenderService::MacOSNativeRenderService(void* window_handle)
//     : ns_window_(static_cast<id>(window_handle))
// {
//     if (ns_window_) {
//         @autoreleasepool {
//             NSWindow* window = (__bridge NSWindow*)ns_window_;
//             content_view_ = [window contentView];              // 正确
//             std::cout << "[MacOSNative] Service initialized" << std::endl;
//         }
//     }
// }

// MacOSNativeRenderService::~MacOSNativeRenderService() {
//     button_callbacks_.clear();
//     text_input_callbacks_.clear();
// }

// // ========== 创建Label ==========

// std::unique_ptr<Domain::Services::NativeControlHandle>
// MacOSNativeRenderService::create_label(
//     const std::string& text,
//     int x, int y, int width, int height,
//     int font_size,
//     const Domain::UI::Color& text_color
// ) {
//     @autoreleasepool {
//         CGRect frame = flip_rect(x, y, width, height);

//         NSTextField* label = [[NSTextField alloc] initWithFrame:frame];
//         [label setStringValue:@(text.c_str())];
//         [label setBezeled:NO];
//         [label setDrawsBackground:NO];
//         [label setEditable:NO];
//         [label setSelectable:NO];
//         [label setFont:[NSFont systemFontOfSize:font_size]];

//         NSColor* color = [NSColor colorWithRed:text_color.r/255.0
//                                          green:text_color.g/255.0
//                                           blue:text_color.b/255.0
//                                          alpha:text_color.a/255.0];
//         [label setTextColor:color];

//         NSView* contentView = (__bridge NSView*)content_view_;
//         [contentView addSubview:label];

//         auto handle = std::make_unique<MacOSNativeControl>();
//         handle->ns_control = label;

//         std::cout << "[MacOSNative] Created label: '" << text << "'" << std::endl;

//         return handle;
//     }
// }

// // ========== 创建Button ==========

// void MacOSNativeRenderService::handle_button_click(id self, SEL _cmd, id sender) {
//     @autoreleasepool {
//         NSButton* button = (NSButton*)sender;
//         int tag = (int)[button tag];

//         auto it = button_callbacks_.find(tag);
//         if (it != button_callbacks_.end()) {
//             std::cout << "[MacOSNative] Button clicked, tag: " << tag << std::endl;
//             it->second();
//         }
//     }
// }

// std::unique_ptr<Domain::Services::NativeControlHandle>
// MacOSNativeRenderService::create_button(
//     const std::string& text,
//     int x, int y, int width, int height,
//     std::function<void()> on_click
// ) {
//     @autoreleasepool {
//         CGRect frame = flip_rect(x, y, width, height);

//         NSButton* button = [[NSButton alloc] initWithFrame:frame];
//         [button setTitle:@(text.c_str())];
//         [button setBezelStyle:NSBezelStyleRounded];

//         // 分配唯一ID并保存回调
//         int callback_id = next_callback_id_++;
//         button_callbacks_[callback_id] = on_click;
//         [button setTag:callback_id];

//         // 设置target和action
//         [button setTarget:button];
//         [button setAction:@selector(buttonClicked:)];

//         // 动态添加方法
//         Class buttonClass = [button class];
//         SEL selector = @selector(buttonClicked:);

//         if (![button respondsToSelector:selector]) {
//             IMP imp = (IMP)handle_button_click;
//             class_addMethod(buttonClass, selector, imp, "v@:@");
//         }

//         NSView* contentView = (__bridge NSView*)content_view_;
//         [contentView addSubview:button];

//         auto handle = std::make_unique<MacOSNativeControl>();
//         handle->ns_control = button;
//         handle->callback_id = callback_id;

//         std::cout << "[MacOSNative] Created button: '" << text
//                   << "' with tag: " << callback_id << std::endl;

//         return handle;
//     }
// }

// // ========== 创建TextInput ==========

// void MacOSNativeRenderService::handle_text_changed(id self, SEL _cmd, id notification) {
//     @autoreleasepool {
//         NSTextField* textField = [[notification object] objectForKey:@"NSFieldEditor"];
//         if (!textField) return;

//         NSView* view = [textField superview];
//         if (!view) return;

//         int tag = (int)[view tag];

//         auto it = text_input_callbacks_.find(tag);
//         if (it != text_input_callbacks_.end()) {
//             NSString* text = [textField stringValue];
//             std::string cpp_text = [text UTF8String];
//             it->second(cpp_text);
//         }
//     }
// }

// std::unique_ptr<Domain::Services::NativeControlHandle>
// MacOSNativeRenderService::create_text_input(
//     const std::string& placeholder,
//     int x, int y, int width, int height,
//     std::function<void(const std::string&)> on_text_changed
// ) {
//     @autoreleasepool {
//         CGRect frame = flip_rect(x, y, width, height);

//         NSTextField* textField = [[NSTextField alloc] initWithFrame:frame];
//         [textField setPlaceholderString:@(placeholder.c_str())];
//         [textField setBezeled:YES];
//         [textField setEditable:YES];

//         // 分配唯一ID并保存回调
//         int callback_id = next_callback_id_++;
//         text_input_callbacks_[callback_id] = on_text_changed;
//         [textField setTag:callback_id];

//         // 注册文本改变通知
//         [[NSNotificationCenter defaultCenter]
//             addObserverForName:NSControlTextDidChangeNotification
//             object:textField
//             queue:nil
//             usingBlock:^(NSNotification *note) {
//                 NSTextField* field = (NSTextField*)[note object];
//                 int tag = (int)[field tag];

//                 auto it = text_input_callbacks_.find(tag);
//                 if (it != text_input_callbacks_.end()) {
//                     NSString* text = [field stringValue];
//                     std::string cpp_text = [text UTF8String];
//                     it->second(cpp_text);
//                 }
//             }];

//         NSView* contentView = (__bridge NSView*)content_view_;
//         [contentView addSubview:textField];

//         auto handle = std::make_unique<MacOSNativeControl>();
//         handle->ns_control = textField;
//         handle->callback_id = callback_id;

//         std::cout << "[MacOSNative] Created text input: '" << placeholder
//                   << "' with tag: " << callback_id << std::endl;

//         return handle;
//     }
// }

// // ========== 控件更新方法 ==========

// void MacOSNativeRenderService::update_control_text(
//     Domain::Services::NativeControlHandle& handle,
//     const std::string& text
// ) {
//     auto& mac_handle = dynamic_cast<MacOSNativeControl&>(handle);
//     if (!mac_handle.ns_control) return;

//     @autoreleasepool {
//         NSControl* control = (__bridge NSControl*)mac_handle.ns_control;

//         if ([control isKindOfClass:[NSButton class]]) {
//             [(NSButton*)control setTitle:@(text.c_str())];
//         } else if ([control isKindOfClass:[NSTextField class]]) {
//             [(NSTextField*)control setStringValue:@(text.c_str())];
//         }
//     }
// }

// std::string MacOSNativeRenderService::get_control_text(
//     Domain::Services::NativeControlHandle& handle
// ) {
//     auto& mac_handle = dynamic_cast<MacOSNativeControl&>(handle);
//     if (!mac_handle.ns_control) return "";

//     @autoreleasepool {
//         NSControl* control = (__bridge NSControl*)mac_handle.ns_control;

//         if ([control isKindOfClass:[NSTextField class]]) {
//             NSString* text = [(NSTextField*)control stringValue];
//             return [text UTF8String];
//         }

//         return "";
//     }
// }

// // ========== 可见性和启用状态 ==========

// void MacOSNativeRenderService::set_control_visible(
//     Domain::Services::NativeControlHandle& handle,
//     bool visible
// ) {
//     auto& mac_handle = dynamic_cast<MacOSNativeControl&>(handle);
//     if (!mac_handle.ns_control) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)mac_handle.ns_control;
//         [view setHidden:!visible];
//     }
// }

// void MacOSNativeRenderService::set_control_enabled(
//     Domain::Services::NativeControlHandle& handle,
//     bool enabled
// ) {
//     auto& mac_handle = dynamic_cast<MacOSNativeControl&>(handle);
//     if (!mac_handle.ns_control) return;

//     @autoreleasepool {
//         NSControl* control = (__bridge NSControl*)mac_handle.ns_control;
//         [control setEnabled:enabled];
//     }
// }

// void MacOSNativeRenderService::set_control_position(
//     Domain::Services::NativeControlHandle& handle,
//     int x, int y
// ) {
//     auto& mac_handle = dynamic_cast<MacOSNativeControl&>(handle);
//     if (!mac_handle.ns_control) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)mac_handle.ns_control;
//         NSRect frame = [view frame];

//         NSView* contentView = (__bridge NSView*)content_view_;
//         int view_height = (int)[contentView frame].size.height;
//         int flipped_y = view_height - y - (int)frame.size.height;

//         frame.origin.x = x;
//         frame.origin.y = flipped_y;
//         [view setFrame:frame];
//     }
// }

// void MacOSNativeRenderService::set_control_size(
//     Domain::Services::NativeControlHandle& handle,
//     int width, int height
// ) {
//     auto& mac_handle = dynamic_cast<MacOSNativeControl&>(handle);
//     if (!mac_handle.ns_control) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)mac_handle.ns_control;
//         NSRect frame = [view frame];
//         frame.size.width = width;
//         frame.size.height = height;
//         [view setFrame:frame];
//     }
// }

// // ========== 容器管理 ==========

// void MacOSNativeRenderService::add_control(
//     Domain::Services::NativeControlHandle& handle
// ) {
//     auto& mac_handle = dynamic_cast<MacOSNativeControl&>(handle);
//     if (!mac_handle.ns_control || !content_view_) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)mac_handle.ns_control;
//         NSView* contentView = (__bridge NSView*)content_view_;
//         [contentView addSubview:view];
//     }
// }

// void MacOSNativeRenderService::remove_control(
//     Domain::Services::NativeControlHandle& handle
// ) {
//     auto& mac_handle = dynamic_cast<MacOSNativeControl&>(handle);
//     if (!mac_handle.ns_control) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)mac_handle.ns_control;
//         [view removeFromSuperview];
//     }
// }


// // ========== 自定义 ==========
// void MacOSNativeRenderService::begin_draw() {
//     if (!content_view_) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)content_view_;
//         [[NSGraphicsContext currentContext] saveGraphicsState];
//     }
// }

// void MacOSNativeRenderService::end_draw() {
//     if (!content_view_) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)content_view_;
//         [[NSGraphicsContext currentContext] restoreGraphicsState];
//     }
// }

// void MacOSNativeRenderService::fill_rect(int x, int y, int width, int height,
//                                         const Domain::UI::Color& color) {
//     if (!content_view_) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)content_view_;
//         CGRect rect = flip_rect(x, y, width, height);

//         [NSGraphicsContext saveGraphicsState];

//         NSColor* nsColor = [NSColor colorWithRed:color.r/255.0f
//                                            green:color.g/255.0f
//                                             blue:color.b/255.0f
//                                            alpha:color.a/255.0f];
//         [nsColor setFill];
//         NSRectFill(rect);

//         [NSGraphicsContext restoreGraphicsState];
//     }
// }

// void MacOSNativeRenderService::clear(const Domain::UI::Color& color) {
//     if (!content_view_) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)content_view_;
//         NSRect bounds = [view bounds];

//         [NSGraphicsContext saveGraphicsState];

//         // 假设 Color 有 r(), g(), b(), a() 方法
//         NSColor* nsColor = [NSColor colorWithRed:color.r/255.0f
//                                            green:color.g/255.0f
//                                             blue:color.b/255.0f
//                                            alpha:color.a/255.0f];
//         [nsColor setFill];
//         NSRectFill(bounds);

//         [NSGraphicsContext restoreGraphicsState];
//     }
// }

// void MacOSNativeRenderService::draw_rect(int x, int y, int width, int height,
//                                         const Domain::UI::Color& color, int border_width) {
//     if (!content_view_) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)content_view_;
//         CGRect rect = flip_rect(x, y, width, height);

//         [NSGraphicsContext saveGraphicsState];

//         NSColor* nsColor = [NSColor colorWithRed:color.r/255.0f
//                                            green:color.g/255.0f
//                                             blue:color.b/255.0f
//                                            alpha:color.a/255.0f];
//         [nsColor setStroke];

//         NSBezierPath* path = [NSBezierPath bezierPathWithRect:rect];
//         [path setLineWidth:border_width];
//         [path stroke];

//         [NSGraphicsContext restoreGraphicsState];
//     }
// }

// void MacOSNativeRenderService::draw_text(const std::string& text, int x, int y,
//                                         int font_size, const Domain::UI::Color& color) {
//     if (!content_view_) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)content_view_;

//         // 测量文本尺寸
//         NSString* nsText = @(text.c_str());
//         NSFont* font = [NSFont systemFontOfSize:font_size];
//         NSDictionary* attributes = @{NSFontAttributeName: font};
//         NSSize textSize = [nsText sizeWithAttributes:attributes];

//         // 翻转Y坐标
//         CGRect rect = flip_rect(x, y, textSize.width, textSize.height);

//         [NSGraphicsContext saveGraphicsState];

//         NSColor* nsColor = [NSColor colorWithRed:color.r/255.0f
//                                            green:color.g/255.0f
//                                             blue:color.b/255.0f
//                                            alpha:color.a/255.0f];

//         NSDictionary* drawAttributes = @{
//             NSFontAttributeName: font,
//             NSForegroundColorAttributeName: nsColor
//         };

//         [nsText drawAtPoint:NSMakePoint(rect.origin.x, rect.origin.y)
//              withAttributes:drawAttributes];

//         [NSGraphicsContext restoreGraphicsState];
//     }
// }

// void MacOSNativeRenderService::draw_line(int x1, int y1, int x2, int y2,
//                                         const Domain::UI::Color& color, int line_width) {
//     if (!content_view_) return;

//     @autoreleasepool {
//         NSView* view = (__bridge NSView*)content_view_;

//         CGRect rect1 = flip_rect(x1, y1, 0, 0);
//         CGRect rect2 = flip_rect(x2, y2, 0, 0);

//         [NSGraphicsContext saveGraphicsState];

//         NSColor* nsColor = [NSColor colorWithRed:color.r/255.0f
//                                            green:color.g/255.0f
//                                             blue:color.b/255.0f
//                                            alpha:color.a/255.0f];
//         [nsColor setStroke];

//         NSBezierPath* path = [NSBezierPath bezierPath];
//         [path moveToPoint:NSMakePoint(rect1.origin.x, rect1.origin.y)];
//         [path lineToPoint:NSMakePoint(rect2.origin.x, rect2.origin.y)];
//         [path setLineWidth:line_width];
//         [path stroke];

//         [NSGraphicsContext restoreGraphicsState];
//     }
// }


// // ========== 辅助方法 ==========

// CGRect MacOSNativeRenderService::flip_rect(int x, int y, int width, int height) {
//     @autoreleasepool {
//         NSView* contentView = (__bridge NSView*)content_view_;
//         int view_height = (int)[contentView frame].size.height;
//         int flipped_y = view_height - y - height;
//         return CGRectMake(x, flipped_y, width, height);
//     }
// }

// Domain::WindowSize MacOSNativeRenderService::measure_text(
//     const std::string& text,
//     int font_size
// ) {
//     @autoreleasepool {
//         NSString* nsText = @(text.c_str());
//         NSFont* font = [NSFont systemFontOfSize:font_size];
//         NSDictionary* attributes = @{NSFontAttributeName: font};
//         NSSize size = [nsText sizeWithAttributes:attributes];

//         return Domain::WindowSize((int)size.width, (int)size.height);
//     }
// }

// } // namespace UILib::Infrastructure

// #endif // __APPLE__
