// ============================================================================
// src/Application/Services/ReactiveUIService.h
// ============================================================================
#pragma once
#include "../../Domain/Services/EventBus.h"
#include "../../Domain/Services/Reactive/Signal.h"
#include "../../Domain/Entities/Widget.h"
#include "../../Domain/Entities/WindowId.h"
#include "../../Domain/Events/WidgetEvents.h"
#include "UIApplicationService.h"
#include <memory>
#include <iostream>

namespace MapleUI::Application::Services {

class ReactiveUIService {
private:
    std::shared_ptr<UIApplicationService> uiService_;
    std::shared_ptr<Domain::Services::EventBus> eventBus_;

public:
    ReactiveUIService(
        std::shared_ptr<UIApplicationService> uiService,
        std::shared_ptr<Domain::Services::EventBus> eventBus
    ) : uiService_(uiService)
      , eventBus_(eventBus)
    {}

    // 🔧 修复：绑定 Signal<std::string> 到 Label
    void bindSignalToLabel(
        Domain::Entities::WindowId windowId,
        Domain::Entities::WidgetId widgetId,
        std::shared_ptr<Domain::Services::Reactive::Signal<std::string>> signal
    ) {
        auto aggregate = uiService_->getWindowAggregate(windowId);
        if (!aggregate) return;

        // 查找 Widget
        const auto& widgets = aggregate->getWidgets();
        for (const auto& widget : widgets) {
            if (widget->getId() == widgetId) {
                auto label = std::dynamic_pointer_cast<Domain::Entities::Label>(widget);
                if (label) {
                    // 使用 Label 的 bindToSignal 方法
                    label->bindToSignal(signal);

                    // 🔧 关键修复：监听 Signal 变化，标记 Aggregate 为脏并触发渲染
                    signal->watch([this, windowId, widgetId](const std::string& newText) {
                        std::cout << "🔄 Signal changed: " << newText << std::endl;

                        // 获取最新的 Aggregate
                        auto agg = uiService_->getWindowAggregate(windowId);
                        if (!agg) {
                            std::cout << "❌ Failed to get aggregate for window " << windowId.value() << std::endl;
                            return;
                        }

                        std::cout << "  📦 Got aggregate, saving..." << std::endl;

                        // 🔧 关键：保存 Aggregate 以标记为脏
                        uiService_->saveWindowAggregate(agg);

                        std::cout << "  💾 Aggregate saved, publishing render event..." << std::endl;

                        // 触发重新渲染
                        eventBus_->publish(
                            Domain::Events::WindowNeedsRender(windowId)
                        );

                        std::cout << "  📢 WindowNeedsRender event published" << std::endl;
                    });

                    std::cout << "✅ Bound Signal to Label widget: "
                              << widgetId.value() << std::endl;
                }
                break;
            }
        }

        // 保存 Aggregate
        uiService_->saveWindowAggregate(aggregate);
    }

    // 🔧 修复：绑定 Computed<std::string> 到 Label
    void bindComputedToLabel(
        Domain::Entities::WindowId windowId,
        Domain::Entities::WidgetId widgetId,
        std::shared_ptr<Domain::Services::Reactive::Computed<std::string>> computed
    ) {
        std::cout << "🔗 Setting up Computed binding for widget " << widgetId.value() << std::endl;

        auto aggregate = uiService_->getWindowAggregate(windowId);
        if (!aggregate) {
            std::cout << "❌ No aggregate found" << std::endl;
            return;
        }

        // 查找 Widget
        const auto& widgets = aggregate->getWidgets();
        for (const auto& widget : widgets) {
            if (widget->getId() == widgetId) {
                auto label = std::dynamic_pointer_cast<Domain::Entities::Label>(widget);
                if (label) {
                    // 初始设置文本
                    label->setText(computed->get());
                    std::cout << "  ✅ Initial text set to: " << computed->get() << std::endl;

                    // 🔧 关键修复：监听 Computed 变化，更新文本并标记 Aggregate 为脏
                    computed->watch([this, windowId, widgetId](const std::string& newText) {
                        std::cout << "🔄 Computed changed: " << newText << std::endl;
                        std::cout << "  🔍 Starting update process..." << std::endl;

                        // 获取最新的 Aggregate
                        auto agg = uiService_->getWindowAggregate(windowId);
                        if (!agg) {
                            std::cout << "❌ Failed to get aggregate for window " << windowId.value() << std::endl;
                            return;
                        }

                        std::cout << "  📦 Got aggregate, updating label..." << std::endl;

                        // 更新 Label 文本
                        const auto& ws = agg->getWidgets();
                        bool found = false;
                        for (const auto& w : ws) {
                            if (w->getId() == widgetId) {
                                auto lbl = std::dynamic_pointer_cast<Domain::Entities::Label>(w);
                                if (lbl) {
                                    lbl->setText(newText);
                                    std::cout << "  ✅ Label text updated to: " << newText << std::endl;
                                    found = true;
                                }
                                break;
                            }
                        }

                        if (!found) {
                            std::cout << "  ❌ Widget not found!" << std::endl;
                        }

                        std::cout << "  💾 Saving aggregate..." << std::endl;

                        // 🔧 关键：保存 Aggregate 以标记为脏
                        uiService_->saveWindowAggregate(agg);

                        std::cout << "  📢 Publishing render event..." << std::endl;

                        // 触发重新渲染
                        eventBus_->publish(
                            Domain::Events::WindowNeedsRender(windowId)
                        );

                        std::cout << "  ✅ WindowNeedsRender event published" << std::endl;
                    });

                    std::cout << "✅ Bound Computed to Label widget: "
                              << widgetId.value() << std::endl;
                }
                break;
            }
        }

        // 保存 Aggregate
        uiService_->saveWindowAggregate(aggregate);
    }

    std::shared_ptr<Domain::Services::EventBus> getEventBus() const {
        return eventBus_;
    }
};

} // namespace MapleUI::Application::Services
