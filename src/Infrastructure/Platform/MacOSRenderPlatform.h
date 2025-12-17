// // ============================================================================
// // src/Infrastructure/Platform/MacOSRenderPlatform.h
// // DDD Infrastructure Layer: macOS 平台渲染实现
// // ============================================================================
// #pragma once

// #ifdef __APPLE__

// #include "IRenderPlatform.h"
// #include <objc/objc.h>
// #include <objc/runtime.h>
// #include <objc/message.h>
// #include <CoreGraphics/CoreGraphics.h>

// namespace UILib::Infrastructure {

// /**
//  * @brief macOS 渲染上下文句柄
//  */
// class MacOSRenderContext : public RenderContextHandle {
// public:
//     id ns_window{nullptr};      // NSWindow*
//     id ns_view{nullptr};         // NSView*
//     CGContextRef cg_context{nullptr};  // CGContext

//     MacOSRenderContext(id window, id view)
//         : ns_window(window), ns_view(view) {}

//     ~MacOSRenderContext() override = default;
// };

// /**
//  * @brief macOS 平台渲染实现
//  *
//  * 使用 Cocoa/Quartz 2D API 进行绘图
//  */
// class MacOSRenderPlatform : public IRenderPlatform {
// public:
//     MacOSRenderPlatform() = default;
//     ~MacOSRenderPlatform() override = default;

//     // ========== 上下文管理 ==========

//     std::unique_ptr<RenderContextHandle>
//     create_render_context(void* window_handle) override;

//     void begin_draw(RenderContextHandle& context) override;
//     void end_draw(RenderContextHandle& context) override;

//     // ========== 基础图形绘制 ==========

//     void fill_rect(
//         RenderContextHandle& context,
//         int x, int y, int width, int height,
//         const Domain::UI::Color& color
//     ) override;

//     void draw_rect(
//         RenderContextHandle& context,
//         int x, int y, int width, int height,
//         const Domain::UI::Color& color,
//         int border_width
//     ) override;

//     void draw_text(
//         RenderContextHandle& context,
//         const std::string& text,
//         int x, int y,
//         int font_size,
//         const Domain::UI::Color& color
//     ) override;

//     void draw_line(
//         RenderContextHandle& context,
//         int x1, int y1, int x2, int y2,
//         const Domain::UI::Color& color,
//         int line_width
//     ) override;

//     void clear(
//         RenderContextHandle& context,
//         const Domain::UI::Color& color
//     ) override;

//     Domain::WindowSize measure_text(
//         const std::string& text,
//         int font_size
//     ) override;

// private:
//     /**
//      * @brief 转换颜色到 CGColor
//      */
//     CGColorRef create_cg_color(const Domain::UI::Color& color);

//     /**
//      * @brief macOS 坐标系转换（Y轴翻转）
//      */
//     int convert_y_coordinate(int y, int height, int view_height);
// };

// } // namespace UILib::Infrastructure

// #endif // __APPLE__
