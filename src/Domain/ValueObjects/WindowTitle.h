// // ============================================================================
// // src/Domain/ValueObjects/WindowTitle.h
// // ============================================================================
// #pragma once
// #include <string>
// #include <string_view>
// #include <stdexcept>  // 添加这个头文件

// namespace UILib::Domain {

// class WindowTitle {
// private:
//     std::string title_;

// public:
//     explicit WindowTitle(std::string_view title) : title_(title) {
//         if (title.empty()) {
//             throw std::invalid_argument("Window title cannot be empty");
//         }
//         if (title.length() > 256) {
//             throw std::invalid_argument("Window title too long");
//         }
//     }

//     [[nodiscard]] const std::string& value() const noexcept { return title_; }
//     [[nodiscard]] std::string_view view() const noexcept { return title_; }

//     bool operator==(const WindowTitle&) const = default;
// };

// } // namespace UILib::Domain
