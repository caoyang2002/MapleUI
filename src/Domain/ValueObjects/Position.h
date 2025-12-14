// ============================================================================
// src/Domain/ValueObjects/Position.h
// ============================================================================
#pragma once

#include "../Common/Concepts.h"
#include <string>
#include <type_traits>

namespace UILib::Domain {

template<Numeric T>
class Position {
private:
    T x_;
    T y_;

public:
    constexpr Position() : x_{}, y_{} {}
    constexpr Position(T x, T y) : x_(x), y_(y) {}

    // 访问器
    [[nodiscard]] constexpr T x() const noexcept { return x_; }
    [[nodiscard]] constexpr T y() const noexcept { return y_; }

    // 设置器（返回新对象，保持不可变性）
    [[nodiscard]] constexpr Position with_x(T new_x) const noexcept {
        return Position(new_x, y_);
    }
    
    [[nodiscard]] constexpr Position with_y(T new_y) const noexcept {
        return Position(x_, new_y);
    }

    // 数学运算
    [[nodiscard]] constexpr Position operator+(const Position& other) const noexcept {
        return Position(x_ + other.x_, y_ + other.y_);
    }
    
    [[nodiscard]] constexpr Position operator-(const Position& other) const noexcept {
        return Position(x_ - other.x_, y_ - other.y_);
    }
    
    [[nodiscard]] constexpr Position operator*(T scalar) const noexcept {
        return Position(x_ * scalar, y_ * scalar);
    }
    
    [[nodiscard]] constexpr Position operator/(T scalar) const noexcept {
        return Position(x_ / scalar, y_ / scalar);
    }

    // 比较运算符（使用C++20三路比较）
    [[nodiscard]] constexpr bool operator==(const Position&) const = default;
    
#if __cplusplus >= 202002L && (!defined(_MSC_VER) || _MSC_VER >= 1929)
    [[nodiscard]] constexpr auto operator<=>(const Position&) const = default;
#else
    // C++17及以下的实现
    [[nodiscard]] constexpr bool operator!=(const Position& other) const noexcept {
        return !(*this == other);
    }
    
    [[nodiscard]] constexpr bool operator<(const Position& other) const noexcept {
        return (x_ < other.x_) || (x_ == other.x_ && y_ < other.y_);
    }
    
    [[nodiscard]] constexpr bool operator<=(const Position& other) const noexcept {
        return !(other < *this);
    }
    
    [[nodiscard]] constexpr bool operator>(const Position& other) const noexcept {
        return other < *this;
    }
    
    [[nodiscard]] constexpr bool operator>=(const Position& other) const noexcept {
        return !(*this < other);
    }
#endif

    // 点积
    [[nodiscard]] constexpr T dot(const Position& other) const noexcept {
        return x_ * other.x_ + y_ * other.y_;
    }

    // 长度平方（避免平方根计算）
    [[nodiscard]] constexpr T length_squared() const noexcept {
        return x_ * x_ + y_ * y_;
    }

    // 距离平方
    [[nodiscard]] constexpr T distance_squared(const Position& other) const noexcept {
        T dx = x_ - other.x_;
        T dy = y_ - other.y_;
        return dx * dx + dy * dy;
    }

    // 转换为字符串
    [[nodiscard]] std::string to_string() const {
        if constexpr (std::is_integral_v<T>) {
            return "Position(" + std::to_string(x_) + ", " + std::to_string(y_) + ")";
        } else if constexpr (std::is_floating_point_v<T>) {
            // 对浮点数进行格式化
            char buffer[64];
            snprintf(buffer, sizeof(buffer), "Position(%.2f, %.2f)", 
                     static_cast<double>(x_), static_cast<double>(y_));
            return buffer;
        } else {
            return "Position(x, y)";
        }
    }

    // 静态工厂方法
    [[nodiscard]] static constexpr Position zero() noexcept {
        return Position(T{0}, T{0});
    }
    
    [[nodiscard]] static constexpr Position one() noexcept {
        return Position(T{1}, T{1});
    }
    
    // 从元组创建
    [[nodiscard]] static constexpr Position from_tuple(std::tuple<T, T> tuple) noexcept {
        return Position(std::get<0>(tuple), std::get<1>(tuple));
    }
    
    // 转换为元组
    [[nodiscard]] constexpr std::tuple<T, T> to_tuple() const noexcept {
        return std::make_tuple(x_, y_);
    }
};

// 常用类型别名
using PositionI = Position<int>;
using PositionF = Position<float>;
using PositionD = Position<double>;
using WindowPosition = Position<int>;

// 流输出支持
template<Numeric T>
inline std::ostream& operator<<(std::ostream& os, const Position<T>& pos) {
    return os << pos.to_string();
}

} // namespace UILib::Domain