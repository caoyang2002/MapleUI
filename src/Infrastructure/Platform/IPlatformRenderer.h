

// ============================================================================
// src/Infrastructure/Platform/IPlatformRenderer.h
// ============================================================================
#pragma once
#include "../../Domain/Services/VirtualTree/VNode.h"
#include "../../Domain/Services/VirtualTree/DiffEngine.h"
#include "../../Domain/Entities/WindowId.h"
#include <functional>
#include <memory>

namespace MapleUI::Infrastructure::Platform {

class IPlatformRenderer {
public:
    virtual ~IPlatformRenderer() = default;

    virtual void* createWidget(
        Domain::Services::VirtualTree::VNodeType type,
        void* parent
    ) = 0;

    virtual void updateWidget(
        void* handle,
        const std::unordered_map<std::string, std::any>& props
    ) = 0;

    virtual void deleteWidget(void* handle) = 0;

    virtual void createPlatformWindow(
        Domain::Entities::WindowId id,
        std::shared_ptr<Domain::Services::VirtualTree::VNode> vTree
    ) = 0;

    virtual void applyDiffs(
        Domain::Entities::WindowId id,
        const std::vector<Domain::Services::VirtualTree::Diff>& diffs
    ) = 0;

    virtual void runEventLoop(std::function<void()> onFrame) = 0;
    virtual void stopEventLoop() = 0;
    virtual void runOnMainThread(std::function<void()> task) = 0;
};

} // namespace MapleUI::Infrastructure::Platform
