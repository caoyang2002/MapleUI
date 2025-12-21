// ============================================================================
// src/Presentation/Declarative/LayoutHelper.h - 布局辅助工具
// ============================================================================
#pragma once

#include "../../Domain/Services/Layout/FlexLayout.h"
#include "../../Domain/Services/Layout/GridLayout.h"
#include "WidgetBuilder.h"
#include <vector>
#include <memory>

namespace MapleUI::Presentation::Declarative {

/**
 * 布局辅助类 - 简化布局引擎的使用
 */
class LayoutHelper {
public:
    /**
     * 使用 FlexLayout 自动计算并应用位置
     *
     * @param builders Widget builders 列表
     * @param container 容器矩形
     * @param direction 排列方向
     * @param mainAlign 主轴对齐
     * @param crossAlign 交叉轴对齐
     * @param spacing 间距
     */
    static void applyFlexLayout(
        std::vector<std::shared_ptr<WidgetBuilder>>& builders,
        const Domain::ValueObjects::Rectangle& container,
        Domain::Services::Layout::FlexDirection direction =
            Domain::Services::Layout::FlexDirection::Column,
        Domain::Services::Layout::FlexAlign mainAlign =
            Domain::Services::Layout::FlexAlign::Start,
        Domain::Services::Layout::FlexAlign crossAlign =
            Domain::Services::Layout::FlexAlign::Center,
        unsigned spacing = 20
    ) {
        using namespace Domain::Services::Layout;

        // 创建布局引擎
        auto layout = std::make_shared<FlexLayout>(
            direction, mainAlign, crossAlign, spacing
        );

        // 收集所有 widget 的首选尺寸
        std::vector<LayoutItem> items;
        for (auto& builder : builders) {
            // 从 builder 获取首选尺寸
            // 注意: 这需要 builder 暴露 getBounds() 方法
            // 这里使用默认尺寸,实际使用时需要调整
            items.emplace_back(nullptr, Domain::ValueObjects::Size(100, 40));
        }

        // 计算布局
        auto results = layout->layout(items, container);

        // 应用位置到 builders
        for (size_t i = 0; i < builders.size() && i < results.size(); ++i) {
            applyBounds(builders[i], results[i].bounds);
        }
    }

    /**
     * 使用 GridLayout 自动计算并应用位置
     */
    static void applyGridLayout(
        std::vector<std::shared_ptr<WidgetBuilder>>& builders,
        const Domain::ValueObjects::Rectangle& container,
        unsigned columns = 2,
        unsigned rows = 0,
        unsigned spacing = 10,
        unsigned padding = 10
    ) {
        using namespace Domain::Services::Layout;

        auto layout = std::make_shared<GridLayout>(
            columns, rows, spacing, padding
        );

        std::vector<LayoutItem> items;
        for (auto& builder : builders) {
            items.emplace_back(nullptr, Domain::ValueObjects::Size(100, 40));
        }

        auto results = layout->layout(items, container);

        for (size_t i = 0; i < builders.size() && i < results.size(); ++i) {
            applyBounds(builders[i], results[i].bounds);
        }
    }

    /**
     * 垂直居中布局快捷方法
     */
    static void verticalCentered(
        std::vector<std::shared_ptr<WidgetBuilder>>& builders,
        const Domain::ValueObjects::Rectangle& container,
        unsigned spacing = 20
    ) {
        applyFlexLayout(
            builders, container,
            Domain::Services::Layout::FlexDirection::Column,
            Domain::Services::Layout::FlexAlign::Start,
            Domain::Services::Layout::FlexAlign::Center,
            spacing
        );
    }

