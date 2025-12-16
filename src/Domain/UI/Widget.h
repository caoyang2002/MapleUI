// ============================================================================
// src/Domain/UI/Widget.h
// UI组件基类（支持原生控件）
// ============================================================================
#ifndef WIDGET_H
#define WIDGET_H

#include "../ValueObjects/Position.h"
#include "../ValueObjects/Size.h"
#include "../Events/MouseEvent.h"
#include "../Services/IRenderService.h"
#include "log_macros.h"
#include "src/Domain/UI/Color.h"
#include <string>
#include <memory>
#include <vector>
#include <functional>
#include <optional>

namespace UILib::Domain::UI {

class WidgetId {
public:
    explicit WidgetId(uint64_t id = 0) : id_(id) {}
    uint64_t value() const { return id_; }
    bool operator==(const WidgetId& other) const { return id_ == other.id_; }
    bool operator!=(const WidgetId& other) const { return id_ != other.id_; }
private:
    uint64_t id_;
};

enum class WidgetState {
    Normal,
    Hovered,
    Pressed,
    Focused,
    Disabled
};

// struct Color {
//     uint8_t r{255}, g{255}, b{255}, a{255};

//     Color() = default;
//     Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255)
//         : r(r), g(g), b(b), a(a) {}

//     static Color White() { return {255, 255, 255}; }
//     static Color Black() { return {0, 0, 0}; }
//     static Color Red() { return {255, 0, 0}; }
//     static Color Green() { return {0, 255, 0}; }
//     static Color Blue() { return {0, 0, 255}; }
//     static Color Gray() { return {128, 128, 128}; }
//     static Color LightGray() { return {211, 211, 211}; }
//     static Color DarkGray() { return {64, 64, 64}; }
//     static Color Transparent() { return {0, 0, 0, 0}; }
// };

struct Rect {
    int x{0}, y{0}, width{0}, height{0};

    Rect() = default;
    Rect(int x, int y, int w, int h) : x(x), y(y), width(w), height(h) {}

    bool contains(int px, int py) const {
        return px >= x && px < x + width && py >= y && py < y + height;
    }
};

/**
 * @brief Widget基类
 *
 * 设计模式：
 * - 使用原生控件优先策略（如果平台支持）
 * - 否则退回到自定义绘制
 */
class Widget : public std::enable_shared_from_this<Widget> {
public:
    using Ptr = std::shared_ptr<Widget>;
    using ClickCallback = std::function<void()>;

    Widget(WidgetId id = WidgetId(0))
        : id_(id)
        , visible_(true)
        , enabled_(true)
        , state_(WidgetState::Normal)
        , use_native_control_(false)
    {}

    virtual ~Widget() = default;

    // ========== 渲染服务注入 ==========

    virtual void set_render_service(std::shared_ptr<Services::IRenderService> service) {
        render_service_ = service;

        // 判断是否使用原生控件
        if (render_service_ && render_service_->supports_native_controls()) {
            use_native_control_ = should_use_native_control();
        }

        // 级联传递给子组件
        for (auto& child : children_) {
            if (child) {
                child->set_render_service(service);
            }
        }
    }

    std::shared_ptr<Services::IRenderService> render_service() const {
        return render_service_;
    }

    // ========== 基本属性 ==========

    WidgetId id() const { return id_; }

    void set_position(int x, int y) {
        bounds_.x = x;
        bounds_.y = y;

        // 如果已有原生控件，更新位置
        if (native_control_ && render_service_) {
            render_service_->set_control_position(*native_control_, x, y);
        }

        on_position_changed();
    }

    void set_size(int width, int height) {
        bounds_.width = width;
        bounds_.height = height;

        // 如果已有原生控件，更新大小
        if (native_control_ && render_service_) {
            render_service_->set_control_size(*native_control_, width, height);
        }

        on_size_changed();
    }

    void set_bounds(const Rect& rect) {
        bounds_ = rect;

        if (native_control_ && render_service_) {
            render_service_->set_control_position(*native_control_, rect.x, rect.y);
            render_service_->set_control_size(*native_control_, rect.width, rect.height);
        }

        on_position_changed();
        on_size_changed();
    }

    Rect bounds() const { return bounds_; }
    int x() const { return bounds_.x; }
    int y() const { return bounds_.y; }
    int width() const { return bounds_.width; }
    int height() const { return bounds_.height; }

