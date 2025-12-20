

// ============================================================================
// src/Application/Services/UIApplicationService.cpp - 优化版本
// ============================================================================
#include "UIApplicationService.h"

namespace MapleUI::Application::Services {

UIApplicationService::UIApplicationService(
    std::shared_ptr<Domain::Repositories::IWindowRepository> windowRepo
) : windowRepo_(windowRepo) {
    createWindowUseCase_ = std::make_unique<UseCases::CreateWindowUseCase>(windowRepo_);
    addWidgetUseCase_ = std::make_unique<UseCases::AddWidgetUseCase>(windowRepo_);
}

DTOs::WindowDTO UIApplicationService::createWindow(const DTOs::CreateWindowRequest& request) {
    return createWindowUseCase_->execute(request);
}

void UIApplicationService::showWindow(Domain::Entities::WindowId windowId) {
    auto aggregate = windowRepo_->findById(windowId);
    if (aggregate) {
        aggregate->getWindow()->show();
        windowRepo_->save(aggregate);
    }
}

void UIApplicationService::closeWindow(Domain::Entities::WindowId windowId) {
    auto aggregate = windowRepo_->findById(windowId);
    if (aggregate) {
        aggregate->getWindow()->close();
        windowRepo_->save(aggregate);
    }
}

bool UIApplicationService::addWidget(const DTOs::AddWidgetRequest& request) {
    return addWidgetUseCase_->execute(request);
}

bool UIApplicationService::updateWidget(
    Domain::Entities::WindowId windowId,
    std::shared_ptr<Domain::Entities::Widget> widget
) {
    auto aggregate = windowRepo_->findById(windowId);
    if (!aggregate) return false;

    aggregate->updateWidget(widget);
    windowRepo_->save(aggregate);
    return true;
}

std::shared_ptr<Domain::Aggregates::UITreeAggregate>
UIApplicationService::getWindowAggregate(Domain::Entities::WindowId windowId) {
    return windowRepo_->findById(windowId);
}

void UIApplicationService::saveWindowAggregate(
    std::shared_ptr<Domain::Aggregates::UITreeAggregate> aggregate
) {
    windowRepo_->save(aggregate);
}

void UIApplicationService::requestRender(Domain::Entities::WindowId) {
    // Rendering is handled by the platform layer
}

void UIApplicationService::requestFullRender() {
    auto allWindows = windowRepo_->findAll();
    for (const auto& aggregate : allWindows) {
        requestRender(aggregate->getId());
    }
}


} // namespace MapleUI::Application::Services
