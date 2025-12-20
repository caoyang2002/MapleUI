// ============================================================================
// src/Domain/Aggregates/UITreeAggregate.cpp - 修复 rebuildVirtualTree
// ============================================================================
#include "UITreeAggregate.h"

namespace MapleUI::Domain::Aggregates {

UITreeAggregate::UITreeAggregate(std::shared_ptr<Entities::Window> window)
    : rootWindow_(std::move(window))
{
    if (!rootWindow_) {
        throw std::invalid_argument("Root window cannot be null");
    }
    rebuildVirtualTree();
}

Entities::WindowId UITreeAggregate::getId() const {
    return rootWindow_->getId();
}

std::shared_ptr<Entities::Window> UITreeAggregate::getWindow() const {
    return rootWindow_;
}

void UITreeAggregate::addWidget(std::shared_ptr<Entities::Widget> widget) {
    std::lock_guard lock(mutex_);

    if (!widget) {
        throw std::invalid_argument("Widget cannot be null");
    }

    if (widgets_.find(widget->getId()) != widgets_.end()) {
        throw std::logic_error("Widget already exists in this tree");
    }

    if (!widget->validate()) {
        throw std::logic_error("Widget validation failed");
    }

    widgets_[widget->getId()] = widget;
    rootWindow_->attachWidget(widget->getId());

    markDirty();
    collectDomainEvents();

    aggregateEvents_.push_back(
        std::make_shared<Events::WidgetAddedToTreeEvent>(
            getId(), widget->getId()));
}

void UITreeAggregate::removeWidget(Entities::WidgetId widgetId) {
    std::lock_guard lock(mutex_);

    auto it = widgets_.find(widgetId);
    if (it == widgets_.end()) {
        throw std::logic_error("Widget not found in this tree");
    }

    rootWindow_->detachWidget(widgetId);
    widgets_.erase(it);

    markDirty();
    collectDomainEvents();

    aggregateEvents_.push_back(
        std::make_shared<Events::WidgetRemovedFromTreeEvent>(
            getId(), widgetId));
}

void UITreeAggregate::updateWidget(std::shared_ptr<Entities::Widget> widget) {
    std::lock_guard lock(mutex_);

    if (!widget) {
        throw std::invalid_argument("Widget cannot be null");
    }

    auto it = widgets_.find(widget->getId());
    if (it == widgets_.end()) {
        throw std::logic_error("Widget not found in this tree");
    }

    if (!widget->validate()) {
        throw std::logic_error("Widget validation failed");
    }

    it->second = widget;
    markDirty();
    collectDomainEvents();
}

void UITreeAggregate::batchUpdate(std::function<void(UITreeAggregate&)> operation) {
    std::lock_guard lock(mutex_);

    operation(*this);

    if (!validate()) {
        throw std::logic_error("Batch operation violated aggregate invariants");
    }

    markDirty();
}

std::shared_ptr<Services::VirtualTree::VNode> UITreeAggregate::getVirtualTree() {
    std::lock_guard lock(mutex_);

    if (isDirty_) {
        rebuildVirtualTree();
    }

    return virtualTree_;
}

void UITreeAggregate::rebuildVirtualTree() {
    std::cout << "🔨 Rebuilding VirtualTree..." << std::endl;

    // 🔧 保存旧的 VTree 以保留 nativeHandle
    auto oldVTree = virtualTree_;

    auto windowNode = std::make_shared<Services::VirtualTree::VNode>(
        Services::VirtualTree::VNodeType::Window);

    windowNode->setProp("title", rootWindow_->getTitle());
    windowNode->setProp("bounds", rootWindow_->getBounds());
    windowNode->setProp("state", static_cast<int>(rootWindow_->getState()));

    size_t index = 0;
    for (const auto& widgetId : rootWindow_->getWidgetIds()) {
        auto it = widgets_.find(widgetId);
        if (it != widgets_.end()) {
            auto widgetNode = createWidgetNode(it->second);

            // 🔧 关键修复：如果旧 VTree 存在，保留 nativeHandle
            if (oldVTree && index < oldVTree->children.size()) {
                auto oldChild = oldVTree->children[index];
                if (oldChild && oldChild->nativeHandle) {
                    widgetNode->nativeHandle = oldChild->nativeHandle;
                    std::cout << "  🔗 Preserved nativeHandle for widget " << index << std::endl;
                }
            }

            windowNode->children.push_back(widgetNode);
            index++;
        }
    }

    virtualTree_ = windowNode;
    isDirty_ = false;

    std::cout << "  ✅ VirtualTree rebuilt with " << windowNode->children.size()
              << " children" << std::endl;
}

std::shared_ptr<Entities::Widget> UITreeAggregate::findWidget(Entities::WidgetId id) const {
    std::lock_guard lock(mutex_);

    auto it = widgets_.find(id);
    return it != widgets_.end() ? it->second : nullptr;
}

size_t UITreeAggregate::getWidgetCount() const {
    std::lock_guard lock(mutex_);
    return widgets_.size();
}

std::vector<std::shared_ptr<Events::DomainEvent>> UITreeAggregate::pullDomainEvents() {
    std::lock_guard lock(mutex_);

    collectDomainEvents();

    auto events = std::move(aggregateEvents_);
    aggregateEvents_.clear();
    return events;
}

bool UITreeAggregate::validate() const {
    if (!rootWindow_->validate()) {
        return false;
    }

    for (const auto& [id, widget] : widgets_) {
        if (!widget->validate()) {
            return false;
        }
    }

    for (const auto& widgetId : rootWindow_->getWidgetIds()) {
        if (widgets_.find(widgetId) == widgets_.end()) {
            return false;
        }
    }

    return true;
}

void UITreeAggregate::markDirty() {
    isDirty_ = true;
}

void UITreeAggregate::collectDomainEvents() {
    auto windowEvents = rootWindow_->pullDomainEvents();
    aggregateEvents_.insert(aggregateEvents_.end(),
        windowEvents.begin(), windowEvents.end());

    for (auto& [id, widget] : widgets_) {
        auto widgetEvents = widget->pullDomainEvents();
        aggregateEvents_.insert(aggregateEvents_.end(),
            widgetEvents.begin(), widgetEvents.end());
    }
}

std::shared_ptr<Services::VirtualTree::VNode> UITreeAggregate::createWidgetNode(
    std::shared_ptr<Entities::Widget> widget
) {
    Services::VirtualTree::VNodeType nodeType;
    switch (widget->getType()) {
        case Entities::WidgetType::Button:
            nodeType = Services::VirtualTree::VNodeType::Button;
            break;
        case Entities::WidgetType::Label:
            nodeType = Services::VirtualTree::VNodeType::Label;
            break;
        case Entities::WidgetType::TextInput:
            nodeType = Services::VirtualTree::VNodeType::TextInput;
            break;
        default:
            nodeType = Services::VirtualTree::VNodeType::Custom;
            break;
    }

    auto node = std::make_shared<Services::VirtualTree::VNode>(nodeType);

    node->setProp("id", widget->getId());
    node->setProp("bounds", widget->getBounds());
    node->setProp("visible", widget->isVisible());
    node->setProp("enabled", widget->isEnabled());

    widget->populateVNode(node);

    return node;
}

} // namespace MapleUI::Domain::Aggregates
