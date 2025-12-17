

// // ============================================================================
// // src/Domain/Services/WindowService.h
// // ============================================================================
// #pragma once
// #include "../Entities/Window.h"
// #include <memory>

// namespace UILib::Domain::Services {

// class WindowService {
// public:
//     virtual ~WindowService() = default;

//     // 领域服务方法
//     static bool can_resize(const Window& window, WindowSize new_size) {
//         return !window.is_closed() &&
//                new_size.width() >= 100 && new_size.height() >= 100 &&
//                new_size.width() <= 4096 && new_size.height() <= 4096;
//     }

//     static bool can_move(const Window& window, WindowPosition new_position) {
//         return !window.is_closed() &&
//                new_position.x() >= -4096 && new_position.x() <= 4096 &&
//                new_position.y() >= -4096 && new_position.y() <= 4096;
//     }

//     static bool can_show(const Window& window) {
//         return !window.is_closed() && !window.is_visible();
//     }
// };

// } // namespace UILib::Domain::Services
