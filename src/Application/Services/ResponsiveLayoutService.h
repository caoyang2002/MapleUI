// ============================================================================
// src/Application/Services/ResponsiveLayoutService.h - 修复死锁问题
// ============================================================================
#pragma once
#include "../../Domain/Services/Layout/ResponsiveLayoutConfig.h"
#include "../../Domain/Entities/WindowId.h"
#include "../../Domain/Aggregates/UITreeAggregate.h"
#include "UIApplicationService.h"
#include <unordered_map>
#include <memory>
#include <iostream>

namespace MapleUI::Application::Services {

class ResponsiveLayoutService {
private:
    using LayoutConfig = Domain::Services::Layout::ResponsiveLayoutConfig;
    using WindowId = Domain::Entities::WindowId;

    std::shared_ptr<UIApplicationService> appService_;
    std::unordered_map<WindowId, std::vector<LayoutConfig>> layoutConfigs_;

public:
    explicit ResponsiveLayoutService(
        std::shared_ptr<UIApplicationService> appService
    ) : appService_(std::move(appService))
    {}

    void registerLayout(WindowId windowId, LayoutConfig config) {
        layoutConfigs_[windowId].push_back(std::move(config));
        std::cout << "✅ Registered responsive layout for window "
                  << windowId.value() << std::endl;
    }

    void clearLayouts(WindowId windowId) {
        layoutConfigs_.erase(windowId);
    }

    void onWindowResize(WindowId windowId, Domain::ValueObjects::Size newSize) {
        auto it = layoutConfigs_.find(windowId);
        if (it == layoutConfigs_.end()) {
            return;
        }

        auto aggregate = appService_->getWindowAggregate(windowId);
        if (!aggregate) {
            std::cout << "⚠️  Window aggregate not found for "
                      << windowId.value() << std::endl;
            return;
        }

        std::cout << "\n🔄 Recalculating layouts for window "
                  << windowId.value() << std::endl;
        std::cout << "   New size: " << newSize.width
                  << "x" << newSize.height << std::endl;

        // 遍历所有布局配置
        for (auto& config : it->second) {
            recalculateLayout(aggregate, config, newSize);
        }

        // 保存更新后的 aggregate
        appService_->saveWindowAggregate(aggregate);

        std::cout << "✅ Layout recalculation complete\n" << std::endl;
    }

    void relayout(WindowId windowId) {
        auto aggregate = appService_->getWindowAggregate(windowId);
        if (!aggregate) return;

        auto window = aggregate->getWindow();
        if (!window) return;

        onWindowResize(windowId, window->getBounds().size);
    }

private:
    void recalculateLayout(
        std::shared_ptr<Domain::Aggregates::UITreeAggregate> aggregate,
        LayoutConfig& config,
        Domain::ValueObjects::Size windowSize
    ) {
        // 1. 计算容器区域
        auto container = config.containerCalculator(windowSize);

        std::cout << "   📦 Container: x=" << container.position.x
                  << " y=" << container.position.y
                  << " w=" << container.size.width
                  << " h=" << container.size.height << std::endl;

        // 2. 准备布局项
        std::vector<Domain::Services::Layout::LayoutItem> items;

        for (size_t i = 0; i < config.widgetIds.size(); ++i) {
            Domain::ValueObjects::Size preferredSize;

            if (i < config.sizeCalculators.size() && config.sizeCalculators[i]) {
                preferredSize = config.sizeCalculators[i]();
            } else {
                auto widget = aggregate->findWidget(config.widgetIds[i]);
                if (widget) {
                    preferredSize = widget->getBounds().size;
                } else {
                    preferredSize = Domain::ValueObjects::Size(100, 40);
                }
            }

            items.emplace_back(nullptr, preferredSize);
        }

        // 3. 使用布局引擎计算
        auto results = config.layoutEngine->layout(items, container);

        std::cout << "   ✨ Calculated " << results.size()
                  << " widget positions" << std::endl;

        // 4. 🔧 关键修复: 直接更新,不使用 batchUpdate (避免死锁)
        for (size_t i = 0; i < results.size() && i < config.widgetIds.size(); ++i) {
            applyLayoutToWidget(aggregate, config.widgetIds[i], results[i].bounds);
        }

        // 5. 手动触发 VTree 重建
        aggregate->rebuildVirtualTree();

        // 6. 调用完成回调
        if (config.onLayoutComplete) {
            config.onLayoutComplete(results);
        }
    }

    void applyLayoutToWidget(
        std::shared_ptr<Domain::Aggregates::UITreeAggregate> aggregate,
        Domain::Entities::WidgetId widgetId,
        Domain::ValueObjects::Rectangle bounds
    ) {
        auto widget = aggregate->findWidget(widgetId);
        if (!widget) {
            std::cout << "   ⚠️  Widget " << widgetId.value()
                      << " not found" << std::endl;
            return;
        }

        // 🔧 读取当前 bounds 用于调试
        auto oldBounds = widget->getBounds();

        std::cout << "   📝 Widget " << widgetId.value() << " before: "
                  << "pos(" << oldBounds.position.x << "," << oldBounds.position.y << ") "
                  << "size(" << oldBounds.size.width << "x" << oldBounds.size.height << ")"
                  << std::endl;

        // 更新 widget 的边界
        widget->setBounds(bounds);

        // 🔧 验证更新是否成功
        auto newBounds = widget->getBounds();

        if (newBounds.position.x != bounds.position.x ||
            newBounds.position.y != bounds.position.y ||
            newBounds.size.width != bounds.size.width ||
            newBounds.size.height != bounds.size.height) {
            std::cerr << "   ❌ setBounds() FAILED!" << std::endl;
            std::cerr << "      Expected: pos(" << bounds.position.x
                      << "," << bounds.position.y
                      << ") size(" << bounds.size.width
                      << "x" << bounds.size.height << ")" << std::endl;
            std::cerr << "      Got:      pos(" << newBounds.position.x
                      << "," << newBounds.position.y
                      << ") size(" << newBounds.size.width
                      << "x" << newBounds.size.height << ")" << std::endl;
        } else {
            std::cout << "   ✅ Widget " << widgetId.value()
                      << ": pos(" << bounds.position.x
                      << "," << bounds.position.y
                      << ") size(" << bounds.size.width
                      << "x" << bounds.size.height << ")" << std::endl;
        }
    }
};

} // namespace MapleUI::Application::Services
