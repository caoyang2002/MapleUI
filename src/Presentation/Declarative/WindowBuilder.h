// ============================================================================
// src/Presentation/Declarative/WindowBuilder.h
// ============================================================================
#pragma once
#include "../../Application/DTOs/WindowDTO.h"
#include "../../Domain/ValueObjects/Rectangle.h"
#include "../../Domain/ValueObjects/Style.h"
#include <string>
#include <vector>
#include <memory>

namespace MapleUI::Presentation::Declarative {

class WidgetBuilder;

class WindowBuilder {
private:
    std::string title_;
    int x_ = 100;
    int y_ = 100;
    unsigned width_ = 500;
    unsigned height_ = 400;
    std::vector<std::shared_ptr<WidgetBuilder>> children_;
    Domain::ValueObjects::Style style_;

public:
    WindowBuilder() = default;

    WindowBuilder& title(std::string t) {
        title_ = std::move(t);
        return *this;
    }

    WindowBuilder& position(int x, int y) {
        x_ = x;
        y_ = y;
        return *this;
    }

    WindowBuilder& size(unsigned w, unsigned h) {
        width_ = w;
        height_ = h;
        return *this;
    }

    WindowBuilder& style(Domain::ValueObjects::Style s) {
        style_ = std::move(s);
        return *this;
    }

    WindowBuilder& children(std::vector<std::shared_ptr<WidgetBuilder>> kids) {
        children_ = std::move(kids);
        return *this;
    }

    WindowBuilder& child(std::shared_ptr<WidgetBuilder> kid) {
        children_.push_back(std::move(kid));
        return *this;
    }

    Application::DTOs::CreateWindowRequest build() const {
        Application::DTOs::CreateWindowRequest req;
        req.title = title_;
        req.x = x_;
        req.y = y_;
        req.width = width_;
        req.height = height_;
        req.style = style_;
        return req;
    }

    const std::vector<std::shared_ptr<WidgetBuilder>>& getChildren() const {
        return children_;
    }
};

} // namespace MapleUI::Presentation::Declarative
