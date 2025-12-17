// src/Domain/ValueObjects/Position.h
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
};

} // namespace MapleUI::Domain::ValueObjects

// src/Domain/ValueObjects/Size.h
#pragma once
#include <cstdint>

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
};

} // namespace MapleUI::Domain::ValueObjects
