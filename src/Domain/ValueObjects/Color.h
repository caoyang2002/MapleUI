

// ============================================================================
// src/Domain/ValueObjects/Color.h
// ============================================================================
#pragma once
#include <cstdint>

namespace MapleUI::Domain::ValueObjects {

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    Color(uint8_t r = 0, uint8_t g = 0, uint8_t b = 0, uint8_t a = 255)
        : r(r), g(g), b(b), a(a) {}

    explicit Color(uint32_t rgba)
        : r((rgba >> 24) & 0xFF)
        , g((rgba >> 16) & 0xFF)
        , b((rgba >> 8) & 0xFF)
        , a(rgba & 0xFF)
    {}

    uint32_t toRGBA() const {
        return (static_cast<uint32_t>(r) << 24) |
               (static_cast<uint32_t>(g) << 16) |
               (static_cast<uint32_t>(b) << 8) |
               static_cast<uint32_t>(a);
    }

    bool operator==(const Color& other) const {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }

    bool operator!=(const Color& other) const {
        return !(*this == other);
    }

    static Color Black() { return Color(0, 0, 0, 255); }
    static Color White() { return Color(255, 255, 255, 255); }
    static Color Red() { return Color(255, 0, 0, 255); }
    static Color Green() { return Color(0, 255, 0, 255); }
    static Color Blue() { return Color(0, 0, 255, 255); }
    static Color Transparent() { return Color(0, 0, 0, 0); }
};

} // namespace MapleUI::Domain::ValueObjects
