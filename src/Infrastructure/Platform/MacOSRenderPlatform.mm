// // ============================================================================
// // src/Infrastructure/Platform/MacOSRenderPlatform.cpp (完全重构版)
// // ============================================================================
// #ifdef __APPLE__

// #include "MacOSRenderPlatform.h"
// #include <iostream>
// #include <vector>
// #include <memory>
// #include <functional>

// namespace UILib::Infrastructure {

// // ========== 绘图指令系统 ==========

// enum class DrawCommandType {
//     FillRect,
//     DrawRect,
//     DrawText,
//     DrawLine,
//     Clear
// };

// struct DrawCommand {
//     DrawCommandType type;

//     // 通用参数
//     int x, y, width, height;
//     Domain::UI::Color color;

//     // 文本相关
//     std::string text;
//     int font_size;

//     // 边框相关
//     int border_width;

//     // 线条相关
//     int x2, y2;
// };

// // 全局绘图指令队列（临时方案）
// static std::vector<DrawCommand> g_draw_commands;
// static bool g_needs_redraw = false;

// // ========== 自定义View类（支持持久化绘图）==========

// id create_custom_render_view_class() {
//     static Class custom_view_class = nullptr;

//     if (custom_view_class) {
//         return (id)custom_view_class;
//     }

//     Class ns_view_class = (Class)objc_getClass("NSView");
//     custom_view_class = objc_allocateClassPair(ns_view_class, "CustomRenderView", 0);

//     // ========== drawRect: 实现 ==========
//     SEL draw_rect_sel = sel_registerName("drawRect:");

//     IMP draw_rect_imp = imp_implementationWithBlock(^(id self, CGRect dirtyRect) {
//         std::cout << "[CustomView] drawRect called, commands: " << g_draw_commands.size() << std::endl;

//         // 获取CGContext
//         Class ns_graphics_context_class = (Class)objc_getClass("NSGraphicsContext");
//         SEL current_context_sel = sel_registerName("currentContext");
//         id ns_graphics_context = ((id(*)(Class, SEL))objc_msgSend)(
//             ns_graphics_context_class, current_context_sel
//         );

//         if (!ns_graphics_context) {
//             std::cerr << "[CustomView] No graphics context!" << std::endl;
//             return;
//         }

//         SEL cg_context_sel = sel_registerName("CGContext");
//         CGContextRef context = (CGContextRef)((void*(*)(id, SEL))objc_msgSend)(
//             ns_graphics_context, cg_context_sel
//         );

//         if (!context) {
//             std::cerr << "[CustomView] No CGContext!" << std::endl;
//             return;
//         }

//         // 获取view高度用于坐标转换
//         SEL frame_sel = sel_registerName("frame");
//         CGRect view_frame = ((CGRect(*)(id, SEL))objc_msgSend)(self, frame_sel);
//         int view_height = static_cast<int>(view_frame.size.height);

//         // 执行所有绘图指令
//         for (const auto& cmd : g_draw_commands) {
//             switch (cmd.type) {
//                 case DrawCommandType::FillRect: {
//                     int flipped_y = view_height - cmd.y - cmd.height;
//                     CGRect rect = CGRectMake(cmd.x, flipped_y, cmd.width, cmd.height);

//                     CGContextSetRGBFillColor(context,
//                         cmd.color.r / 255.0f,
//                         cmd.color.g / 255.0f,
//                         cmd.color.b / 255.0f,
//                         cmd.color.a / 255.0f
//                     );
//                     CGContextFillRect(context, rect);
//                     break;
//                 }

//                 case DrawCommandType::DrawRect: {
//                     int flipped_y = view_height - cmd.y - cmd.height;
//                     CGRect rect = CGRectMake(cmd.x, flipped_y, cmd.width, cmd.height);

//                     CGContextSetRGBStrokeColor(context,
//                         cmd.color.r / 255.0f,
//                         cmd.color.g / 255.0f,
//                         cmd.color.b / 255.0f,
//                         cmd.color.a / 255.0f
//                     );
//                     CGContextSetLineWidth(context, cmd.border_width);
//                     CGContextStrokeRect(context, rect);
//                     break;
//                 }

