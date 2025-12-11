

// ============================================================================
// src/Domain/ValueObjects/Position.h
// ============================================================================
#pragma once
#include "../Common/Concepts.h"

namespace UILib::Domain {

template<Numeric T>
class Position {
private:
    T x_;
    T y_;

public:
    constexpr Position(T x, T y) : x_(x), y_(y) {}

    constexpr T x() const noexcept { return x_; }
    constexpr T y() const noexcept { return y_; }

    constexpr bool operator==(const Position&) const = default;
    constexpr auto operator<=>(const Position&) const = default;
};

using WindowPosition = Position<int>;

} // namespace UILib::Domain
