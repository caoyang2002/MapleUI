// ============================================================================
// src/Domain/UI/Label.h
// 标签组件（支持原生控件）
// ============================================================================
#ifndef LABEL_H
#define LABEL_H

#include "Widget.h"
#include <string>

namespace UILib::Domain::UI {

class Label : public Widget {
private:
    std::string text_;
    int font_size_{14};

public:
    explicit Label(const std::string& text = "", WidgetId id = WidgetId(0))
        : Widget(id)
        , text_(text)
    {
        set_background_color(Color::Transparent());
        set_foreground_color(Color::Black());
        set_border_width(0);
        set_size(100, 20);
        set_enabled(false);  // 标签不响应交互
    }

    // ========== 文本属性 ==========

    void set_text(const std::string& text) {
        text_ = text;

        if (native_control_ && render_service_) {
            render_service_->update_control_text(*native_control_, text);
        }
    }

    std::string text() const { return text_; }

    void set_font_size(int size) { font_size_ = size; }
    int font_size() const { return font_size_; }

    // ========== 渲染 ==========

    void render() override {
        LOG_DEBUG("Label render:", text_);

        if (!is_visible() || !render_service_) {
            return;
        }

        // 使用原生控件
        if (use_native_control_ && !native_control_) {
            auto rect = bounds();
            native_control_ = render_service_->create_label(
                text_,
                rect.x, rect.y, rect.width, rect.height,
                font_size_,
                foreground_color()
            );
            LOG_DEBUG("Label 原生控件已创建");
        }
        // 否则使用自定义绘制（在不支持原生控件的平台）
        else if (!use_native_control_) {
            render_custom();
        }
    }

protected:
    bool should_use_native_control() const override {
        return true;  // Label优先使用原生控件
    }

    void render_custom() {
        // 自定义绘制实现（用于不支持原生控件的平台）
        if (text_.empty()) return;

        auto rect = bounds();

        if (background_color().a > 0) {
            render_service_->fill_rect(
                rect.x, rect.y, rect.width, rect.height,
                background_color()
            );
        }

        int text_x = rect.x;
        int text_y = rect.y + font_size_;

        render_service_->draw_text(
            text_,
            text_x, text_y,
            font_size_,
            foreground_color()
        );
    }

    // 标签不处理鼠标事件
    bool handle_mouse_press(int, int) override { return false; }
    bool handle_mouse_release(int, int) override { return false; }
    bool handle_mouse_move(int, int) override { return false; }
};

} // namespace UILib::Domain::UI

#endif // LABEL_H