//                 case DrawCommandType::DrawText: {
//                     // 创建NSString
//                     Class string_class = (Class)objc_getClass("NSString");
//                     SEL string_with_utf8_sel = sel_registerName("stringWithUTF8String:");
//                     id ns_string = ((id(*)(Class, SEL, const char*))objc_msgSend)(
//                         string_class, string_with_utf8_sel, cmd.text.c_str()
//                     );

//                     // 创建字体
//                     Class font_class = (Class)objc_getClass("NSFont");
//                     SEL system_font_sel = sel_registerName("systemFontOfSize:");
//                     id ns_font = ((id(*)(Class, SEL, CGFloat))objc_msgSend)(
//                         font_class, system_font_sel, static_cast<CGFloat>(cmd.font_size)
//                     );

//                     // 创建颜色
//                     Class ns_color_class = (Class)objc_getClass("NSColor");
//                     SEL color_with_rgba_sel = sel_registerName("colorWithRed:green:blue:alpha:");
//                     id ns_color = ((id(*)(Class, SEL, CGFloat, CGFloat, CGFloat, CGFloat))objc_msgSend)(
//                         ns_color_class, color_with_rgba_sel,
//                         cmd.color.r / 255.0, cmd.color.g / 255.0,
//                         cmd.color.b / 255.0, cmd.color.a / 255.0
//                     );

//                     // 创建属性字典
//                     Class dict_class = (Class)objc_getClass("NSMutableDictionary");
//                     SEL dict_sel = sel_registerName("dictionary");
//                     id attributes = ((id(*)(Class, SEL))objc_msgSend)(dict_class, dict_sel);

//                     SEL set_object_sel = sel_registerName("setObject:forKey:");
//                     id font_key = ((id(*)(Class, SEL, const char*))objc_msgSend)(
//                         string_class, string_with_utf8_sel, "NSFont"
//                     );
//                     ((void(*)(id, SEL, id, id))objc_msgSend)(attributes, set_object_sel, ns_font, font_key);

//                     id color_key = ((id(*)(Class, SEL, const char*))objc_msgSend)(
//                         string_class, string_with_utf8_sel, "NSColor"
//                     );
//                     ((void(*)(id, SEL, id, id))objc_msgSend)(attributes, set_object_sel, ns_color, color_key);

//                     // 绘制文本
//                     int flipped_y = view_height - cmd.y - cmd.font_size;
//                     CGPoint point = CGPointMake(cmd.x, flipped_y);

//                     SEL draw_at_point_sel = sel_registerName("drawAtPoint:withAttributes:");
//                     ((void(*)(id, SEL, CGPoint, id))objc_msgSend)(
//                         ns_string, draw_at_point_sel, point, attributes
//                     );
//                     break;
//                 }

//                 case DrawCommandType::DrawLine: {
//                     int flipped_y1 = view_height - cmd.y;
//                     int flipped_y2 = view_height - cmd.y2;

//                     CGContextSetRGBStrokeColor(context,
//                         cmd.color.r / 255.0f,
//                         cmd.color.g / 255.0f,
//                         cmd.color.b / 255.0f,
//                         cmd.color.a / 255.0f
//                     );
//                     CGContextSetLineWidth(context, cmd.border_width);

//                     CGContextBeginPath(context);
//                     CGContextMoveToPoint(context, cmd.x, flipped_y1);
//                     CGContextAddLineToPoint(context, cmd.x2, flipped_y2);
//                     CGContextStrokePath(context);
//                     break;
//                 }

//                 case DrawCommandType::Clear: {
//                     CGContextSetRGBFillColor(context,
//                         cmd.color.r / 255.0f,
//                         cmd.color.g / 255.0f,
//                         cmd.color.b / 255.0f,
//                         cmd.color.a / 255.0f
//                     );
//                     CGContextFillRect(context, view_frame);
//                     break;
//                 }
//             }
//         }

