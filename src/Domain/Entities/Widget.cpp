// ============================================================================
// src/Domain/Entities/Widget.cpp - 修复版本
// ============================================================================
#include "Widget.h"
#include "../Services/VirtualTree/VNode.h"
#include <iostream>

namespace MapleUI::Domain::Entities {

// Button 的 populateVNode 实现
void Button::populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) {
    // 基本属性
    node->setProp("title", title_);
    node->setProp("x", bounds_.position.x);
    node->setProp("y", bounds_.position.y);
    node->setProp("width", bounds_.size.width);
    node->setProp("height", bounds_.size.height);
    node->setProp("enabled", enabled_);
    node->setProp("visible", visible_);
    node->setProp("clickCount", clickCount_);

    // 🔧 关键修复：传递 onClick 回调
    if (onClick_) {
        node->setProp("onClick", onClick_);
        std::cout << "✅ Button onClick callback added to VNode" << std::endl;
    } else {
        std::cout << "⚠️  Button has no onClick callback" << std::endl;
    }

    std::cout << "🐛 Button bounds: x=" << bounds_.position.x
              << " y=" << bounds_.position.y
              << " w=" << bounds_.size.width
              << " h=" << bounds_.size.height << std::endl;
}

// Label 的 populateVNode 实现 - 保持不变
void Label::populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) {
    node->setProp("text", text_);
    node->setProp("x", bounds_.position.x);
    node->setProp("y", bounds_.position.y);
    node->setProp("width", bounds_.size.width);
    node->setProp("height", bounds_.size.height);
    node->setProp("fontSize", fontSize_);
    node->setProp("enabled", enabled_);
    node->setProp("visible", visible_);
    node->setProp("color", color_);

    std::cout << "🐛 Label bounds: x=" << bounds_.position.x
              << " y=" << bounds_.position.y
              << " w=" << bounds_.size.width
              << " h=" << bounds_.size.height
              << " text=" << text_ << std::endl;
}

// TextInput 的 populateVNode 实现
void TextInput::populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) {
    node->setProp("text", text_);
    node->setProp("placeholder", placeholder_);
    node->setProp("x", bounds_.position.x);
    node->setProp("y", bounds_.position.y);
    node->setProp("width", bounds_.size.width);
    node->setProp("height", bounds_.size.height);
    node->setProp("editable", editable_);
    node->setProp("enabled", enabled_);
    node->setProp("visible", visible_);

    // 🔧 如果 TextInput 也有 onChange 回调，也需要传递
    if (onChange_) {
        node->setProp("onChange", onChange_);
        std::cout << "✅ TextInput onChange callback added to VNode" << std::endl;
    }
}

} // namespace MapleUI::Domain::Entities
