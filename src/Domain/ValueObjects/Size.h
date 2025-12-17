// // ============================================================================
// // src/Domain/ValueObjects/Size.h
// // ============================================================================
// #pragma once
// #include "../Common/Concepts.h"
// #include <stdexcept>

// namespace UILib::Domain {

// template<Numeric T>
// class Size {
// private:
//     T width_;
//     T height_;

// public:
//     constexpr Size(T width, T height) : width_(width), height_(height) {
//         if (width <= 0 || height <= 0) {
//             throw std::invalid_argument("Size dimensions must be positive");
//         }
//     }

//     constexpr T width() const noexcept { return width_; }
//     constexpr T height() const noexcept { return height_; }

//     constexpr bool operator==(const Size&) const = default;
//     constexpr auto operator<=>(const Size&) const = default;
// };

// using WindowSize = Size<int>;

// } // namespace UILib::Domain