//         std::cout << "[CustomView] drawRect completed" << std::endl;
//     });

//     class_addMethod(custom_view_class, draw_rect_sel, draw_rect_imp,
//                     "v@:{CGRect={CGPoint=dd}{CGSize=dd}}");

//     // 注册类
//     objc_registerClassPair(custom_view_class);

//     std::cout << "[MacOSRender] Custom view class registered" << std::endl;

//     return (id)custom_view_class;
// }

// // ========== MacOSRenderPlatform 实现 ==========

// std::unique_ptr<RenderContextHandle>
// MacOSRenderPlatform::create_render_context(void* window_handle) {
//     id ns_window = static_cast<id>(window_handle);
//     if (!ns_window) {
//         std::cerr << "[MacOSRender] Invalid window handle" << std::endl;
//         return nullptr;
//     }

//     // 创建自定义View
//     Class custom_view_class = (Class)create_custom_render_view_class();
//     SEL alloc_sel = sel_registerName("alloc");
//     id view_alloc = ((id(*)(Class, SEL))objc_msgSend)(custom_view_class, alloc_sel);

//     // 获取窗口frame
//     SEL content_view_sel = sel_registerName("contentView");
//     id old_content_view = ((id(*)(id, SEL))objc_msgSend)(ns_window, content_view_sel);

//     SEL frame_sel = sel_registerName("frame");
//     CGRect frame = ((CGRect(*)(id, SEL))objc_msgSend)(old_content_view, frame_sel);

//     // 初始化view
//     SEL init_with_frame_sel = sel_registerName("initWithFrame:");
//     id ns_view = ((id(*)(id, SEL, CGRect))objc_msgSend)(
//         view_alloc, init_with_frame_sel, frame
//     );

//     if (!ns_view) {
//         std::cerr << "[MacOSRender] Failed to create custom view" << std::endl;
//         return nullptr;
//     }

//     // 设置为窗口的contentView
//     SEL set_content_view_sel = sel_registerName("setContentView:");
//     ((void(*)(id, SEL, id))objc_msgSend)(ns_window, set_content_view_sel, ns_view);

//     std::cout << "[MacOSRender] Custom render view created and set" << std::endl;

//     return std::make_unique<MacOSRenderContext>(ns_window, ns_view);
// }

// void MacOSRenderPlatform::begin_draw(RenderContextHandle& context) {
//     // 清空之前的绘图指令
//     g_draw_commands.clear();
//     std::cout << "[MacOSRender] begin_draw - cleared command queue" << std::endl;
// }

// void MacOSRenderPlatform::end_draw(RenderContextHandle& context) {
//     auto& mac_context = dynamic_cast<MacOSRenderContext&>(context);

//     std::cout << "[MacOSRender] end_draw - " << g_draw_commands.size() << " commands queued" << std::endl;

//     // 强制重绘view
//     SEL set_needs_display_sel = sel_registerName("setNeedsDisplay:");
//     ((void(*)(id, SEL, BOOL))objc_msgSend)(mac_context.ns_view, set_needs_display_sel, YES);

//     // 立即显示
//     SEL display_sel = sel_registerName("display");
//     ((void(*)(id, SEL))objc_msgSend)(mac_context.ns_view, display_sel);

//     std::cout << "[MacOSRender] View display triggered" << std::endl;
// }

// void MacOSRenderPlatform::fill_rect(
//     RenderContextHandle& context,
//     int x, int y, int width, int height,
//     const Domain::UI::Color& color
// ) {
//     DrawCommand cmd;
//     cmd.type = DrawCommandType::FillRect;
//     cmd.x = x;
//     cmd.y = y;
//     cmd.width = width;
//     cmd.height = height;
//     cmd.color = color;

//     g_draw_commands.push_back(cmd);

//     std::cout << "[MacOSRender] Queue fill_rect at (" << x << "," << y
//               << ") size(" << width << "," << height << ")" << std::endl;
// }

