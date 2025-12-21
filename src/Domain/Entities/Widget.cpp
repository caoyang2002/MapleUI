
// ============================================================================
// src/Domain/Entities/Widget.cpp - 修复 populateVNode 位置传递
// ============================================================================
#include "Widget.h"
#include "../Services/VirtualTree/VNode.h"
#include <iostream>

namespace MapleUI::Domain::Entities {

// Button 的 populateVNode 实现
void Button::populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) {
    // 🔧 关键修复: 从 bounds_ 读取最新的位置和尺寸
    node->setProp("title", title_);
    node->setProp("x", bounds_.position.x);         // ← 确保使用 bounds_
    node->setProp("y", bounds_.position.y);         // ← 确保使用 bounds_
    node->setProp("width", bounds_.size.width);     // ← 确保使用 bounds_
    node->setProp("height", bounds_.size.height);   // ← 确保使用 bounds_
    node->setProp("enabled", enabled_);
    node->setProp("visible", visible_);
    node->setProp("clickCount", clickCount_);

    // 传递 onClick 回调
    if (onClick_) {
        node->setProp("onClick", onClick_);
        std::cout << "✅ Button onClick callback added to VNode" << std::endl;
    }

    // 🐛 调试输出
    std::cout << "🐛 Button bounds: x=" << bounds_.position.x
              << " y=" << bounds_.position.y
              << " w=" << bounds_.size.width
              << " h=" << bounds_.size.height << std::endl;
}

// Label 的 populateVNode 实现
void Label::populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) {
    // 🔧 关键修复: 从 bounds_ 读取最新的位置和尺寸
    node->setProp("text", text_);
    node->setProp("x", bounds_.position.x);         // ← 确保使用 bounds_
    node->setProp("y", bounds_.position.y);         // ← 确保使用 bounds_
    node->setProp("width", bounds_.size.width);     // ← 确保使用 bounds_
    node->setProp("height", bounds_.size.height);   // ← 确保使用 bounds_
    node->setProp("fontSize", fontSize_);
    node->setProp("enabled", enabled_);
    node->setProp("visible", visible_);
    node->setProp("color", color_);

    // 🐛 调试输出
    std::cout << "🐛 Label bounds: x=" << bounds_.position.x
              << " y=" << bounds_.position.y
              << " w=" << bounds_.size.width
              << " h=" << bounds_.size.height
              << " text=" << text_ << std::endl;
}

// TextInput 的 populateVNode 实现
void TextInput::populateVNode(std::shared_ptr<Services::VirtualTree::VNode> node) {
    // 🔧 关键修复: 从 bounds_ 读取最新的位置和尺寸
    node->setProp("text", text_);
    node->setProp("placeholder", placeholder_);
    node->setProp("x", bounds_.position.x);         // ← 确保使用 bounds_
    node->setProp("y", bounds_.position.y);         // ← 确保使用 bounds_
    node->setProp("width", bounds_.size.width);     // ← 确保使用 bounds_
    node->setProp("height", bounds_.size.height);   // ← 确保使用 bounds_
    node->setProp("editable", editable_);
    node->setProp("enabled", enabled_);
    node->setProp("visible", visible_);

    // 传递 onChange 回调
    if (onChange_) {
        node->setProp("onChange", onChange_);
        std::cout << "✅ TextInput onChange callback added to VNode" << std::endl;
    }
}

} // namespace MapleUI::Domain::Entities
