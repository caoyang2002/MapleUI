// src/Presentation/UIFacade.h
#pragma once
#include <memory>
#include <string>
#include <functional>
#include "../Domain/Entities/Window.h"
#include "../Domain/Entities/WindowId.h"
#include "../Domain/UI/Button.h"
#include "../Domain/UI/Label.h"
#include "../Domain/Events/EventDispatcher.h"
#include "../Application/UseCases/CreateWindowUseCase.h"
#include "../Application/UseCases/ShowWindowUseCase.h"
#include "../Application/UseCases/AddWidgetUseCase.h"
#include "../Application/UseCases/UpdateWidgetUseCase.h"
#include "../Domain/Services/IEventLoop.h"
#include "../Domain/Events/ButtonEvent.h"
#include "../Domain/Events/WindowEvent.h"

namespace MapleUI::Presentation {

class UIFacade {
private:
    std::shared_ptr<Application::UseCases::CreateWindowUseCase> createWindowUseCase_;
    std::shared_ptr<Application::UseCases::ShowWindowUseCase> showWindowUseCase_;
    std::shared_ptr<Application::UseCases::AddWidgetUseCase> addWidgetUseCase_;
    std::shared_ptr<Application::UseCases::UpdateWidgetUseCase> updateWidgetUseCase_;
    std::shared_ptr<Domain::Services::IEventLoop> eventLoop_;
    std::shared_ptr<Domain::Events::EventDispatcher> eventDispatcher_;

public:
    UIFacade(
        std::shared_ptr<Application::UseCases::CreateWindowUseCase> createWindow,
        std::shared_ptr<Application::UseCases::ShowWindowUseCase> showWindow,
        std::shared_ptr<Application::UseCases::AddWidgetUseCase> addWidget,
        std::shared_ptr<Application::UseCases::UpdateWidgetUseCase> updateWidget,
        std::shared_ptr<Domain::Services::IEventLoop> eventLoop,
        std::shared_ptr<Domain::Events::EventDispatcher> dispatcher
    );

    // Window operations
    std::shared_ptr<Domain::Entities::Window> createWindow(
        const std::string& title,
        int x, int y,
        unsigned int width, unsigned int height
    );

    void showWindow(Domain::Entities::WindowId windowId);
    void centerWindow(Domain::Entities::WindowId windowId);

    // Widget creation helpers
    std::shared_ptr<Domain::UI::Button> createButton(
        Domain::Entities::WindowId windowId,
        int x, int y, unsigned int width, unsigned int height,
        const std::string& title
    );

    std::shared_ptr<Domain::UI::Label> createLabel(
        Domain::Entities::WindowId windowId,
        int x, int y, unsigned int width, unsigned int height,
        const std::string& text
    );

    // Widget operations
    void updateWidget(Domain::Entities::WindowId windowId, std::shared_ptr<Domain::UI::Widget> widget);

    // Event subscription
    void onButtonClick(std::function<void(const Domain::Events::ButtonClickedEvent&)> handler);
    void onWindowClose(std::function<void(const Domain::Events::WindowClosedEvent&)> handler);

    // Event loop
    void run();
    void stop();
    void runOnMainThread(std::function<void()> task);
};

} // namespace MapleUI::Presentation
