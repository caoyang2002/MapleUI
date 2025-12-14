// ============================================================================
// src/Presentation/UIFacade.h
// ============================================================================
#pragma once
#include "../Domain/Entities/Window.h"
#include "../Domain/Entities/WindowId.h"
#include "../Domain/Common/Expected.h"
#include "../Infrastructure/Platform/IWindowPlatform.h"
#include "../Infrastructure/Repositories/IWindowRepository.h"
#include "../Application/UseCases/CreateWindowUseCase.h"
#include "../Application/UseCases/ShowWindowUseCase.h"
#include "../Application/UseCases/CloseWindowUseCase.h"
#include "../Application/UseCases/ResizeWindowUseCase.h"
#include "WindowBuilder.h"
#include <memory>

namespace UILib::Presentation {

class UIFacade {
private:
    std::shared_ptr<Infrastructure::IWindowPlatform> platform_;
    std::shared_ptr<Infrastructure::IWindowRepository> repository_;

    std::unique_ptr<Application::CreateWindowUseCase> create_window_use_case_;
    std::unique_ptr<Application::ShowWindowUseCase> show_window_use_case_;
    std::unique_ptr<Application::CloseWindowUseCase> close_window_use_case_;
    std::unique_ptr<Application::ResizeWindowUseCase> resize_window_use_case_;

public:
    UIFacade();

    Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
    create_window(const Application::WindowDTO& dto);

    Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
    create_and_show_window(const Application::WindowDTO& dto);

    Domain::Expected<void, std::string>
    show_window(const Domain::Entities::WindowId& id);

    Domain::Expected<void, std::string>
    close_window(const Domain::Entities::WindowId& id);

    Domain::Expected<void, std::string>
    resize_window(const Domain::Entities::WindowId& id, int width, int height);

    std::vector<std::shared_ptr<Domain::Window>> all_windows();

    void run();
    bool process_events();

    static WindowBuilder builder();
};

} // namespace UILib::Presentation
