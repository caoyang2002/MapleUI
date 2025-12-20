

// ============================================================================
// src/Domain/ValueObjects/Size.h
// ============================================================================
#pragma once
#include <cstdint>
#include <algorithm>

namespace MapleUI::Domain::ValueObjects {

struct Size {
    uint32_t width;
    uint32_t height;

    Size(uint32_t w = 0, uint32_t h = 0) : width(w), height(h) {}

    bool isValid() const {
        return width > 0 && height > 0;
    }

    bool operator==(const Size& other) const {
        return width == other.width && height == other.height;
    }

    bool operator!=(const Size& other) const {
        return !(*this == other);
    }

    Size expandedBy(int32_t amount) const {
        return Size(
            std::max(0, static_cast<int32_t>(width) + amount),
            std::max(0, static_cast<int32_t>(height) + amount)
        );
    }

    Size contractedBy(int32_t amount) const {
        return expandedBy(-amount);
    }
};

} // namespace MapleUI::Domain::ValueObjects
