// // ============================================================================
// // src/Application/UseCases/CloseWindowUseCase.h
// // ============================================================================
// #pragma once
// #include "../../Domain/Entities/WindowId.h"
// #include "../../Domain/Common/Expected.h"
// #include "../../Infrastructure/Platform/IWindowPlatform.h"
// #include "../../Infrastructure/Repositories/IWindowRepository.h"
// #include <memory>

// namespace UILib::Application {

// class CloseWindowUseCase {
// private:
//     std::shared_ptr<Infrastructure::IWindowPlatform> platform_;
//     std::shared_ptr<Infrastructure::IWindowRepository> repository_;

// public:
//     CloseWindowUseCase(
//         std::shared_ptr<Infrastructure::IWindowPlatform> platform,
//         std::shared_ptr<Infrastructure::IWindowRepository> repository)
//         : platform_(std::move(platform))
//         , repository_(std::move(repository))
//     {}

//     Domain::Expected<void, std::string>
//     execute(const Domain::Entities::WindowId& window_id) {
//         auto record = repository_->find_by_id(window_id);
//         if (!record) {
//             return Domain::unexpected_void<std::string>("Window not found");
//         }

//         auto& window = record.value()->window;
//         auto& handle = record.value()->platform_handle;

//         window->close();

//         auto result = platform_->close_window(*handle);
//         if (!result) {
//             return Domain::unexpected_void<std::string>(
//                 "Platform error: " + result.error().message
//             );
//         }

//         repository_->remove(window_id);

//         return {};
//     }
// };

// } // namespace UILib::Application
