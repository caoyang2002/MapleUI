

// ============================================================================
// src/Domain/Services/Layout/FlexLayout.h - Flex 布局（垂直/水平）
// ============================================================================
#pragma once

#include "ILayoutEngine.h"

namespace MapleUI::Domain::Services::Layout {

enum class FlexDirection {
    Column,  // 垂直排列
    Row      // 水平排列
};

enum class FlexAlign {
    Start,   // 起始对齐
    Center,  // 居中对齐
    End,     // 结束对齐
    Stretch  // 拉伸
};

class FlexLayout : public ILayoutEngine {
private:
    FlexDirection direction_;
    FlexAlign mainAlign_;   // 主轴对齐
    FlexAlign crossAlign_;  // 交叉轴对齐
    unsigned spacing_;       // 间距

public:
    FlexLayout(
        FlexDirection dir = FlexDirection::Column,
        FlexAlign mainAlign = FlexAlign::Start,
        FlexAlign crossAlign = FlexAlign::Start,
        unsigned spacing = 10
    ) : direction_(dir)
      , mainAlign_(mainAlign)
      , crossAlign_(crossAlign)
      , spacing_(spacing)
    {}

    std::vector<LayoutResult> layout(
        const std::vector<LayoutItem>& items,
        const ValueObjects::Rectangle& container
    ) override {
        std::vector<LayoutResult> results;

        if (items.empty()) {
            return results;
        }

        if (direction_ == FlexDirection::Column) {
            return layoutColumn(items, container);
        } else {
            return layoutRow(items, container);
        }
    }

private:
    std::vector<LayoutResult> layoutColumn(
        const std::vector<LayoutItem>& items,
        const ValueObjects::Rectangle& container
    ) {
        std::vector<LayoutResult> results;

        // 计算总高度和间距
        unsigned totalSpacing = spacing_ * (items.size() - 1);
        unsigned availableHeight = container.size.height > totalSpacing
            ? container.size.height - totalSpacing
            : 0;

        // 计算每个项目的高度
        unsigned currentY = container.position.y + spacing_;

        for (const auto& item : items) {
            LayoutResult result;
            result.widget = item.widget;

            // 使用首选高度，但不超过可用空间
            unsigned itemHeight = item.preferredSize.height;
            unsigned itemWidth = item.preferredSize.width;

            // 根据交叉轴对齐计算 X 位置
            int itemX = container.position.x;
            switch (crossAlign_) {
                case FlexAlign::Start:
                    itemX = container.position.x + spacing_;
                    break;
                case FlexAlign::Center:
                    itemX = container.position.x +
                            (container.size.width - itemWidth) / 2;
                    break;
                case FlexAlign::End:
                    itemX = container.position.x +
                            container.size.width - itemWidth - spacing_;
                    break;
                case FlexAlign::Stretch:
                    itemX = container.position.x + spacing_;
                    itemWidth = container.size.width - 2 * spacing_;
                    break;
            }

            result.bounds = ValueObjects::Rectangle(
                itemX, currentY, itemWidth, itemHeight
            );

            results.push_back(result);
            currentY += itemHeight + spacing_;
        }

        return results;
    }

    std::vector<LayoutResult> layoutRow(
        const std::vector<LayoutItem>& items,
        const ValueObjects::Rectangle& container
    ) {
        std::vector<LayoutResult> results;

        unsigned totalSpacing = spacing_ * (items.size() - 1);
        unsigned availableWidth = container.size.width > totalSpacing
            ? container.size.width - totalSpacing
            : 0;

        unsigned currentX = container.position.x + spacing_;

        for (const auto& item : items) {
            LayoutResult result;
            result.widget = item.widget;

            unsigned itemWidth = item.preferredSize.width;
            unsigned itemHeight = item.preferredSize.height;

            // 根据交叉轴对齐计算 Y 位置
            int itemY = container.position.y;
            switch (crossAlign_) {
                case FlexAlign::Start:
                    itemY = container.position.y + spacing_;
                    break;
                case FlexAlign::Center:
                    itemY = container.position.y +
                            (container.size.height - itemHeight) / 2;
                    break;
                case FlexAlign::End:
                    itemY = container.position.y +
                            container.size.height - itemHeight - spacing_;
                    break;
                case FlexAlign::Stretch:
                    itemY = container.position.y + spacing_;
                    itemHeight = container.size.height - 2 * spacing_;
                    break;
            }

            result.bounds = ValueObjects::Rectangle(
                currentX, itemY, itemWidth, itemHeight
            );

            results.push_back(result);
            currentX += itemWidth + spacing_;
        }

        return results;
    }
};

} // namespace MapleUI::Domain::Services::Layout
