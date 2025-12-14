
// ============================================================================
// src/Application/UseCases/ShowWindowUseCase.cpp
// ============================================================================
#include "ShowWindowUseCase.h"
#include <iostream>

namespace UILib::Application {

ShowWindowUseCase::ShowWindowUseCase(
    std::shared_ptr<Infrastructure::IWindowPlatform> platform,
    std::shared_ptr<Infrastructure::IWindowRepository> repository)
    : platform_(std::move(platform))
    , repository_(std::move(repository))
{
    std::cout << "[ShowWindowUseCase] Initialized" << std::endl;
}

Domain::Expected<void, std::string>
ShowWindowUseCase::execute(const Domain::Entities::WindowId& window_id) {
    std::cout << "[ShowWindowUseCase] Executing for window ID: " << window_id.value() << std::endl;

    std::cout << "[ShowWindowUseCase] Finding window in repository..." << std::endl;
    auto record = repository_->find_by_id(window_id);

    if (!record) {
        std::cerr << "[ShowWindowUseCase] Window not found in repository" << std::endl;
        return Domain::unexpected_void<std::string>("Window not found");
    }

    std::cout << "[ShowWindowUseCase] Window found" << std::endl;
    auto& window = record.value()->window;
    auto& handle = record.value()->platform_handle;

    std::cout << "[ShowWindowUseCase] Checking if can show..." << std::endl;
    if (!Domain::Services::WindowService::can_show(*window)) {
        std::cerr << "[ShowWindowUseCase] Cannot show window in current state" << std::endl;
        return Domain::unexpected_void<std::string>("Cannot show window in current state");
    }

    std::cout << "[ShowWindowUseCase] Calling window->show()..." << std::endl;
    window->show();

    std::cout << "[ShowWindowUseCase] Calling platform->show_window()..." << std::endl;
    auto result = platform_->show_window(*handle);

    if (!result) {
        std::cerr << "[ShowWindowUseCase] Platform show failed: "
                 << result.error().message << std::endl;
        return Domain::unexpected_void<std::string>(
            "Platform error: " + result.error().message
        );
    }

    std::cout << "[ShowWindowUseCase] Success!" << std::endl;
    return {};
}

} // namespace UILib::Application
