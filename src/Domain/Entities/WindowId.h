

// ============================================================================
// src/Domain/Entities/WindowId.h
// ============================================================================
#pragma once
#include <cstdint>
#include <functional>
#include <string>

namespace MapleUI::Domain::Entities {

class WindowId {
private:
    uint64_t id_;

public:
    explicit WindowId(uint64_t id = 0) : id_(id) {}

    uint64_t value() const { return id_; }

    bool operator==(const WindowId& other) const {
        return id_ == other.id_;
    }

    bool operator!=(const WindowId& other) const {
        return !(*this == other);
    }

    bool operator<(const WindowId& other) const {
        return id_ < other.id_;
    }

    std::string toString() const {
        return std::to_string(id_);
    }
};

} // namespace MapleUI::Domain::Entities

namespace std {
    template<>
    struct hash<MapleUI::Domain::Entities::WindowId> {
        size_t operator()(const MapleUI::Domain::Entities::WindowId& id) const {
            return hash<uint64_t>()(id.value());
        }
    };
}
