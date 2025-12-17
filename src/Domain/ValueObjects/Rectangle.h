
// src/Domain/ValueObjects/Rectangle.h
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
};

} // namespace MapleUI::Domain::ValueObjects
