

// ============================================================================
// src/Application/UseCases/CreateWindowUseCase.cpp
// ============================================================================
#include "CreateWindowUseCase.h"

namespace UILib::Application {

CreateWindowUseCase::CreateWindowUseCase(
    std::shared_ptr<Infrastructure::IWindowPlatform> platform,
    std::shared_ptr<Infrastructure::IWindowRepository> repository)
    : platform_(std::move(platform))
    , repository_(std::move(repository))
{}

Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
CreateWindowUseCase::execute(const WindowDTO& dto) {
    try {
        auto window = std::make_shared<Domain::Window>(
            Domain::WindowTitle{dto.title},
            Domain::WindowSize{dto.width, dto.height},
            Domain::WindowPosition{
                dto.x.value_or(100),
                dto.y.value_or(100)
            }
        );

        auto platform_result = platform_->create_window(*window);
        if (!platform_result) {
            return Domain::unexpected<std::shared_ptr<Domain::Window>, std::string>(
                "Platform error: " + platform_result.error().message
            );
        }

        repository_->add(window, std::move(platform_result.value()));

        return window;

    } catch (const std::exception& e) {
        return Domain::unexpected<std::shared_ptr<Domain::Window>, std::string>(
            std::string("Failed to create window: ") + e.what()
        );
    }
}

} // namespace UILib::Application
