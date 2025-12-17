// // ============================================================================
// // src/Presentation/WindowBuilder.h
// // ============================================================================
// #pragma once
// #include "../Application/DTOs/WindowDTO.h"
// #include <string>
// #include <optional>

// namespace UILib::Presentation {

// class WindowBuilder {
// private:
//     Application::WindowDTO dto_;

// public:
//     WindowBuilder() {
//         dto_.width = 800;
//         dto_.height = 600;
//         dto_.title = "Window";
//     }

//     WindowBuilder& with_title(std::string title) {
//         dto_.title = std::move(title);
//         return *this;
//     }

//     WindowBuilder& with_size(int width, int height) {
//         dto_.width = width;
//         dto_.height = height;
//         return *this;
//     }

//     WindowBuilder& at_position(int x, int y) {
//         dto_.x = x;
//         dto_.y = y;
//         return *this;
//     }

//     WindowBuilder& centered() {
//         dto_.x = std::nullopt;
//         dto_.y = std::nullopt;
//         return *this;
//     }

//     Application::WindowDTO build() const {
//         return dto_;
//     }
// };

// } // namespace UILib::Presentation
