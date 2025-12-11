

// ============================================================================
// src/Infrastructure/Repositories/IWindowRepository.h
// ============================================================================
#pragma once
#include "../../Domain/Entities/Window.h"
#include "../../Domain/Entities/WindowId.h"
#include "../Platform/IWindowPlatform.h"
#include <memory>
#include <optional>
#include <vector>
#include <unordered_map>

namespace UILib::Infrastructure {

struct WindowRecord {
    std::shared_ptr<Domain::Window> window;
    std::unique_ptr<PlatformWindowHandle> platform_handle;
};

class IWindowRepository {
public:
    virtual ~IWindowRepository() = default;

    virtual void add(std::shared_ptr<Domain::Window> window,
                    std::unique_ptr<PlatformWindowHandle> handle) = 0;

    virtual std::optional<WindowRecord*> find_by_id(const Domain::WindowId& id) = 0;

    virtual void remove(const Domain::WindowId& id) = 0;

    virtual std::vector<std::shared_ptr<Domain::Window>> all() = 0;
};

class WindowRepository : public IWindowRepository {
private:
    std::unordered_map<uint64_t, WindowRecord> windows_;

public:
    void add(std::shared_ptr<Domain::Window> window,
            std::unique_ptr<PlatformWindowHandle> handle) override {
        windows_.emplace(window->id().value(),
            WindowRecord{std::move(window), std::move(handle)});
    }

    std::optional<WindowRecord*> find_by_id(const Domain::WindowId& id) override {
        auto it = windows_.find(id.value());
        if (it != windows_.end()) {
            return &it->second;
        }
        return std::nullopt;
    }

    void remove(const Domain::WindowId& id) override {
        windows_.erase(id.value());
    }

    std::vector<std::shared_ptr<Domain::Window>> all() override {
        std::vector<std::shared_ptr<Domain::Window>> result;
        result.reserve(windows_.size());
        for (auto& [_, record] : windows_) {
            result.push_back(record.window);
        }
        return result;
    }
};

} // namespace UILib::Infrastructure
