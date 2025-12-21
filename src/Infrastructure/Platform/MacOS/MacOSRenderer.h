// ============================================================================
// src/Infrastructure/Platform/MacOS/MacOSRenderer.h
// ============================================================================
#pragma once
#include "../IPlatformRenderer.h"
#include "../../../Domain/Services/EventBus.h"  // 🔧 新增
#include "../../../Domain/ValueObjects/Size.h"  // 🔧 新增
#include <unordered_map>
#include <functional>

#ifdef __OBJC__
    @class NSWindow;
    @class NSView;
    struct CGRect;
    typedef CGRect NSRect;
#else
    typedef struct objc_object NSWindow;
    typedef struct objc_object NSView;
    typedef struct CGRect NSRect;
#endif

namespace MapleUI::Infrastructure::Platform {

struct WidgetInfo {
    void* nativeHandle = nullptr;
    Domain::Services::VirtualTree::VNodeType type;
    NSView* parentView = nullptr;
};

class MacOSRenderer : public IPlatformRenderer {
private:
    std::unordered_map<Domain::Entities::WindowId, NSWindow*> windows_;
    std::unordered_map<void*, WidgetInfo> widgets_;
    std::function<void()> frameCallback_;
    std::unordered_map<void*, std::function<void()>> buttonCallbacks_;
    bool running_ = false;
    std::shared_ptr<Domain::Services::EventBus> eventBus_;  // 🔧 新增

    // 私有辅助方法
    NSWindow* findWindow(Domain::Entities::WindowId id);
    NSView* getParentView(void* parent);
    void* createButton(NSView* parent);
    void* createLabel(NSView* parent);
    void updateButton(void* handle, const std::unordered_map<std::string, std::any>& props);
    void updateLabel(void* handle, const std::unordered_map<std::string, std::any>& props);

    NSRect convertToMacOSCoordinates(
        int x, int y,
        unsigned width, unsigned height,
        NSView* parentView
    );

public:
    MacOSRenderer();
    ~MacOSRenderer() override;

    // IPlatformRenderer 接口实现
    void* createWidget(
        Domain::Services::VirtualTree::VNodeType type,
        void* parent
    ) override;

    void updateWidget(
        void* handle,
        const std::unordered_map<std::string, std::any>& props
    ) override;

    void deleteWidget(void* handle) override;

    void createPlatformWindow(
        Domain::Entities::WindowId id,
        std::shared_ptr<Domain::Services::VirtualTree::VNode> vTree
    ) override;

    void applyDiffs(
        Domain::Entities::WindowId id,
        const std::vector<Domain::Services::VirtualTree::Diff>& diffs
    ) override;

    void runEventLoop(std::function<void()> onFrame) override;
    void stopEventLoop() override;
    void runOnMainThread(std::function<void()> task) override;

    // 🔧 新增: 窗口大小变化回调
    void onWindowResize(
        Domain::Entities::WindowId windowId,
        Domain::ValueObjects::Size oldSize,
        Domain::ValueObjects::Size newSize
    );

    // 🔧 新增: 设置 EventBus
    void setEventBus(std::shared_ptr<Domain::Services::EventBus> eventBus);
};

} // namespace MapleUI::Infrastructure::Platform
