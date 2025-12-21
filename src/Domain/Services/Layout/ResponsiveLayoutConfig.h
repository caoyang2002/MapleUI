

// ============================================================================
// 第二部分: Domain 层 - 响应式布局配置
// src/Domain/Services/Layout/ResponsiveLayoutConfig.h
// ============================================================================
#pragma once
#include "ILayoutEngine.h"
#include "../../Entities/WidgetId.h"
#include "../../Entities/Widget.h"
#include <memory>
#include <vector>
#include <functional>

namespace MapleUI::Domain::Services::Layout {

/**
 * 响应式布局配置
 */
struct ResponsiveLayoutConfig {
    // 布局引擎
    std::shared_ptr<ILayoutEngine> layoutEngine;

    // 需要布局的 widget IDs
    std::vector<Entities::WidgetId> widgetIds;

    // 容器区域计算函数
    std::function<ValueObjects::Rectangle(const ValueObjects::Size&)>
        containerCalculator;

    // 每个 widget 的首选尺寸计算函数
    std::vector<std::function<ValueObjects::Size()>> sizeCalculators;

    // 布局完成后的回调 (可选)
    std::function<void(const std::vector<LayoutResult>&)> onLayoutComplete;

    // std::shared_ptr<ILayoutEngine> layoutEngine;
    //     std::vector<Entities::WidgetId> widgetIds;
    //     std::function<ValueObjects::Rectangle(const ValueObjects::Size&)> containerCalculator;
    //     std::vector<std::function<ValueObjects::Size()>> sizeCalculators;
    //     std::function<void(const std::vector<LayoutResult>&)> onLayoutComplete;

        ResponsiveLayoutConfig(
            std::shared_ptr<ILayoutEngine> engine,
            std::function<ValueObjects::Rectangle(const ValueObjects::Size&)> containerCalc
        ) : layoutEngine(std::move(engine))
          , containerCalculator(std::move(containerCalc))
        {}
};

} // namespace MapleUI::Domain::Services::Layout
