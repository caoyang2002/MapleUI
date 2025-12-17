// // ============================================================================
// // src/Domain/UI/Canvas.h
// // Canvas作为容器，不使用原生控件
// // ============================================================================
// #ifndef CANVAS_H
// #define CANVAS_H

// #include "Widget.h"
// #include "../Services/IRenderService.h"
// #include "log_macros.h"
// #include <memory>
// #include <vector>
// #include <algorithm>

// namespace UILib::Domain::UI {

// /**
//  * @brief Canvas - UI组件聚合根（容器）
//  *
//  * 注意：Canvas本身不使用原生控件，但其子组件可以使用
//  */
// class Canvas : public Widget {
// public:
//     Canvas() : Widget() {
//         set_background_color(Color::White());
//     }

//     // ========== 组件管理 ==========

//     void add_widget(std::shared_ptr<Widget> widget) {
//         LOG_DEBUG("Canvas添加控件");
//         if (!widget) return;

//         auto it = std::find(children_.begin(), children_.end(), widget);
//         if (it != children_.end()) {
//             return;
//         }

//         add_child(widget);

//         // 传递渲染服务
//         if (render_service_) {
//             widget->set_render_service(render_service_);
//         }
//     }

//     void remove_widget(std::shared_ptr<Widget> widget) {
//         if (!widget) return;
//         remove_child(widget);
//     }

//     void clear_widgets() {
//         children_.clear();
//     }

//     std::shared_ptr<Widget> find_widget(WidgetId id) {
//         for (auto& child : children_) {
//             if (child->id() == id) {
//                 return child;
//             }
//         }
//         return nullptr;
//     }

//     // ========== 事件处理 ==========

//     bool handle_mouse_press(int x, int y) override {
//         if (!is_visible() || !is_enabled()) return false;
//         if (!bounds().contains(x, y)) return false;

//         for (auto it = children_.rbegin(); it != children_.rend(); ++it) {
//             auto& child = *it;
//             if (child && child->is_visible() && child->is_enabled()) {
//                 if (child->handle_mouse_press(x, y)) {
//                     return true;
//                 }
//             }
//         }

//         return Widget::handle_mouse_press(x, y);
//     }

//     bool handle_mouse_release(int x, int y) override {
//         if (!is_visible() || !is_enabled()) return false;

//         for (auto it = children_.rbegin(); it != children_.rend(); ++it) {
//             auto& child = *it;
//             if (child && child->is_visible() && child->is_enabled()) {
//                 if (child->handle_mouse_release(x, y)) {
//                     return true;
//                 }
//             }
//         }

//         return Widget::handle_mouse_release(x, y);
//     }

//     bool handle_mouse_move(int x, int y) override {
//         if (!is_visible() || !is_enabled()) return false;

//         bool handled = false;
//         for (auto& child : children_) {
//             if (child && child->is_visible() && child->is_enabled()) {
//                 if (child->handle_mouse_move(x, y)) {
//                     handled = true;
//                 }
//             }
//         }

//         Widget::handle_mouse_move(x, y);
//         return handled;
//     }

//     // ========== 渲染 ==========

//     void render() override {
//         LOG_DEBUG("Canvas 开始渲染");
//         if (!is_visible()) {
//             LOG_DEBUG("Canvas 不可见");
//             return;
//         }

//         // Canvas不绘制背景（由原生窗口提供）
//         // 只渲染子组件
//         for (auto& child : children_) {
//             if (child && child->is_visible()) {
//                 child->render();
//             }
//         }

//         LOG_DEBUG("Canvas 渲染完成");
//     }

// protected:
//     bool should_use_native_control() const override {
//         return false;  // Canvas是容器，不使用原生控件
//     }
// };

// } // namespace UILib::Domain::UI

// #endif // CANVAS_H
