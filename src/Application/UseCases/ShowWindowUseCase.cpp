

// ============================================================================
// src/Application/UseCases/ShowWindowUseCase.cpp
// ============================================================================
#include "ShowWindowUseCase.h"

namespace UILib::Application {

ShowWindowUseCase::ShowWindowUseCase(
    std::shared_ptr<Infrastructure::IWindowPlatform> platform,
    std::shared_ptr<Infrastructure::IWindowRepository> repository)
    : platform_(std::move(platform))
    , repository_(std::move(repository))
{}

Domain::Expected<void, std::string>
ShowWindowUseCase::execute(const Domain::WindowId& window_id) {
    auto record = repository_->find_by_id(window_id);
    if (!record) {
        return Domain::unexpected_void<std::string>("Window not found");
    }

    auto& window = record.value()->window;
    auto& handle = record.value()->platform_handle;

    if (!Domain::Services::WindowService::can_show(*window)) {
        return Domain::unexpected_void<std::string>("Cannot show window in current state");
    }

    window->show();

    auto result = platform_->show_window(*handle);
    if (!result) {
        return Domain::unexpected_void<std::string>(
            "Platform error: " + result.error().message
        );
    }

    return {};
}

} // namespace UILib::Application
