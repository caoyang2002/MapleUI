// ============================================================================
// src/Presentation/UIFacade.h - 完整修复版本
// ============================================================================
#pragma once
#include "../Application/Services/UIApplicationService.h"
#include "../Application/Services/ReactiveUIService.h"
#include "../Domain/Services/Reactive/Signal.h"
#include "../Domain/Services/EventBus.h"
#include "../Domain/Events/WidgetEvents.h"
#include "../Infrastructure/Platform/IPlatformRenderer.h"
#include "Declarative/WindowBuilder.h"
#include <memory>
#include <functional>
#include <unordered_map>
#include "../Application/Services/ResponsiveLayoutService.h"
#include "../Domain/Events/WindowResizeEvent.h"  // 🔧 新增
#include "../Domain/Services/Layout/ILayoutEngine.h"  // 🔧 新增


namespace MapleUI::Presentation {

class UIFacade {
private:
    std::shared_ptr<Application::Services::UIApplicationService> appService_;
    std::shared_ptr<Infrastructure::Platform::IPlatformRenderer> platformRenderer_;
    std::shared_ptr<Domain::Services::EventBus> eventBus_;
    std::shared_ptr<Application::Services::ReactiveUIService> reactiveService_;
    uint64_t widgetIdCounter_;

    // 存储 Widget ID 映射
    std::unordered_map<
        Domain::Entities::WindowId,
        std::unordered_map<uint64_t, Domain::Entities::WidgetId>
    > widgetIdMappings_;
    std::shared_ptr<Application::Services::ResponsiveLayoutService>   responsiveLayoutService_;

public:
    UIFacade(
        std::shared_ptr<Application::Services::UIApplicationService> appService,
        std::shared_ptr<Infrastructure::Platform::IPlatformRenderer> platformRenderer
    );

    // 🔧 新增: 响应式布局 API
        void registerResponsiveLayout(
            Domain::Entities::WindowId windowId,
            std::shared_ptr<Domain::Services::Layout::ILayoutEngine> layoutEngine,
            std::vector<uint64_t> builderIndices,
            std::function<Domain::ValueObjects::Rectangle(
                const Domain::ValueObjects::Size&)> containerCalc,
            std::vector<std::function<Domain::ValueObjects::Size()>> sizeCalcs = {}
        );

        void relayout(Domain::Entities::WindowId windowId);
    // Simplified window API
    Domain::Entities::WindowId createWindow(
        std::string title,
        int x, int y,
        unsigned width, unsigned height
    );

    void showWindow(Domain::Entities::WindowId windowId);
    void closeWindow(Domain::Entities::WindowId windowId);

    // Declarative API
    Domain::Entities::WindowId build(
        std::function<Declarative::WindowBuilder()> builder
    );

    // Reactive API
    template<typename T>
    auto signal(T initial) {
        return Domain::Services::Reactive::signal<T>(std::move(initial));
    }

    template<typename T, typename F>
    auto computed(F&& fn) {
        return Domain::Services::Reactive::computed<T>(std::forward<F>(fn));
    }

    // 🔧 修复 1：绑定 Signal<T> 到 Widget（重载）
    template<typename T>
    void bindSignal(
        Domain::Entities::WindowId windowId,
        uint64_t builderIndex,
        std::shared_ptr<Domain::Services::Reactive::Signal<T>> signal
    ) {
        auto it = widgetIdMappings_.find(windowId);
        if (it == widgetIdMappings_.end()) return;

        auto widgetIt = it->second.find(builderIndex);
        if (widgetIt == it->second.end()) return;

        Domain::Entities::WidgetId widgetId = widgetIt->second;

        if constexpr (std::is_same_v<T, std::string>) {
            reactiveService_->bindSignalToLabel(windowId, widgetId, signal);
        }
    }

    // 🔧 修复 2：绑定 Computed<T> 到 Widget（新增重载）
    template<typename T>
    void bindSignal(
        Domain::Entities::WindowId windowId,
        uint64_t builderIndex,
        std::shared_ptr<Domain::Services::Reactive::Computed<T>> computed
    ) {
        auto it = widgetIdMappings_.find(windowId);
        if (it == widgetIdMappings_.end()) return;

        auto widgetIt = it->second.find(builderIndex);
        if (widgetIt == it->second.end()) return;

        Domain::Entities::WidgetId widgetId = widgetIt->second;

        if constexpr (std::is_same_v<T, std::string>) {
            reactiveService_->bindComputedToLabel(windowId, widgetId, computed);
        }
    }

    // 渲染单个窗口
    void renderWindow(Domain::Entities::WindowId windowId);

    // Render request
    void requestRender(Domain::Entities::WindowId windowId);
    void requestFullRender();

    // Event loop
    void run();
    void stop();
    void runOnMainThread(std::function<void()> task);
};

} // namespace MapleUI::Presentation
