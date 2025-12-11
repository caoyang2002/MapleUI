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
}

Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
UIFacade::create_window(const Application::WindowDTO& dto) {
    return create_window_use_case_->execute(dto);
}

Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
UIFacade::create_and_show_window(const Application::WindowDTO& dto) {
    auto result = create_window(dto);
    if (!result) {
        return result;
    }

    auto window = result.value();
    auto show_result = show_window(window->id());
    if (!show_result) {
        close_window(window->id());
        // 修复：传递右值引用
        std::string error = show_result.error();
        return Domain::unexpected<std::shared_ptr<Domain::Window>, std::string>(
            std::move(error)
        );
    }

    return window;
}

Domain::Expected<void, std::string>
UIFacade::show_window(const Domain::WindowId& id) {
    return show_window_use_case_->execute(id);
}

Domain::Expected<void, std::string>
UIFacade::close_window(const Domain::WindowId& id) {
    return close_window_use_case_->execute(id);
}

Domain::Expected<void, std::string>
UIFacade::resize_window(const Domain::WindowId& id, int width, int height) {
    try {
        return resize_window_use_case_->execute(
            id, Domain::WindowSize{width, height}
        );
    } catch (const std::exception& e) {
        std::string error = std::string("Resize failed: ") + e.what();
        return Domain::unexpected_void<std::string>(std::move(error));
    }
}

std::vector<std::shared_ptr<Domain::Window>>
UIFacade::all_windows() {
    return repository_->all();
}

void UIFacade::run() {
    platform_->run_event_loop();
}

bool UIFacade::process_events() {
    return platform_->process_events();
}

WindowBuilder UIFacade::builder() {
    return WindowBuilder{};
}

} // namespace UILib::Presentation
