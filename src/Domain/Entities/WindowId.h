// ============================================================================
// src/Domain/Entities/WindowId.h
// ============================================================================
#pragma once
#include <cstdint>
#include <atomic>
#include <compare>
#include <type_traits>

namespace UILib::Domain::Entities {

class WindowId {
private:
    uint64_t id_;
    static inline std::atomic<uint64_t> next_id_{1};

public:
    WindowId() : id_(next_id_.fetch_add(1, std::memory_order_relaxed)) {}
    explicit WindowId(uint64_t id) : id_(id) {}

    [[nodiscard]] uint64_t value() const noexcept { return id_; }

#if __cplusplus >= 202002L && (!defined(_MSC_VER) || _MSC_VER >= 1929)
    // C++20 三路比较运算符
    auto operator<=>(const WindowId&) const = default;
#else
    // C++17 及以下的传统实现
    bool operator==(const WindowId& other) const noexcept {
        return id_ == other.id_;
    }
    
    bool operator!=(const WindowId& other) const noexcept {
        return id_ != other.id_;
    }
    
    bool operator<(const WindowId& other) const noexcept {
        return id_ < other.id_;
    }
    
    bool operator<=(const WindowId& other) const noexcept {
        return id_ <= other.id_;
    }
    
    bool operator>(const WindowId& other) const noexcept {
        return id_ > other.id_;
    }
    
    bool operator>=(const WindowId& other) const noexcept {
        return id_ >= other.id_;
    }
#endif
};

} // namespace UILib::Domain