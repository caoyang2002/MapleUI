// ============================================================================
// src/Presentation/UIFacade.cpp - 传递 EventBus 到渲染器
// ============================================================================
#include "UIFacade.h"
#include "Declarative/WidgetBuilder.h"
#include "../Application/DTOs/WindowDTO.h"
#include "../Domain/Events/WindowResizeEvent.h"
#include "../Infrastructure/Platform/MacOS/MacOSRenderer.h"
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
    std::cout << "📡 Setting up EventBus subscription..." << std::endl;

    // 订阅窗口重新渲染事件
    eventBus_->subscribe<Domain::Events::WindowNeedsRender>(
        [this](const Domain::Events::WindowNeedsRender& event) {
            auto windowId = event.getWindowId();
            platformRenderer_->runOnMainThread([this, windowId]() {
                renderWindow(windowId);
            });
        }
    );

    // 初始化响应式布局服务
    responsiveLayoutService_ = std::make_shared<
        Application::Services::ResponsiveLayoutService>(appService_);

    // 订阅窗口大小变化事件
    eventBus_->subscribe<Domain::Events::WindowResizeEvent>(
        [this](const Domain::Events::WindowResizeEvent& event) {
            std::cout << "📐 " << event.toString() << std::endl;

            // 重新计算布局
            responsiveLayoutService_->onWindowResize(
                event.getWindowId(),
                event.getNewSize()
            );

            // 异步渲染
            auto windowId = event.getWindowId();
            platformRenderer_->runOnMainThread([this, windowId]() {
                renderWindow(windowId);
            });
        }
    );

    // 🔧 新增: 传递 EventBus 到平台渲染器
    // 使用 dynamic_cast 检查是否是 MacOSRenderer
    if (auto macosRenderer = dynamic_cast<Infrastructure::Platform::MacOSRenderer*>(
            platformRenderer_.get())) {
        macosRenderer->setEventBus(eventBus_);
        std::cout << "✅ EventBus passed to MacOSRenderer" << std::endl;
    }

    std::cout << "✅ EventBus and ResponsiveLayoutService configured" << std::endl;
}

// 实现响应式布局注册
void UIFacade::registerResponsiveLayout(
    Domain::Entities::WindowId windowId,
    std::shared_ptr<Domain::Services::Layout::ILayoutEngine> layoutEngine,
    std::vector<uint64_t> builderIndices,
    std::function<Domain::ValueObjects::Rectangle(
        const Domain::ValueObjects::Size&)> containerCalc,
    std::vector<std::function<Domain::ValueObjects::Size()>> sizeCalcs
) {
    Domain::Services::Layout::ResponsiveLayoutConfig config(
        layoutEngine,
        containerCalc
    );

    // 转换 builder indices 到 widget IDs
    auto it = widgetIdMappings_.find(windowId);
    if (it != widgetIdMappings_.end()) {
        for (auto idx : builderIndices) {
            auto widgetIt = it->second.find(idx);
            if (widgetIt != it->second.end()) {
                config.widgetIds.push_back(widgetIt->second);
            }
        }
    }

    config.sizeCalculators = std::move(sizeCalcs);
    responsiveLayoutService_->registerLayout(windowId, std::move(config));
}

// 手动触发重新布局
void UIFacade::relayout(Domain::Entities::WindowId windowId) {
    responsiveLayoutService_->relayout(windowId);

    // 重新渲染
    platformRenderer_->runOnMainThread([this, windowId]() {
        renderWindow(windowId);
    });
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

void UIFacade::renderWindow(Domain::Entities::WindowId windowId) {
    auto aggregate = appService_->getWindowAggregate(windowId);
    if (!aggregate) {
        std::cout << "❌ No aggregate found for window " << windowId.value() << std::endl;
        return;
    }

    std::cout << "🔄 Rendering window " << windowId.value() << std::endl;

    auto vTree = aggregate->getVirtualTree();
    const auto& widgets = aggregate->getWidgets();

    std::cout << "  📦 Found " << widgets.size() << " widgets" << std::endl;
    std::cout << "  📦 VTree has " << vTree->children.size() << " children" << std::endl;

    for (size_t i = 0; i < widgets.size() && i < vTree->children.size(); i++) {
        auto& widget = widgets[i];
        auto& vNode = vTree->children[i];

        if (!vNode->nativeHandle) {
            std::cout << "  ⚠️  Widget " << i << " has no nativeHandle (skipping)" << std::endl;
            continue;
        }

        std::cout << "  🔄 Updating widget " << i << "..." << std::endl;
        widget->populateVNode(vNode);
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
