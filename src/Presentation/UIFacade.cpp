// ============================================================================
// src/Presentation/UIFacade.cpp
// ============================================================================
#include "UIFacade.h"
#include <iostream>

namespace UILib::Presentation {

UIFacade::UIFacade()
    : platform_(Infrastructure::PlatformFactory::create())
    , repository_(std::make_shared<Infrastructure::WindowRepository>())
{
    std::cout << "[UIFacade] Initializing..." << std::endl;

    create_window_use_case_ = std::make_unique<Application::CreateWindowUseCase>(
        platform_, repository_
    );
    show_window_use_case_ = std::make_unique<Application::ShowWindowUseCase>(
        platform_, repository_
    );
    close_window_use_case_ = std::make_unique<Application::CloseWindowUseCase>(
        platform_, repository_
    );
    resize_window_use_case_ = std::make_unique<Application::ResizeWindowUseCase>(
        platform_, repository_
    );

    std::cout << "[UIFacade] Initialized successfully" << std::endl;
}

Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
UIFacade::create_window(const Application::WindowDTO& dto) {
    std::cout << "[UIFacade] create_window called" << std::endl;
    auto result = create_window_use_case_->execute(dto);
    std::cout << "[UIFacade] create_window result: "
              << (result.has_value() ? "success" : "failed") << std::endl;
    return result;
}

Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
UIFacade::create_and_show_window(const Application::WindowDTO& dto) {
    std::cout << "[UIFacade] create_and_show_window called" << std::endl;

    auto result = create_window(dto);
    if (!result) {
        std::cerr << "[UIFacade] Failed to create window: " << result.error() << std::endl;
        return result;
    }

    std::cout << "[UIFacade] Window created, now showing..." << std::endl;
    auto window = result.value();

    std::cout << "[UIFacade] Calling show_window with ID: " << window->id().value() << std::endl;
    auto show_result = show_window(window->id());

    if (!show_result) {
        std::cerr << "[UIFacade] Failed to show window: " << show_result.error() << std::endl;
        close_window(window->id());
        std::string error = show_result.error();
        return Domain::unexpected<std::shared_ptr<Domain::Window>, std::string>(
            std::move(error)
        );
    }

    std::cout << "[UIFacade] Window shown successfully" << std::endl;
    return window;
}

Domain::Expected<void, std::string>
UIFacade::show_window(const Domain::Entities::WindowId& id) {
    std::cout << "[UIFacade] show_window called for ID: " << id.value() << std::endl;
    auto result = show_window_use_case_->execute(id);
    std::cout << "[UIFacade] show_window result: "
              << (result.has_value() ? "success" : "failed") << std::endl;
    if (!result) {
        std::cerr << "[UIFacade] show_window error: " << result.error() << std::endl;
    }
    return result;
}

Domain::Expected<void, std::string>
UIFacade::close_window(const Domain::Entities::WindowId& id) {
    std::cout << "[UIFacade] close_window called for ID: " << id.value() << std::endl;
    return close_window_use_case_->execute(id);
}

Domain::Expected<void, std::string>
UIFacade::resize_window(const Domain::Entities::WindowId& id, int width, int height) {
    std::cout << "[UIFacade] resize_window called for ID: " << id.value() << std::endl;
    try {
        return resize_window_use_case_->execute(
            id, Domain::WindowSize{width, height}
        );
    } catch (const std::exception& e) {
        std::cerr << "[UIFacade] resize_window exception: " << e.what() << std::endl;
        std::string error = std::string("Resize failed: ") + e.what();
        return Domain::unexpected_void<std::string>(std::move(error));
    }
}

std::vector<std::shared_ptr<Domain::Window>>
UIFacade::all_windows() {
    return repository_->all();
}

void UIFacade::run() {
    std::cout << "[UIFacade] Starting event loop" << std::endl;
    platform_->run_event_loop();
    std::cout << "[UIFacade] Event loop ended" << std::endl;
}

bool UIFacade::process_events() {
    return platform_->process_events();
}

WindowBuilder UIFacade::builder() {
    return WindowBuilder{};
}

} // namespace UILib::Presentation
