// // ============================================================================
// // src/Infrastructure/Services/RenderServiceAdapter.h
// // DDD Infrastructure Layer: 渲染服务适配器
// // ============================================================================
// #pragma once

// #include "../../Domain/Services/IRenderService.h"
// #include "../Platform/IRenderPlatform.h"
// #include <memory>

// namespace UILib::Infrastructure {

// /**
//  * @brief 渲染服务适配器
//  *
//  * 职责：
//  * - 实现Domain层的IRenderService接口
//  * - 内部委托给Platform层的IRenderPlatform
//  * - 适配器模式：桥接Domain和Infrastructure
//  */
// class RenderServiceAdapter : public Domain::Services::IRenderService {
// private:
//     std::shared_ptr<IRenderPlatform> platform_;
//     std::unique_ptr<RenderContextHandle> context_;

// public:
//     /**
//      * @brief 构造函数
//      * @param platform 平台渲染实现
//      * @param window_handle 窗口句柄（用于创建渲染上下文）
//      */
//     RenderServiceAdapter(
//         std::shared_ptr<IRenderPlatform> platform,
//         void* window_handle
//     )
//         : platform_(std::move(platform))
//     {
//         if (platform_) {
//             context_ = platform_->create_render_context(window_handle);
//         }
//     }

//     ~RenderServiceAdapter() override = default;

//     // ========== 基础图形绘制 ==========

//     void fill_rect(
//         int x, int y, int width, int height,
//         const Domain::UI::Color& color
//     ) override {
//         if (platform_ && context_) {
//             platform_->fill_rect(*context_, x, y, width, height, color);
//         }
//     }

//     void draw_rect(
//         int x, int y, int width, int height,
//         const Domain::UI::Color& border_color,
//         int border_width
//     ) override {
//         if (platform_ && context_) {
//             platform_->draw_rect(*context_, x, y, width, height, border_color, border_width);
//         }
//     }

//     void draw_text(
//         const std::string& text,
//         int x, int y,
//         int font_size,
//         const Domain::UI::Color& color
//     ) override {
//         if (platform_ && context_) {
//             platform_->draw_text(*context_, text, x, y, font_size, color);
//         }
//     }

//     void draw_line(
//         int x1, int y1, int x2, int y2,
//         const Domain::UI::Color& color,
//         int line_width
//     ) override {
//         if (platform_ && context_) {
//             platform_->draw_line(*context_, x1, y1, x2, y2, color, line_width);
//         }
//     }

//     void clear(const Domain::UI::Color& color) override {
//         if (platform_ && context_) {
//             platform_->clear(*context_, color);
//         }
//     }

//     // ========== 文本测量 ==========

//     Domain::WindowSize measure_text(
//         const std::string& text,
//         int font_size
//     ) override {
//         if (platform_) {
//             return platform_->measure_text(text, font_size);
//         }
//         return Domain::WindowSize(0, 0);
//     }

//     // ========== 绘图状态管理 ==========

//     void begin_draw() override {
//         if (platform_ && context_) {
//             platform_->begin_draw(*context_);
//         }
//     }

//     void end_draw() override {
//         if (platform_ && context_) {
//             platform_->end_draw(*context_);
//         }
//     }
// };

// } // namespace UILib::Infrastructure
