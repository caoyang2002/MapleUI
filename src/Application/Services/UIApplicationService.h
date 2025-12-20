

// ============================================================================
// src/Application/Services/UIApplicationService.h - 优化版本
// ============================================================================
#pragma once
#include "../../Domain/Repositories/IWindowRepository.h"
#include "../../Domain/Aggregates/UITreeAggregate.h"
#include "../../Domain/Services/Reactive/Signal.h"
#include "../UseCases/CreateWindowUseCase.h"
#include "../UseCases/AddWidgetUseCase.h"
#include "../DTOs/WindowDTO.h"
#include <memory>
#include <functional>

namespace MapleUI::Application::Services {

class UIApplicationService {
private:
    std::shared_ptr<Domain::Repositories::IWindowRepository> windowRepo_;
    std::unique_ptr<UseCases::CreateWindowUseCase> createWindowUseCase_;
    std::unique_ptr<UseCases::AddWidgetUseCase> addWidgetUseCase_;

public:
    explicit UIApplicationService(
        std::shared_ptr<Domain::Repositories::IWindowRepository> windowRepo
    );


    // Window operations
    DTOs::WindowDTO createWindow(const DTOs::CreateWindowRequest& request);
    void showWindow(Domain::Entities::WindowId windowId);
    void closeWindow(Domain::Entities::WindowId windowId);

    // Widget operations
    bool addWidget(const DTOs::AddWidgetRequest& request);
    bool updateWidget(Domain::Entities::WindowId windowId,
                     std::shared_ptr<Domain::Entities::Widget> widget);

    // Aggregate access (for UIFacade)
    std::shared_ptr<Domain::Aggregates::UITreeAggregate> getWindowAggregate(
        Domain::Entities::WindowId windowId);

    void saveWindowAggregate(std::shared_ptr<Domain::Aggregates::UITreeAggregate> aggregate);

    // Render request
    void requestRender(Domain::Entities::WindowId windowId);
    void requestFullRender();
};

} // namespace MapleUI::Application::Services
