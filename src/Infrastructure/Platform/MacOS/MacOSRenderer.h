// ============================================================================
// src/Infrastructure/Platform/MacOS/MacOSRenderer.h
// ============================================================================
#pragma once

#include "../IPlatformRenderer.h"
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

    // 私有辅助方法
    NSWindow* findWindow(Domain::Entities::WindowId id);
    NSView* getParentView(void* parent);

    void* createButton(NSView* parent);
    void* createLabel(NSView* parent);

    void updateButton(void* handle, const std::unordered_map<std::string, std::any>& props);
    void updateLabel(void* handle, const std::unordered_map<std::string, std::any>& props);

    // 🔧 新增：坐标转换函数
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
};

} // namespace MapleUI::Infrastructure::Platform
