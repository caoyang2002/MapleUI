

// src/Presentation/UIFacade.cpp
#include "UIFacade.h"
#include "../Domain/Events/WindowEvent.h"
#include "../Domain/Events/ButtonEvent.h"

namespace MapleUI::Presentation {

UIFacade::UIFacade(
    std::shared_ptr<Application::UseCases::CreateWindowUseCase> createWindow,
    std::shared_ptr<Application::UseCases::ShowWindowUseCase> showWindow,
    std::shared_ptr<Application::UseCases::AddWidgetUseCase> addWidget,
    std::shared_ptr<Application::UseCases::UpdateWidgetUseCase> updateWidget,
    std::shared_ptr<Domain::Services::IEventLoop> eventLoop,
    std::shared_ptr<Domain::Events::EventDispatcher> dispatcher
) : createWindowUseCase_(createWindow)
  , showWindowUseCase_(showWindow)
  , addWidgetUseCase_(addWidget)
  , updateWidgetUseCase_(updateWidget)
  , eventLoop_(eventLoop)
  , eventDispatcher_(dispatcher)
{}

std::shared_ptr<Domain::Entities::Window> UIFacade::createWindow(
    const std::string& title,
    int x, int y,
    unsigned int width, unsigned int height
) {
    Domain::ValueObjects::Rectangle bounds(x, y, width, height);
    return createWindowUseCase_->execute(title, bounds);
}

void UIFacade::showWindow(Domain::Entities::WindowId windowId) {
    showWindowUseCase_->execute(windowId);
}

void UIFacade::centerWindow(Domain::Entities::WindowId windowId) {
    // This would call a center use case if we had one
}

std::shared_ptr<Domain::UI::Button> UIFacade::createButton(
    Domain::Entities::WindowId windowId,
    int x, int y, unsigned int width, unsigned int height,
    const std::string& title
) {
    Domain::ValueObjects::Rectangle bounds(x, y, width, height);
    auto button = std::make_shared<Domain::UI::Button>(bounds, title);
    addWidgetUseCase_->execute(windowId, button);
    return button;
}

std::shared_ptr<Domain::UI::Label> UIFacade::createLabel(
    Domain::Entities::WindowId windowId,
    int x, int y, unsigned int width, unsigned int height,
    const std::string& text
) {
    Domain::ValueObjects::Rectangle bounds(x, y, width, height);
    auto label = std::make_shared<Domain::UI::Label>(bounds, text);
    addWidgetUseCase_->execute(windowId, label);
    return label;
}

void UIFacade::updateWidget(Domain::Entities::WindowId windowId, std::shared_ptr<Domain::UI::Widget> widget) {
    updateWidgetUseCase_->execute(windowId, widget);
}

void UIFacade::onButtonClick(std::function<void(const Domain::Events::ButtonClickedEvent&)> handler) {
    eventDispatcher_->subscribe(Domain::Events::EventType::ButtonClicked,
        [handler](const Domain::Events::Event& event) {
            handler(static_cast<const Domain::Events::ButtonClickedEvent&>(event));
        });
}

void UIFacade::onWindowClose(std::function<void(const Domain::Events::WindowClosedEvent&)> handler) {
    eventDispatcher_->subscribe(Domain::Events::EventType::WindowClosed,
        [handler](const Domain::Events::Event& event) {
            handler(static_cast<const Domain::Events::WindowClosedEvent&>(event));
        });
}

void UIFacade::run() {
    eventLoop_->run();
}

void UIFacade::stop() {
    eventLoop_->stop();
}

void UIFacade::runOnMainThread(std::function<void()> task) {
    eventLoop_->runOnMainThread(task);
}

} // namespace MapleUI::Presentation
