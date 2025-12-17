

// // ============================================================================
// // src/Application/UseCases/ResizeWindowUseCase.h
// // ============================================================================
// #pragma once
// #include "../../Domain/Entities/WindowId.h"
// #include "../../Domain/ValueObjects/Size.h"
// #include "../../Domain/Common/Expected.h"
// #include "../../Domain/Services/WindowService.h"
// #include "../../Infrastructure/Platform/IWindowPlatform.h"
// #include "../../Infrastructure/Repositories/IWindowRepository.h"
// #include <memory>

// namespace UILib::Application {

// class ResizeWindowUseCase {
// private:
//     std::shared_ptr<Infrastructure::IWindowPlatform> platform_;
//     std::shared_ptr<Infrastructure::IWindowRepository> repository_;

// public:
//     ResizeWindowUseCase(
//         std::shared_ptr<Infrastructure::IWindowPlatform> platform,
//         std::shared_ptr<Infrastructure::IWindowRepository> repository)
//         : platform_(std::move(platform))
//         , repository_(std::move(repository))
//     {}

//     Domain::Expected<void, std::string>
//     execute(const Domain::Entities::WindowId& window_id, Domain::WindowSize new_size) {
//         auto record = repository_->find_by_id(window_id);
//         if (!record) {
//             return Domain::unexpected_void<std::string>("Window not found");
//         }

//         auto& window = record.value()->window;
//         auto& handle = record.value()->platform_handle;

//         if (!Domain::Services::WindowService::can_resize(*window, new_size)) {
//             return Domain::unexpected_void<std::string>("Cannot resize window: size constraints violated");
//         }

//         window->resize(new_size);

//         auto result = platform_->resize_window(*handle, new_size);
//         if (!result) {
//             return Domain::unexpected_void<std::string>(
//                 "Platform error: " + result.error().message
//             );
//         }

//         return {};
//     }
// };

// } // namespace UILib::Application
