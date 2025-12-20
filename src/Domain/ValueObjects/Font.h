

// ============================================================================
// src/Domain/ValueObjects/Font.h
// ============================================================================
#pragma once
#include <string>

namespace MapleUI::Domain::ValueObjects {

struct Font {
    std::string family;
    int size;
    bool bold;
    bool italic;

    Font(std::string family = "System", int size = 14, bool bold = false, bool italic = false)
        : family(std::move(family)), size(size), bold(bold), italic(italic) {}

    bool operator==(const Font& other) const {
        return family == other.family &&
               size == other.size &&
               bold == other.bold &&
               italic == other.italic;
    }

    bool operator!=(const Font& other) const {
        return !(*this == other);
    }

    Font withSize(int newSize) const {
        return Font(family, newSize, bold, italic);
    }

    Font withBold(bool isBold) const {
        return Font(family, size, isBold, italic);
    }

    Font withItalic(bool isItalic) const {
        return Font(family, size, bold, isItalic);
    }

    static Font systemFont(int size = 14) {
        return Font("System", size);
    }

    static Font monospacedFont(int size = 12) {
        return Font("Monospace", size);
    }
};

} // namespace MapleUI::Domain::ValueObjects
