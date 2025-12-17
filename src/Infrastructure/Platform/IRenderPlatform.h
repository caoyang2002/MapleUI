// // ============================================================================
// // src/Infrastructure/Platform/IRenderPlatform.h
// // DDD Infrastructure Layer: 平台渲染抽象接口
// // ============================================================================
// #pragma once

// #include "../../Domain/UI/Widget.h"
// #include "../../Domain/ValueObjects/Size.h"
// #include "../../Domain/ValueObjects/Position.h"
// #include <string>
// #include <memory>

// namespace UILib::Infrastructure {

// /**
//  * @brief 平台渲染上下文句柄
//  *
//  * 不同平台有不同的实现：
//  * - macOS: NSGraphicsContext / CGContext
//  * - Windows: HDC
//  * - Linux: Cairo Context
//  */
// class RenderContextHandle {
// public:
//     virtual ~RenderContextHandle() = default;
// };

// /**
//  * @brief 平台渲染接口
//  *
//  * 这是Infrastructure层对Domain层提供的渲染服务契约
//  * 职责：提供跨平台的基础绘图能力
//  */
// class IRenderPlatform {
// public:
//     virtual ~IRenderPlatform() = default;

//     // ========== 上下文管理 ==========

//     /**
//      * @brief 为窗口创建渲染上下文
//      * @param window_handle 平台窗口句柄
//      */
//     virtual std::unique_ptr<RenderContextHandle>
//     create_render_context(void* window_handle) = 0;

//     /**
//      * @brief 激活渲染上下文（准备绘图）
//      */
//     virtual void begin_draw(RenderContextHandle& context) = 0;

//     /**
//      * @brief 结束绘图（提交更改）
//      */
//     virtual void end_draw(RenderContextHandle& context) = 0;

//     // ========== 基础图形绘制 ==========

//     /**
//      * @brief 填充矩形
//      */
//     virtual void fill_rect(
//         RenderContextHandle& context,
//         int x, int y, int width, int height,
//         const Domain::UI::Color& color
//     ) = 0;

//     /**
//      * @brief 绘制矩形边框
//      */
//     virtual void draw_rect(
//         RenderContextHandle& context,
//         int x, int y, int width, int height,
//         const Domain::UI::Color& color,
//         int border_width
//     ) = 0;

//     /**
//      * @brief 绘制文本
//      * @param text 文本内容
//      * @param x, y 文本起始位置
//      * @param font_size 字体大小
//      * @param color 文本颜色
//      */
//     virtual void draw_text(
//         RenderContextHandle& context,
//         const std::string& text,
//         int x, int y,
//         int font_size,
//         const Domain::UI::Color& color
//     ) = 0;

//     /**
//      * @brief 绘制线条
//      */
//     virtual void draw_line(
//         RenderContextHandle& context,
//         int x1, int y1, int x2, int y2,
//         const Domain::UI::Color& color,
//         int line_width
//     ) = 0;

//     /**
//      * @brief 清空绘图区域
//      */
//     virtual void clear(
//         RenderContextHandle& context,
//         const Domain::UI::Color& color
//     ) = 0;

//     // ========== 文本测量 ==========

//     /**
//      * @brief 测量文本尺寸
//      */
//     virtual Domain::WindowSize measure_text(
//         const std::string& text,
//         int font_size
//     ) = 0;
// };

// } // namespace UILib::Infrastructure
