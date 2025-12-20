// ============================================================================
// src/Domain/Aggregates/UITreeAggregate.h
// ============================================================================
#pragma once
#include "../Entities/Window.h"
#include "../Entities/Widget.h"
#include "../Services/VirtualTree/VNode.h"
#include "../Events/WindowEvent.h"
#include <memory>
#include <unordered_map>
#include <mutex>

namespace MapleUI::Domain::Aggregates {

class UITreeAggregate {
private:
    std::shared_ptr<Entities::Window> rootWindow_;
    std::unordered_map<Entities::WidgetId, std::shared_ptr<Entities::Widget>> widgets_;
    std::shared_ptr<Services::VirtualTree::VNode> virtualTree_;
    bool isDirty_ = false;
    mutable std::mutex mutex_;
    std::vector<std::shared_ptr<Events::DomainEvent>> aggregateEvents_;

public:
    explicit UITreeAggregate(std::shared_ptr<Entities::Window> window);

    Entities::WindowId getId() const;
    std::shared_ptr<Entities::Window> getWindow() const;

    void addWidget(std::shared_ptr<Entities::Widget> widget);
    void removeWidget(Entities::WidgetId widgetId);
    void updateWidget(std::shared_ptr<Entities::Widget> widget);

    void batchUpdate(std::function<void(UITreeAggregate&)> operation);

    std::shared_ptr<Services::VirtualTree::VNode> getVirtualTree();
    void rebuildVirtualTree();

    std::shared_ptr<Entities::Widget> findWidget(Entities::WidgetId id) const;
    size_t getWidgetCount() const;

    // 🔧 新增：获取所有 Widget 的方法
        std::vector<std::shared_ptr<Entities::Widget>> getWidgets() const {
            std::lock_guard lock(mutex_);
            std::vector<std::shared_ptr<Entities::Widget>> result;
            result.reserve(widgets_.size());

            // 按照窗口中的顺序返回 Widget
            for (const auto& widgetId : rootWindow_->getWidgetIds()) {
                auto it = widgets_.find(widgetId);
                if (it != widgets_.end()) {
                    result.push_back(it->second);
                }
            }

            return result;
        }

    std::vector<std::shared_ptr<Events::DomainEvent>> pullDomainEvents();

    bool validate() const;


private:
    void markDirty();
    void collectDomainEvents();
    std::shared_ptr<Services::VirtualTree::VNode> createWidgetNode(
        std::shared_ptr<Entities::Widget> widget
    );
};

} // namespace MapleUI::Domain::Aggregates
