// ============================================================================
// src/Domain/UI/Button.h
// 按钮组件（支持原生控件）
// ============================================================================
#ifndef BUTTON_H
#define BUTTON_H

#include "Widget.h"
#include <string>
#include <iostream>

namespace UILib::Domain::UI {

class Button : public Widget {
private:
    std::string text_;
    int font_size_{14};

public:
    explicit Button(const std::string& text = "Button", WidgetId id = WidgetId(0))
        : Widget(id)
        , text_(text)
    {
        set_background_color(Color::LightGray());
        set_foreground_color(Color::Black());
        set_border_color(Color::Gray());
        set_border_width(2);
        set_size(100, 30);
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

    // ========== 回调设置 ==========

    void set_on_click(std::function<void()> callback) {
        click_callback_ = callback;
    }

    // ========== 渲染 ==========

    void render() override {
        LOG_DEBUG("Button render:", text_);

        if (!is_visible() || !render_service_) {
            return;
        }

        // 使用原生控件
        if (use_native_control_ && !native_control_) {
            auto rect = bounds();

            // 传递点击回调给原生按钮
            native_control_ = render_service_->create_button(
                text_,
                rect.x, rect.y, rect.width, rect.height,
                [this]() {
                    // 原生按钮点击时调用Domain层的回调
                    std::cout << "[Button] '" << text_ << "' clicked!" << std::endl;
                    if (click_callback_) {
                        click_callback_();
                    }
                }
            );

            LOG_DEBUG("Button 原生控件已创建");
        }
        // 自定义绘制
        else if (!use_native_control_) {
            render_custom();
        }
    }

protected:
    bool should_use_native_control() const override {
        return true;  // Button优先使用原生控件
    }

    void render_custom() {
        auto rect = bounds();

        // 根据状态改变颜色
        Color bg = background_color();
        Color border = border_color();

        switch (state()) {
            case WidgetState::Hovered:
                bg = Color(
                    std::min(255, bg.r + 20),
                    std::min(255, bg.g + 20),
                    std::min(255, bg.b + 20)
                );
                border = Color::DarkGray();
                break;

            case WidgetState::Pressed:
                bg = Color(
                    std::max(0, bg.r - 30),
                    std::max(0, bg.g - 30),
                    std::max(0, bg.b - 30)
                );
                border = Color::Black();
                break;

            case WidgetState::Disabled:
                bg = Color::Gray();
                border = Color::LightGray();
                break;

            default:
                break;
        }

        // 绘制背景
        render_service_->fill_rect(
            rect.x, rect.y, rect.width, rect.height,
            bg
        );

        // 绘制边框
        if (border_width() > 0) {
            render_service_->draw_rect(
                rect.x, rect.y, rect.width, rect.height,
                border,
                border_width()
            );
        }

        // 绘制文本（居中）
        if (!text_.empty()) {
            auto text_size = render_service_->measure_text(text_, font_size_);

            int text_x = rect.x + (rect.width - text_size.width()) / 2;
            int text_y = rect.y + (rect.height + font_size_) / 2;

            render_service_->draw_text(
                text_,
                text_x, text_y,
                font_size_,
                foreground_color()
            );
        }
    }

    void on_mouse_press(int x, int y) override {
        std::cout << "[Button] '" << text_ << "' pressed at ("
                  << x << ", " << y << ")" << std::endl;
    }
};

} // namespace UILib::Domain::UI

#endif // BUTTON_H
