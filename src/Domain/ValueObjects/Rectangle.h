

// ============================================================================
// src/Domain/ValueObjects/Rectangle.h
// ============================================================================
#pragma once
#include "Position.h"
#include "Size.h"

namespace MapleUI::Domain::ValueObjects {

struct Rectangle {
    Position position;
    Size size;

    Rectangle() = default;

    Rectangle(const Position& pos, const Size& sz)
        : position(pos), size(sz) {}

    Rectangle(int32_t x, int32_t y, uint32_t w, uint32_t h)
        : position(x, y), size(w, h) {}

    bool operator==(const Rectangle& other) const {
        return position == other.position && size == other.size;
    }

    bool operator!=(const Rectangle& other) const {
        return !(*this == other);
    }

    Rectangle withPosition(Position pos) const {
        return Rectangle(pos, size);
    }

    Rectangle withSize(Size sz) const {
        return Rectangle(position, sz);
    }

    bool contains(const Position& point) const {
        return point.x >= position.x &&
               point.x < position.x + static_cast<int32_t>(size.width) &&
               point.y >= position.y &&
               point.y < position.y + static_cast<int32_t>(size.height);
    }

    bool intersects(const Rectangle& other) const {
        return !(position.x >= other.position.x + static_cast<int32_t>(other.size.width) ||
                 other.position.x >= position.x + static_cast<int32_t>(size.width) ||
                 position.y >= other.position.y + static_cast<int32_t>(other.size.height) ||
                 other.position.y >= position.y + static_cast<int32_t>(size.height));
    }
};

} // namespace MapleUI::Domain::ValueObjects
