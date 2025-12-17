// // ============================================================================
// // src/Domain/Common/Expected.h
// // ============================================================================
// #pragma once
// #include <variant>
// #include <utility>
// #include <stdexcept>

// namespace UILib::Domain {

// // 简化的 Expected 实现（类似 std::expected）
// template<typename T, typename E>
// class Expected {
// private:
//     std::variant<T, E> data_;
//     bool has_value_;

// public:
//     // 构造函数
//     Expected(const T& value) : data_(value), has_value_(true) {}
//     Expected(T&& value) : data_(std::move(value)), has_value_(true) {}

//     // 错误构造
//     struct ErrorTag {};
//     Expected(ErrorTag, const E& error) : data_(error), has_value_(false) {}
//     Expected(ErrorTag, E&& error) : data_(std::move(error)), has_value_(false) {}

//     // 检查是否有值
//     [[nodiscard]] bool has_value() const noexcept { return has_value_; }
//     [[nodiscard]] explicit operator bool() const noexcept { return has_value_; }

//     // 获取值
//     [[nodiscard]] T& value() & {
//         if (!has_value_) throw std::runtime_error("Expected: no value");
//         return std::get<T>(data_);
//     }

//     [[nodiscard]] const T& value() const & {
//         if (!has_value_) throw std::runtime_error("Expected: no value");
//         return std::get<T>(data_);
//     }

//     [[nodiscard]] T&& value() && {
//         if (!has_value_) throw std::runtime_error("Expected: no value");
//         return std::move(std::get<T>(data_));
//     }

//     // 获取错误
//     [[nodiscard]] E& error() & {
//         if (has_value_) throw std::runtime_error("Expected: has value");
//         return std::get<E>(data_);
//     }

//     [[nodiscard]] const E& error() const & {
//         if (has_value_) throw std::runtime_error("Expected: has value");
//         return std::get<E>(data_);
//     }

//     // 运算符重载
//     [[nodiscard]] T* operator->() { return &value(); }
//     [[nodiscard]] const T* operator->() const { return &value(); }
//     [[nodiscard]] T& operator*() & { return value(); }
//     [[nodiscard]] const T& operator*() const & { return value(); }
// };

// // void 特化
// template<typename E>
// class Expected<void, E> {
// private:
//     std::variant<std::monostate, E> data_;
//     bool has_value_;

// public:
//     Expected() : data_(std::monostate{}), has_value_(true) {}

//     struct ErrorTag {};
//     Expected(ErrorTag, const E& error) : data_(error), has_value_(false) {}
//     Expected(ErrorTag, E&& error) : data_(std::move(error)), has_value_(false) {}

//     [[nodiscard]] bool has_value() const noexcept { return has_value_; }
//     [[nodiscard]] explicit operator bool() const noexcept { return has_value_; }

//     [[nodiscard]] E& error() & {
//         if (has_value_) throw std::runtime_error("Expected: has value");
//         return std::get<E>(data_);
//     }

//     [[nodiscard]] const E& error() const & {
//         if (has_value_) throw std::runtime_error("Expected: has value");
//         return std::get<E>(data_);
//     }
// };

// // 辅助函数创建错误 - 用于非 void 返回类型
// template<typename T, typename E>
// Expected<T, E> unexpected(E&& error) {
//     return Expected<T, E>(typename Expected<T, E>::ErrorTag{}, std::forward<E>(error));
// }

// // 辅助函数创建错误 - 用于 void 返回类型
// template<typename E>
// Expected<void, E> unexpected_void(E&& error) {
//     return Expected<void, E>(typename Expected<void, E>::ErrorTag{}, std::forward<E>(error));
// }

// } // namespace UILib::Domain
