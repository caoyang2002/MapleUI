

// ============================================================================
// src/Domain/Entities/WidgetId.h
// ============================================================================
#pragma once
#include <cstdint>
#include <functional>
#include <string>

namespace MapleUI::Domain::Entities {

class WidgetId {
private:
    uint64_t id_;

public:
    explicit WidgetId(uint64_t id = 0) : id_(id) {}

    uint64_t value() const { return id_; }

    bool operator==(const WidgetId& other) const {
        return id_ == other.id_;
    }

    bool operator!=(const WidgetId& other) const {
        return !(*this == other);
    }

    bool operator<(const WidgetId& other) const {
        return id_ < other.id_;
    }

    std::string toString() const {
        return std::to_string(id_);
    }
};

} // namespace MapleUI::Domain::Entities

namespace std {
    template<>
    struct hash<MapleUI::Domain::Entities::WidgetId> {
        size_t operator()(const MapleUI::Domain::Entities::WidgetId& id) const {
            return hash<uint64_t>()(id.value());
        }
    };
}
