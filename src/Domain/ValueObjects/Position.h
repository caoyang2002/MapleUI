

// ============================================================================
// src/Domain/ValueObjects/Position.h
// ============================================================================
#pragma once
#include <cstdint>

namespace MapleUI::Domain::ValueObjects {

struct Position {
    int32_t x;
    int32_t y;

    Position(int32_t x = 0, int32_t y = 0) : x(x), y(y) {}

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Position& other) const {
        return !(*this == other);
    }

    Position operator+(const Position& other) const {
        return Position(x + other.x, y + other.y);
    }

    Position operator-(const Position& other) const {
        return Position(x - other.x, y - other.y);
    }
};

} // namespace MapleUI::Domain::ValueObjects
