

// ============================================================================
// src/Domain/Services/Layout/GridLayout.h - 网格布局
// ============================================================================
#pragma once

#include "ILayoutEngine.h"

namespace MapleUI::Domain::Services::Layout {

class GridLayout : public ILayoutEngine {
private:
    unsigned columns_;
    unsigned rows_;
    unsigned spacing_;
    unsigned padding_;

public:
    GridLayout(
        unsigned cols = 2,
        unsigned rows = 0,  // 0 = 自动计算
        unsigned spacing = 10,
        unsigned padding = 10
    ) : columns_(cols)
      , rows_(rows)
      , spacing_(spacing)
      , padding_(padding)
    {}

    std::vector<LayoutResult> layout(
        const std::vector<LayoutItem>& items,
        const ValueObjects::Rectangle& container
    ) override {
        std::vector<LayoutResult> results;

        if (items.empty() || columns_ == 0) {
            return results;
        }

        // 计算实际行数
        unsigned actualRows = rows_;
        if (actualRows == 0) {
            actualRows = (items.size() + columns_ - 1) / columns_;
        }

        // 计算单元格大小
        unsigned availableWidth = container.size.width - 2 * padding_ -
                                 (columns_ - 1) * spacing_;
        unsigned availableHeight = container.size.height - 2 * padding_ -
                                  (actualRows - 1) * spacing_;

        unsigned cellWidth = availableWidth / columns_;
        unsigned cellHeight = actualRows > 0 ? availableHeight / actualRows : 0;

        // 布局每个项目
        for (size_t i = 0; i < items.size(); ++i) {
            unsigned row = i / columns_;
            unsigned col = i % columns_;

            LayoutResult result;
            result.widget = items[i].widget;

            int x = container.position.x + padding_ + col * (cellWidth + spacing_);
            int y = container.position.y + padding_ + row * (cellHeight + spacing_);

            // 使用首选大小，但不超过单元格大小
            unsigned width = std::min(items[i].preferredSize.width, cellWidth);
            unsigned height = std::min(items[i].preferredSize.height, cellHeight);

            // 在单元格内居中
            x += (cellWidth - width) / 2;
            y += (cellHeight - height) / 2;

            result.bounds = ValueObjects::Rectangle(x, y, width, height);
            results.push_back(result);
        }

        return results;
    }
};

} // namespace MapleUI::Domain::Services::Layout