    /**
     * 水平居中布局快捷方法
     */
    static void horizontalCentered(
        std::vector<std::shared_ptr<WidgetBuilder>>& builders,
        const Domain::ValueObjects::Rectangle& container,
        unsigned spacing = 20
    ) {
        applyFlexLayout(
            builders, container,
            Domain::Services::Layout::FlexDirection::Row,
            Domain::Services::Layout::FlexAlign::Center,
            Domain::Services::Layout::FlexAlign::Center,
            spacing
        );
    }
    /**
     * 应用边界到 builder
     * 使用类型判断来调用正确的 position/size 方法
     */
    static void applyBounds(
        std::shared_ptr<WidgetBuilder>& builder,
        const Domain::ValueObjects::Rectangle& bounds
    ) {
        // ButtonBuilder
        if (auto btn = std::dynamic_pointer_cast<ButtonBuilder>(builder)) {
            btn->position(bounds.position.x, bounds.position.y);
            btn->size(bounds.size.width, bounds.size.height);
        }
        // LabelBuilder
        else if (auto lbl = std::dynamic_pointer_cast<LabelBuilder>(builder)) {
            lbl->position(bounds.position.x, bounds.position.y);
            lbl->size(bounds.size.width, bounds.size.height);
        }
        // TextInputBuilder
        else if (auto txt = std::dynamic_pointer_cast<TextInputBuilder>(builder)) {
            txt->position(bounds.position.x, bounds.position.y);
            txt->size(bounds.size.width, bounds.size.height);
        }
    }
// private:

};

/**
 * 布局容器 - 更高级的抽象
 * 支持链式调用
 */
class LayoutContainer {
private:
    std::vector<std::shared_ptr<WidgetBuilder>> children_;
    Domain::ValueObjects::Rectangle bounds_;
    std::shared_ptr<Domain::Services::Layout::ILayoutEngine> layout_;

public:
    LayoutContainer(Domain::ValueObjects::Rectangle bounds)
        : bounds_(bounds)
    {}

    // 设置布局引擎
    LayoutContainer& useFlexLayout(
        Domain::Services::Layout::FlexDirection dir,
        Domain::Services::Layout::FlexAlign mainAlign =
            Domain::Services::Layout::FlexAlign::Start,
        Domain::Services::Layout::FlexAlign crossAlign =
            Domain::Services::Layout::FlexAlign::Center,
        unsigned spacing = 20
    ) {
        layout_ = std::make_shared<Domain::Services::Layout::FlexLayout>(
            dir, mainAlign, crossAlign, spacing
        );
        return *this;
    }

    LayoutContainer& useGridLayout(
        unsigned cols, unsigned rows = 0,
        unsigned spacing = 10, unsigned padding = 10
    ) {
        layout_ = std::make_shared<Domain::Services::Layout::GridLayout>(
            cols, rows, spacing, padding
        );
        return *this;
    }

    // 添加子元素
    LayoutContainer& child(std::shared_ptr<WidgetBuilder> widget) {
        children_.push_back(widget);
        return *this;
    }

    LayoutContainer& children(
        std::vector<std::shared_ptr<WidgetBuilder>> widgets
    ) {
        children_.insert(children_.end(), widgets.begin(), widgets.end());
        return *this;
    }

    // 应用布局并返回子元素
    std::vector<std::shared_ptr<WidgetBuilder>> build() {
        if (!layout_) {
            // 默认使用垂直居中布局
            layout_ = std::make_shared<Domain::Services::Layout::FlexLayout>(
                Domain::Services::Layout::FlexDirection::Column,
                Domain::Services::Layout::FlexAlign::Start,
                Domain::Services::Layout::FlexAlign::Center,
                20
            );
        }

        // 准备布局项
        std::vector<Domain::Services::Layout::LayoutItem> items;
        for (auto& child : children_) {
            // 这里需要从 builder 获取首选尺寸
            // 简化版本使用默认值
            items.emplace_back(
                nullptr,
                Domain::ValueObjects::Size(200, 40)
            );
        }

        // 计算布局
        auto results = layout_->layout(items, bounds_);

        // 应用结果
        for (size_t i = 0; i < children_.size() && i < results.size(); ++i) {
            LayoutHelper::applyBounds(children_[i], results[i].bounds);
        }

        return children_;
    }
};

} // namespace MapleUI::Presentation::Declarative
