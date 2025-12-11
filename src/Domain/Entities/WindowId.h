// ============================================================================
// src/Domain/Entities/WindowId.h
// ============================================================================
#pragma once
#include <cstdint>
#include <atomic>
#include <compare>

namespace UILib::Domain {

class WindowId {
private:
    uint64_t id_;
    static inline std::atomic<uint64_t> next_id_{1};

public:
    WindowId() : id_(next_id_.fetch_add(1, std::memory_order_relaxed)) {}
    explicit WindowId(uint64_t id) : id_(id) {}

    [[nodiscard]] uint64_t value() const noexcept { return id_; }

    bool operator==(const WindowId&) const = default;
    auto operator<=>(const WindowId&) const = default;
};

} // namespace UILib::Domain