    // ========== 可见性和启用状态 ==========

    void set_visible(bool visible) {
        visible_ = visible;

        if (native_control_ && render_service_) {
            render_service_->set_control_visible(*native_control_, visible);
        }
    }

    bool is_visible() const { return visible_; }

    void set_enabled(bool enabled) {
        enabled_ = enabled;
        if (!enabled) {
            state_ = WidgetState::Disabled;
        }

        if (native_control_ && render_service_) {
            render_service_->set_control_enabled(*native_control_, enabled);
        }
    }

    bool is_enabled() const { return enabled_; }

    // ========== 样式 ==========

    void set_background_color(const Color& color) { bg_color_ = color; }
    Color background_color() const { return bg_color_; }

    void set_foreground_color(const Color& color) { fg_color_ = color; }
    Color foreground_color() const { return fg_color_; }

    void set_border_color(const Color& color) { border_color_ = color; }
    Color border_color() const { return border_color_; }

    void set_border_width(int width) { border_width_ = width; }
    int border_width() const { return border_width_; }

    // ========== 状态 ==========

    WidgetState state() const { return state_; }

    // ========== 事件处理 ==========

    virtual bool handle_mouse_press(int x, int y) {
        if (is_visible() && is_enabled() && bounds_.contains(x, y)) {
            state_ = WidgetState::Pressed;
            on_mouse_press(x, y);
            return true;
        }
        return false;
    }

    virtual bool handle_mouse_release(int x, int y) {
        if (is_visible() && is_enabled()) {
            if (state_ == WidgetState::Pressed && bounds_.contains(x, y)) {
                state_ = WidgetState::Hovered;
                on_mouse_release(x, y);
                on_click();
                return true;
            }
            state_ = WidgetState::Normal;
        }
        return false;
    }

    virtual bool handle_mouse_move(int x, int y) {
        if (is_visible() && is_enabled()) {
            bool inside = bounds_.contains(x, y);
            if (inside && state_ == WidgetState::Normal) {
                state_ = WidgetState::Hovered;
                on_mouse_enter();
                return true;
            } else if (!inside && state_ == WidgetState::Hovered) {
                state_ = WidgetState::Normal;
                on_mouse_leave();
            }
        }
        return false;
    }

    // ========== 回调设置 ==========

    void on_click(ClickCallback callback) { click_callback_ = std::move(callback); }

    // ========== 渲染（纯虚函数）==========

    virtual void render() = 0;

    // ========== 子组件管理 ==========

    virtual void add_child(Ptr child) {
        LOG_DEBUG("添加子组件");
        children_.push_back(child);
        child->parent_ = weak_from_this();

        if (render_service_) {
            child->set_render_service(render_service_);
        }
    }

    virtual void remove_child(Ptr child) {
        children_.erase(
            std::remove(children_.begin(), children_.end(), child),
            children_.end()
        );
    }

    const std::vector<Ptr>& children() const { return children_; }

    std::optional<Ptr> parent() const {
        return parent_.lock() ? std::optional<Ptr>(parent_.lock()) : std::nullopt;
    }

protected:
    // ========== 子类可重写的方法 ==========

    virtual void on_mouse_press(int x, int y) {}
    virtual void on_mouse_release(int x, int y) {}
    virtual void on_mouse_enter() {}
    virtual void on_mouse_leave() {}

    virtual void on_click() {
        if (click_callback_) {
            click_callback_();
        }
    }

    virtual void on_position_changed() {}
    virtual void on_size_changed() {}

    /**
     * @brief 子类决定是否使用原生控件
     * @return true表示优先使用原生控件
     */
    virtual bool should_use_native_control() const {
        return false;  // 默认不使用（Canvas等容器组件）
    }

    // ========== 受保护成员 ==========

    WidgetId id_;
    Rect bounds_;
    bool visible_;
    bool enabled_;
    WidgetState state_;

    Color bg_color_{Color::White()};
    Color fg_color_{Color::Black()};
    Color border_color_{Color::Gray()};
    int border_width_{1};

    ClickCallback click_callback_;

    std::vector<Ptr> children_;
    std::weak_ptr<Widget> parent_;

    // 渲染相关
    std::shared_ptr<Services::IRenderService> render_service_;
    std::unique_ptr<Services::NativeControlHandle> native_control_;
    bool use_native_control_;
};

} // namespace UILib::Domain::UI

#endif // WIDGET_H
