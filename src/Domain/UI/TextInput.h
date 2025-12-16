// ============================================================================
// src/Domain/UI/TextInput.h
// 文本输入框组件（支持原生控件）
// ============================================================================
#ifndef TEXTINPUT_H
#define TEXTINPUT_H

#include "Widget.h"
#include <string>
#include <functional>

namespace UILib::Domain::UI {

    class TextInput : public Widget {
        public:
        using TextChangedCallback = std::function<void(const std::string&)>;

        private:
        std::string text_;
        std::string placeholder_;
        int font_size_{14};
        TextChangedCallback text_changed_callback_;

        public:
        explicit TextInput(const std::string& placeholder = "", WidgetId id = WidgetId(0))
        : Widget(id)
        , placeholder_(placeholder)
        {
            set_background_color(Color::White());
            set_foreground_color(Color::Black());
            set_border_color(Color::Gray());
            set_border_width(1);
            set_size(200, 30);
        }

        // ========== 文本属性 ==========

        void set_text(const std::string& text) {
            text_ = text;

            if (native_control_ && render_service_) {
                render_service_->update_control_text(*native_control_, text);
            }

            if (text_changed_callback_) {
                text_changed_callback_(text);
            }
        }

        std::string text() const {
            // 如果有原生控件，从控件获取最新文本
            if (native_control_ && render_service_) {
                return render_service_->get_control_text(*native_control_);
            }
            return text_;
        }

        void set_placeholder(const std::string& placeholder) {
            placeholder_ = placeholder;
        }

        std::string placeholder() const { return placeholder_; }

        void set_font_size(int size) { font_size_ = size; }
        int font_size() const { return font_size_; }

        // ========== 回调设置 ==========

        void on_text_changed(TextChangedCallback callback) {
            text_changed_callback_ = std::move(callback);
        }

        // ========== 渲染 ==========

        void render() override {
            LOG_DEBUG("TextInput render");

            if (!is_visible() || !render_service_) {
                return;
            }

            // 使用原生控件
            if (use_native_control_ && !native_control_) {
                auto rect = bounds();

                native_control_ = render_service_->create_text_input(
                    placeholder_,
                    rect.x, rect.y, rect.width, rect.height,
                    [this](const std::string& new_text) {
                        text_ = new_text;
                        if (text_changed_callback_) {
                            text_changed_callback_(new_text);
                        }
                    }
                );

                // 如果已有文本，设置到原生控件
                if (!text_.empty()) {
                    render_service_->update_control_text(*native_control_, text_);
                }

                LOG_DEBUG("TextInput 原生控件已创建");
            }
            // 自定义绘制
            else if (!use_native_control_) {
                render_custom();
            }
        }

        protected:
        bool should_use_native_control() const override {
            return true;  // TextInput优先使用原生控件
        }

        void render_custom() {
            auto rect = bounds();

            // 根据状态改变边框颜色
            Color border = border_color();
            if (state() == WidgetState::Focused) {
                border = Color::Blue();
            } else if (state() == WidgetState::Hovered) {
                border = Color::DarkGray();
            }

            // 绘制背景
            render_service_->fill_rect(
                rect.x, rect.y, rect.width, rect.height,
                background_color()
            );

            // 绘制边框
            if (border_width() > 0) {
                render_service_->draw_rect(
                    rect.x, rect.y, rect.width, rect.height,
                    border,
                    border_width()
                );
            }

            // 绘制文本或占位符
            int text_x = rect.x + 5;
            int text_y = rect.y + (rect.height + font_size_) / 2;

            if (!text_.empty()) {
                render_service_->draw_text(
                    text_,
                    text_x, text_y,
                    font_size_,
                    foreground_color()
                );
            } else if (!placeholder_.empty()) {
                render_service_->draw_text(
                    placeholder_,
                    text_x, text_y,
                    font_size_,
                    Color::Gray()
                );
            }
        }
    };

} // namespace UILib::Domain::UI

#endif // TEXTINPUT_H
