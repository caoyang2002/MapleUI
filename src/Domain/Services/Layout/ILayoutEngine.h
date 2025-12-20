// ============================================================================
// src/Domain/Services/Layout/ILayoutEngine.h - 布局引擎接口
// ============================================================================
#pragma once

#include "../../ValueObjects/Rectangle.h"
#include "../../ValueObjects/Position.h"
#include "../../ValueObjects/Size.h"
#include <vector>
#include <memory>

namespace MapleUI::Domain::Services::Layout {

// 布局项
struct LayoutItem {
    void* widget;  // Widget 指针
    ValueObjects::Size preferredSize;
    ValueObjects::Size minSize;
    ValueObjects::Size maxSize;
    float flexGrow = 0.0f;
    float flexShrink = 1.0f;

    LayoutItem(void* w, ValueObjects::Size pref)
        : widget(w)
        , preferredSize(pref)
        , minSize(0, 0)
        , maxSize(10000, 10000)
    {}
};

// 布局结果
struct LayoutResult {
    void* widget;
    ValueObjects::Rectangle bounds;
};

// 布局引擎接口
class ILayoutEngine {
public:
    virtual ~ILayoutEngine() = default;

    // 计算布局
    virtual std::vector<LayoutResult> layout(
        const std::vector<LayoutItem>& items,
        const ValueObjects::Rectangle& container
    ) = 0;
};

} // namespace MapleUI::Domain::Services::Layout
