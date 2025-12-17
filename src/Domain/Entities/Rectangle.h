

// // ============================================================================
// // src/Domain/Entities/Rectangle.h
// // ============================================================================
// #pragma once
// #include "../ValueObjects/Position.h"
// #include "../ValueObjects/Size.h"

// namespace UILib::Domain {

// template<Numeric T>
// class Rectangle {
// private:
//     Position<T> position_;
//     Size<T> size_;

// public:
//     constexpr Rectangle(Position<T> pos, Size<T> size)
//         : position_(pos), size_(size) {}

//     constexpr Rectangle(T x, T y, T width, T height)
//         : position_(x, y), size_(width, height) {}

//     [[nodiscard]] constexpr const Position<T>& position() const noexcept {
//         return position_;
//     }
//     [[nodiscard]] constexpr const Size<T>& size() const noexcept {
//         return size_;
//     }

//     [[nodiscard]] constexpr T x() const noexcept { return position_.x(); }
//     [[nodiscard]] constexpr T y() const noexcept { return position_.y(); }
//     [[nodiscard]] constexpr T width() const noexcept { return size_.width(); }
//     [[nodiscard]] constexpr T height() const noexcept { return size_.height(); }

//     constexpr bool contains(const Position<T>& point) const noexcept {
//         return point.x() >= x() && point.x() <= x() + width() &&
//                point.y() >= y() && point.y() <= y() + height();
//     }

//     bool operator==(const Rectangle&) const = default;
// };

// using WindowRectangle = Rectangle<int>;

// } // namespace UILib::Domain
