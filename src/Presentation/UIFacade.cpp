// ============================================================================
// src/Presentation/UIFacade.cpp - renderWindow 修复版本
// ============================================================================
#include "UIFacade.h"
#include "Declarative/WidgetBuilder.h"
#include "../Application/DTOs/WindowDTO.h"
#include <iostream>

namespace MapleUI::Presentation {

UIFacade::UIFacade(
    std::shared_ptr<Application::Services::UIApplicationService> appService,
    std::shared_ptr<Infrastructure::Platform::IPlatformRenderer> platformRenderer
) : appService_(appService)
  , platformRenderer_(platformRenderer)
  , eventBus_(std::make_shared<Domain::Services::EventBus>())
  , reactiveService_(std::make_shared<Application::Services::ReactiveUIService>(
        appService, eventBus_
    ))
  , widgetIdCounter_(1)
{
    // 🔧 关键修复：订阅窗口重新渲染事件，使用异步渲染避免死锁
    std::cout << "📡 Setting up EventBus subscription..." << std::endl;

    eventBus_->subscribe<Domain::Events::WindowNeedsRender>(
        [this](const Domain::Events::WindowNeedsRender& event) {
            std::cout << "📥 Received WindowNeedsRender event for window "
                      << event.getWindowId().value() << std::endl;

            // 🔧 异步执行渲染，避免在事件处理中同步调用 AppKit
            auto windowId = event.getWindowId();
            platformRenderer_->runOnMainThread([this, windowId]() {
                std::cout << "🎨 Executing render on main thread..." << std::endl;
                renderWindow(windowId);
            });
        }
    );

    std::cout << "✅ EventBus subscription configured" << std::endl;

    // 🧪 测试 EventBus 是否工作
    std::cout << "🧪 Testing EventBus..." << std::endl;
    eventBus_->publish(Domain::Events::WindowNeedsRender(Domain::Entities::WindowId(999)));
    std::cout << "🧪 Test event published" << std::endl;
}

Domain::Entities::WindowId UIFacade::createWindow(
    std::string title,
    int x, int y,
    unsigned width, unsigned height
) {
    Application::DTOs::CreateWindowRequest request;
    request.title = std::move(title);
    request.x = x;
    request.y = y;
    request.width = width;
    request.height = height;

    auto dto = appService_->createWindow(request);
    auto aggregate = appService_->getWindowAggregate(dto.id);
    if (aggregate) {
        platformRenderer_->createPlatformWindow(dto.id, aggregate->getVirtualTree());
    }

    return dto.id;
}

void UIFacade::showWindow(Domain::Entities::WindowId windowId) {
    appService_->showWindow(windowId);
}

void UIFacade::closeWindow(Domain::Entities::WindowId windowId) {
    appService_->closeWindow(windowId);
}

Domain::Entities::WindowId UIFacade::build(
    std::function<Declarative::WindowBuilder()> builder
) {
    auto windowBuilder = builder();
    auto request = windowBuilder.build();
    auto dto = appService_->createWindow(request);
    auto aggregate = appService_->getWindowAggregate(dto.id);

    if (aggregate) {
        uint64_t currentId = widgetIdCounter_;
        uint64_t builderIndex = 0;

        for (const auto& widgetBuilder : windowBuilder.getChildren()) {
            auto [widget, newId] = widgetBuilder->build(currentId);
            currentId = newId;

            // 记录映射关系
            widgetIdMappings_[dto.id][builderIndex] = widget->getId();
            builderIndex++;

            aggregate->addWidget(widget);
        }

        widgetIdCounter_ = currentId;
        appService_->saveWindowAggregate(aggregate);
        platformRenderer_->createPlatformWindow(dto.id, aggregate->getVirtualTree());
    }

    return dto.id;
}

// 🔧 关键修复：保留 nativeHandle 并强制更新
void UIFacade::renderWindow(Domain::Entities::WindowId windowId) {
    auto aggregate = appService_->getWindowAggregate(windowId);
    if (!aggregate) {
        std::cout << "❌ No aggregate found for window " << windowId.value() << std::endl;
        return;
    }

    std::cout << "🔄 Rendering window " << windowId.value() << std::endl;

    // 🔧 获取当前的 VTree（可能已重建，但 nativeHandle 会丢失）
    auto vTree = aggregate->getVirtualTree();

    // 🔧 关键：需要保留 nativeHandle，所以我们直接更新现有的 widgets
    const auto& widgets = aggregate->getWidgets();

    std::cout << "  📦 Found " << widgets.size() << " widgets" << std::endl;
    std::cout << "  📦 VTree has " << vTree->children.size() << " children" << std::endl;

    // 遍历所有 widget 和对应的 VNode
    for (size_t i = 0; i < widgets.size() && i < vTree->children.size(); i++) {
        auto& widget = widgets[i];
        auto& vNode = vTree->children[i];

        if (!vNode->nativeHandle) {
            std::cout << "  ⚠️  Widget " << i << " has no nativeHandle (skipping)" << std::endl;
            continue;
        }

        std::cout << "  🔄 Updating widget " << i << "..." << std::endl;

        // 🔧 强制 widget 重新填充 VNode 的 props（更新最新状态）
        widget->populateVNode(vNode);

        // 🔧 使用更新后的 props 更新原生控件
        platformRenderer_->updateWidget(vNode->nativeHandle, vNode->props);

        std::cout << "  ✅ Widget " << i << " updated" << std::endl;
    }

    std::cout << "✅ Window rendered successfully" << std::endl;
}

void UIFacade::requestRender(Domain::Entities::WindowId windowId) {
    renderWindow(windowId);
}

void UIFacade::requestFullRender() {
    appService_->requestFullRender();
}

void UIFacade::run() {
    platformRenderer_->runEventLoop([]() {
        // Frame callback
    });
}

void UIFacade::stop() {
    platformRenderer_->stopEventLoop();
}

void UIFacade::runOnMainThread(std::function<void()> task) {
    platformRenderer_->runOnMainThread(std::move(task));
}

} // namespace MapleUI::Presentation
