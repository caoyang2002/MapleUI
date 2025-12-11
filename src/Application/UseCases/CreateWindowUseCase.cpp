// ============================================================================
// src/Application/UseCases/CreateWindowUseCase.cpp
// ============================================================================
#include "CreateWindowUseCase.h"
#include <iostream>

namespace UILib::Application {

CreateWindowUseCase::CreateWindowUseCase(
    std::shared_ptr<Infrastructure::IWindowPlatform> platform,
    std::shared_ptr<Infrastructure::IWindowRepository> repository)
    : platform_(std::move(platform))
    , repository_(std::move(repository))
{
    std::cout << "[CreateWindowUseCase] Initialized" << std::endl;
}

Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
CreateWindowUseCase::execute(const WindowDTO& dto) {
    std::cout << "[CreateWindowUseCase] Executing..." << std::endl;

    try {
        std::cout << "[CreateWindowUseCase] Creating domain window..." << std::endl;
        auto window = std::make_shared<Domain::Window>(
            Domain::WindowTitle{dto.title},
            Domain::WindowSize{dto.width, dto.height},
            Domain::WindowPosition{
                dto.x.value_or(100),
                dto.y.value_or(100)
            }
        );

        std::cout << "[CreateWindowUseCase] Creating platform window..." << std::endl;
        auto platform_result = platform_->create_window(*window);

        if (!platform_result) {
            std::cerr << "[CreateWindowUseCase] Platform creation failed: "
                     << platform_result.error().message << std::endl;
            return Domain::unexpected<std::shared_ptr<Domain::Window>, std::string>(
                "Platform error: " + platform_result.error().message
            );
        }

        std::cout << "[CreateWindowUseCase] Adding to repository..." << std::endl;
        repository_->add(window, std::move(platform_result.value()));

        std::cout << "[CreateWindowUseCase] Success!" << std::endl;
        return window;

    } catch (const std::exception& e) {
        std::cerr << "[CreateWindowUseCase] Exception: " << e.what() << std::endl;
        return Domain::unexpected<std::shared_ptr<Domain::Window>, std::string>(
            std::string("Failed to create window: ") + e.what()
        );
    }
}

} // namespace UILib::Application
