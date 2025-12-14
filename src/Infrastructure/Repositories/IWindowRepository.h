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
#include <iostream>

namespace UILib::Infrastructure {

struct WindowRecord {
    std::shared_ptr<Domain::Window> window;
    std::unique_ptr<PlatformWindowHandle> platform_handle;

    // 显式定义移动构造函数
    WindowRecord(WindowRecord&& other) noexcept
        : window(std::move(other.window))
        , platform_handle(std::move(other.platform_handle))
    {
        std::cout << "[WindowRecord] Move constructor called" << std::endl;
    }

    // 显式定义移动赋值运算符
    WindowRecord& operator=(WindowRecord&& other) noexcept {
        std::cout << "[WindowRecord] Move assignment called" << std::endl;
        if (this != &other) {
            window = std::move(other.window);
            platform_handle = std::move(other.platform_handle);
        }
        return *this;
    }

    // 删除拷贝构造和拷贝赋值
    WindowRecord(const WindowRecord&) = delete;
    WindowRecord& operator=(const WindowRecord&) = delete;

    // 默认构造函数
    WindowRecord() = default;
};

class IWindowRepository {
public:
    virtual ~IWindowRepository() = default;

    virtual void add(std::shared_ptr<Domain::Window> window,
                    std::unique_ptr<PlatformWindowHandle> handle) = 0;

    virtual std::optional<WindowRecord*> find_by_id(const Domain::Entities::WindowId& id) = 0;

    virtual void remove(const Domain::Entities::WindowId& id) = 0;

    virtual std::vector<std::shared_ptr<Domain::Window>> all() = 0;
};

class WindowRepository : public IWindowRepository {
private:
    std::unordered_map<uint64_t, WindowRecord> windows_;

public:
    void add(std::shared_ptr<Domain::Window> window,
            std::unique_ptr<PlatformWindowHandle> handle) override {
        std::cout << "[WindowRepository] add() called for window ID: "
                  << window->id().value() << std::endl;

        uint64_t id = window->id().value();

        // 方法1: 使用 try_emplace（推荐）
        std::cout << "[WindowRepository] Creating WindowRecord..." << std::endl;
        WindowRecord record;
        record.window = std::move(window);
        record.platform_handle = std::move(handle);

        std::cout << "[WindowRepository] Inserting into map..." << std::endl;
        windows_[id] = std::move(record);

        std::cout << "[WindowRepository] Window added successfully. Map size: "
                  << windows_.size() << std::endl;
    }

    std::optional<WindowRecord*> find_by_id(const Domain::Entities::WindowId& id) override {
        std::cout << "[WindowRepository] find_by_id() called for ID: "
                  << id.value() << std::endl;

        auto it = windows_.find(id.value());
        if (it != windows_.end()) {
            std::cout << "[WindowRepository] Window found" << std::endl;
            return &it->second;
        }

        std::cout << "[WindowRepository] Window NOT found" << std::endl;
        return std::nullopt;
    }

    void remove(const Domain::Entities::WindowId& id) override {
        std::cout << "[WindowRepository] remove() called for ID: "
                  << id.value() << std::endl;
        windows_.erase(id.value());
    }

    std::vector<std::shared_ptr<Domain::Window>> all() override {
        std::cout << "[WindowRepository] all() called. Count: "
                  << windows_.size() << std::endl;

        std::vector<std::shared_ptr<Domain::Window>> result;
        result.reserve(windows_.size());

        for (auto& [id, record] : windows_) {
            result.push_back(record.window);
        }

        return result;
    }
};

} // namespace UILib::Infrastructure
