// =================================================================
// src/Presentation/Declarative/WidgetBuilder.h
#pragma once

#include "../../Domain/Entities/Widget.h"  // 或 "../../Domain/UI/Widget.h"
#include "../../Domain/ValueObjects/Rectangle.h"

#include <string>
#include <functional>
#include <memory>

namespace MapleUI::Presentation::Declarative {

// 基础 WidgetBuilder - 使用值传递并返回新 ID
class WidgetBuilder {
protected:
    Domain::ValueObjects::Rectangle bounds_;
    bool visible_ = true;
    bool enabled_ = true;

public:
    virtual ~WidgetBuilder() = default;

    // 修改：值传递，返回 pair<widget, newId>
    virtual std::pair<std::shared_ptr<Domain::Entities::Widget>, uint64_t>
    build(uint64_t idCounter) = 0;
};

// ButtonBuilder
class ButtonBuilder : public WidgetBuilder {
private:
    std::string text_;
    std::function<void()> onClick_;

public:
    ButtonBuilder() {
        bounds_.position = Domain::ValueObjects::Position(0, 0);
        bounds_.size = Domain::ValueObjects::Size(100, 30);
    }

    ButtonBuilder& text(std::string t) {
        text_ = std::move(t);
        return *this;
    }

    ButtonBuilder& position(int x, int y) {
        bounds_.position = Domain::ValueObjects::Position(x, y);
        return *this;
    }

    ButtonBuilder& size(unsigned w, unsigned h) {
        bounds_.size = Domain::ValueObjects::Size(w, h);
        return *this;
    }

    ButtonBuilder& onClick(std::function<void()> handler) {
        onClick_ = std::move(handler);
        return *this;
    }

    ButtonBuilder& enabled(bool e) {
        enabled_ = e;
        return *this;
    }

    std::pair<std::shared_ptr<Domain::Entities::Widget>, uint64_t>
    build(uint64_t idCounter) override {
        auto button = std::make_shared<Domain::Entities::Button>(
            Domain::Entities::WidgetId(idCounter),
            bounds_,
            text_
        );

        if (onClick_) {
            button->setOnClick(onClick_);
        }

        button->setEnabled(enabled_);
        button->setVisible(visible_);

        return {button, idCounter + 1};
    }
};

// LabelBuilder
class LabelBuilder : public WidgetBuilder {
private:
    std::string text_;
    int fontSize_ = 14;
    Domain::ValueObjects::Color color_ = Domain::ValueObjects::Color::Black();

public:
    LabelBuilder() {
        bounds_.position = Domain::ValueObjects::Position(0, 0);
        bounds_.size = Domain::ValueObjects::Size(200, 20);
    }

    LabelBuilder& text(std::string t) {
        text_ = std::move(t);
        return *this;
    }

    LabelBuilder& position(int x, int y) {
        bounds_.position = Domain::ValueObjects::Position(x, y);
        return *this;
    }

    LabelBuilder& size(unsigned w, unsigned h) {
        bounds_.size = Domain::ValueObjects::Size(w, h);
        return *this;
    }

    LabelBuilder& fontSize(int size) {
        fontSize_ = size;
        return *this;
    }

    LabelBuilder& color(Domain::ValueObjects::Color c) {
        color_ = c;
        return *this;
    }

    std::pair<std::shared_ptr<Domain::Entities::Widget>, uint64_t>
    build(uint64_t idCounter) override {
        auto label = std::make_shared<Domain::Entities::Label>(
            Domain::Entities::WidgetId(idCounter),
            bounds_,
            text_
        );

        label->setFontSize(fontSize_);
        label->setColor(color_);
        label->setEnabled(enabled_);
        label->setVisible(visible_);

        return {label, idCounter + 1};
    }
};

// TextInputBuilder
class TextInputBuilder : public WidgetBuilder {
private:
    std::string placeholder_;
    std::function<void(const std::string&)> onChange_;

public:
    TextInputBuilder() {
        bounds_.position = Domain::ValueObjects::Position(0, 0);
        bounds_.size = Domain::ValueObjects::Size(200, 25);
    }

    TextInputBuilder& placeholder(std::string p) {
        placeholder_ = std::move(p);
        return *this;
    }

    TextInputBuilder& position(int x, int y) {
        bounds_.position = Domain::ValueObjects::Position(x, y);
        return *this;
    }

    TextInputBuilder& size(unsigned w, unsigned h) {
        bounds_.size = Domain::ValueObjects::Size(w, h);
        return *this;
    }

    TextInputBuilder& onChange(std::function<void(const std::string&)> handler) {
        onChange_ = std::move(handler);
        return *this;
    }

    TextInputBuilder& enabled(bool e) {
        enabled_ = e;
        return *this;
    }

    std::pair<std::shared_ptr<Domain::Entities::Widget>, uint64_t>
    build(uint64_t idCounter) override {
        auto textInput = std::make_shared<Domain::Entities::TextInput>(
            Domain::Entities::WidgetId(idCounter),
            bounds_
        );

        textInput->setPlaceholder(placeholder_);

        if (onChange_) {
            textInput->setOnChange(onChange_);
        }

        textInput->setEnabled(enabled_);
        textInput->setVisible(visible_);

        return {textInput, idCounter + 1};
    }
};

// 便捷工厂函数
inline std::shared_ptr<ButtonBuilder> Button() {
    return std::make_shared<ButtonBuilder>();
}

inline std::shared_ptr<LabelBuilder> Label() {
    return std::make_shared<LabelBuilder>();
}

inline std::shared_ptr<TextInputBuilder> TextInput() {
    return std::make_shared<TextInputBuilder>();
}

} // namespace MapleUI::Presentation::Declarative