// void MacOSRenderPlatform::draw_rect(
//     RenderContextHandle& context,
//     int x, int y, int width, int height,
//     const Domain::UI::Color& color,
//     int border_width
// ) {
//     DrawCommand cmd;
//     cmd.type = DrawCommandType::DrawRect;
//     cmd.x = x;
//     cmd.y = y;
//     cmd.width = width;
//     cmd.height = height;
//     cmd.color = color;
//     cmd.border_width = border_width;

//     g_draw_commands.push_back(cmd);

//     std::cout << "[MacOSRender] Queue draw_rect at (" << x << "," << y << ")" << std::endl;
// }

// void MacOSRenderPlatform::draw_text(
//     RenderContextHandle& context,
//     const std::string& text,
//     int x, int y,
//     int font_size,
//     const Domain::UI::Color& color
// ) {
//     DrawCommand cmd;
//     cmd.type = DrawCommandType::DrawText;
//     cmd.x = x;
//     cmd.y = y;
//     cmd.text = text;
//     cmd.font_size = font_size;
//     cmd.color = color;

//     g_draw_commands.push_back(cmd);

//     std::cout << "[MacOSRender] Queue draw_text '" << text << "' at (" << x << "," << y << ")" << std::endl;
// }

// void MacOSRenderPlatform::draw_line(
//     RenderContextHandle& context,
//     int x1, int y1, int x2, int y2,
//     const Domain::UI::Color& color,
//     int line_width
// ) {
//     DrawCommand cmd;
//     cmd.type = DrawCommandType::DrawLine;
//     cmd.x = x1;
//     cmd.y = y1;
//     cmd.x2 = x2;
//     cmd.y2 = y2;
//     cmd.color = color;
//     cmd.border_width = line_width;

//     g_draw_commands.push_back(cmd);
// }

// void MacOSRenderPlatform::clear(
//     RenderContextHandle& context,
//     const Domain::UI::Color& color
// ) {
//     DrawCommand cmd;
//     cmd.type = DrawCommandType::Clear;
//     cmd.color = color;

//     g_draw_commands.push_back(cmd);
// }

// Domain::WindowSize MacOSRenderPlatform::measure_text(
//     const std::string& text,
//     int font_size
// ) {
//     Class string_class = (Class)objc_getClass("NSString");
//     SEL string_with_utf8_sel = sel_registerName("stringWithUTF8String:");
//     id ns_string = ((id(*)(Class, SEL, const char*))objc_msgSend)(
//         string_class, string_with_utf8_sel, text.c_str()
//     );

//     Class font_class = (Class)objc_getClass("NSFont");
//     SEL system_font_sel = sel_registerName("systemFontOfSize:");
//     id ns_font = ((id(*)(Class, SEL, CGFloat))objc_msgSend)(
//         font_class, system_font_sel, static_cast<CGFloat>(font_size)
//     );

//     Class dict_class = (Class)objc_getClass("NSMutableDictionary");
//     SEL dict_sel = sel_registerName("dictionary");
//     id attributes = ((id(*)(Class, SEL))objc_msgSend)(dict_class, dict_sel);

//     SEL set_object_sel = sel_registerName("setObject:forKey:");
//     id font_key = ((id(*)(Class, SEL, const char*))objc_msgSend)(
//         string_class, string_with_utf8_sel, "NSFont"
//     );
//     ((void(*)(id, SEL, id, id))objc_msgSend)(attributes, set_object_sel, ns_font, font_key);

//     SEL size_with_attributes_sel = sel_registerName("sizeWithAttributes:");
//     CGSize size = ((CGSize(*)(id, SEL, id))objc_msgSend)(
//         ns_string, size_with_attributes_sel, attributes
//     );

//     return Domain::WindowSize(
//         static_cast<int>(size.width),
//         static_cast<int>(size.height)
//     );
// }

// } // namespace UILib::Infrastructure

// #endif // __APPLE__
