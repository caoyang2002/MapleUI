

// ============================================================================
// src/Domain/Entities/Widget.h
// ============================================================================
#pragma once
#include "../Common/EntityBase.h"
#include "../ValueObjects/Rectangle.h"
#include "WidgetId.h"
#include  "../ValueObjects/Color.h"
#include <string>
#include <functional>
#include <memory>
#include <functional>  // ← 确保包含这个
#include "../Services/Reactive/Signal.h"

namespace MapleUI::Domain::Services::VirtualTree {
    class VNode;
}

namespace MapleUI::Domain::Entities {

    enum class WidgetType {
        Button,
        Label,
        TextInput,
        Column,
        Row,
        Stack,
        Spacer,
        Custom
    };

    class Widget : public Common::EntityBase<WidgetId> {
        protected:
        WidgetType type_;
        ValueObjects::Rectangle bounds_;
        bool visible_;
        bool enabled_;


        public:
        Widget(WidgetId id, WidgetType type, ValueObjects::Rectangle bounds)
        : EntityBase(id)
        , type_(type)
        , bounds_(bounds)
        , visible_(true)
        , enabled_(true)
        {}

        virtual ~Widget() = default;

        WidgetType getType() const { return type_; }
        const ValueObjects::Rectangle& getBounds() const { return bounds_; }
        bool isVisible() const { return visible_; }
        bool isEnabled() const { return enabled_; }

        void setBounds(ValueObjects::Rectangle bounds) {
            if (bounds_ != bounds) {
                bounds_ = bounds;
                incrementVersion();
            }
        }

        void setVisible(bool visible) {
            if (visible_ != visible) {
                visible_ = visible;
                incrementVersion();
            }
        }

        void setEnabled(bool enabled) {
            if (enabled_ != enabled) {
                enabled_ = enabled;
                incrementVersion();
            }
        }

        bool validate() const override {
            return bounds_.size.isValid();
        }

        virtual void populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) = 0;
    };

    // Button Widget
    class Button : public Widget {
        private:
        std::string title_;
        std::function<void()> clickHandler_;
        int clickCount_;
        std::function<void()> onClick_;  // 🔧 添加这一行

        public:
        Button(WidgetId id, ValueObjects::Rectangle bounds, std::string title)
        : Widget(id, WidgetType::Button, bounds)
        , title_(std::move(title))
        , clickCount_(0)
        {}

        const std::string& getTitle() const { return title_; }
        int getClickCount() const { return clickCount_; }

        void setTitle(std::string title) {
            if (title_ != title) {
                title_ = std::move(title);
                incrementVersion();
            }
        }

        // 🔧 添加 setter
        void setOnClick(std::function<void()> handler) {
            onClick_ = std::move(handler);
        }

        void click() {
            if (enabled_ && onClick_) {
                clickCount_++;
                onClick_();
            }
        }


        void populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) override;
    };

    // Label Widget
    class Label : public Widget {
        private:
        std::string text_;
        int fontSize_;
        ValueObjects::Color color_;
        std::shared_ptr<Services::Reactive::Signal<std::string>> boundSignal_;

        public:
        Label(WidgetId id, ValueObjects::Rectangle bounds, std::string text)
        : Widget(id, WidgetType::Label, bounds)
        , text_(std::move(text))
        , fontSize_(14)
        , color_(ValueObjects::Color::Black())
        {}

        const std::string& getText() const { return text_; }
        int getFontSize() const { return fontSize_; }
        const ValueObjects::Color& getColor() const { return color_; }

        void setText(std::string text) {
            if (text_ != text) {
                text_ = std::move(text);
                incrementVersion();
            }
        }

        void setFontSize(int size) {
            if (fontSize_ != size) {
                fontSize_ = size;
                incrementVersion();
            }
        }

        void setColor(ValueObjects::Color color) {
            if (color_ != color) {
                color_ = color;
                incrementVersion();
            }
        }

        void populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) override;
        // 🔧 新增：绑定到 Signal
           void bindToSignal(std::shared_ptr<Services::Reactive::Signal<std::string>> signal) {
               boundSignal_ = signal;

               // 立即同步当前值
               text_ = signal->get();

               // 订阅未来的变化
               signal->watch([this](const std::string& newText) {
                   if (text_ != newText) {
                       text_ = newText;
                       incrementVersion();
                   }
               });
           }

           bool isBound() const { return boundSignal_ != nullptr; }



    };

    // TextInput Widget
    class TextInput : public Widget {
        private:
        std::string text_;
        std::string placeholder_;
        bool editable_;
        std::function<void(const std::string&)> changeHandler_;
        std::function<void(const std::string&)> onChange_;  // 🔧 添加这一行

        public:
        TextInput(WidgetId id, ValueObjects::Rectangle bounds)
        : Widget(id, WidgetType::TextInput, bounds)
        , editable_(true)
        {}

        const std::string& getText() const { return text_; }
        const std::string& getPlaceholder() const { return placeholder_; }
        bool isEditable() const { return editable_; }

        void setText(std::string text) {
            if (text_ != text) {
                text_ = std::move(text);
                if (onChange_) {
                    onChange_(text_);
                }
            }
        }

        void setPlaceholder(std::string placeholder) {
            placeholder_ = std::move(placeholder);
        }

        void setEditable(bool editable) {
            editable_ = editable;
        }

        // 🔧 添加 setter
        void setOnChange(std::function<void(const std::string&)> handler) {
            onChange_ = std::move(handler);
        }


        void populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) override;
    };

} // namespace MapleUI::Domain::Entities
