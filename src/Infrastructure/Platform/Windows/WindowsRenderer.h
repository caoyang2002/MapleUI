

// ============================================================================
// src/Infrastructure/Platform/Windows/WindowsRenderer.h
// ============================================================================
#pragma once
#include "../IPlatformRenderer.h"
#include <unordered_map>

#ifdef _WIN32
#include <windows.h>

namespace MapleUI::Infrastructure::Platform {

class WindowsRenderer : public IPlatformRenderer {
private:
    struct WidgetInfo {
        HWND handle;
        Domain::Services::VirtualTree::VNodeType type;
    };

    std::unordered_map<Domain::Entities::WindowId, HWND> windows_;
    std::unordered_map<void*, WidgetInfo> widgets_;
    bool running_ = false;

public:
    WindowsRenderer();
    ~WindowsRenderer() override;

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

private:
    HWND findWindow(Domain::Entities::WindowId id);
    HWND getParentWindow(void* parent);
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};

} // namespace MapleUI::Infrastructure::Platform
#endif
