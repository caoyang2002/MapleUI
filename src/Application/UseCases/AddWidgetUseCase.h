

// ============================================================================
// src/Application/UseCases/AddWidgetUseCase.h
// ============================================================================
#pragma once
#include "../../Domain/Repositories/IWindowRepository.h"
#include "../DTOs/WidgetDTO.h"
#include "../../Domain/UI/Button.h"
#include <memory>
#include "../../Domain/Entities/Widget.h"

namespace MapleUI::Application::UseCases {

class AddWidgetUseCase {
private:
    std::shared_ptr<Domain::Repositories::IWindowRepository> windowRepo_;
    uint64_t nextWidgetId_ = 1;

public:
    explicit AddWidgetUseCase(
        std::shared_ptr<Domain::Repositories::IWindowRepository> windowRepo
    ) : windowRepo_(windowRepo) {}

    bool execute(const DTOs::AddWidgetRequest& request);

    std::shared_ptr<Domain::Entities::Button> createButton(
        Domain::ValueObjects::Rectangle bounds,
        std::string title
    );

    std::shared_ptr<Domain::Entities::Label> createLabel(
        Domain::ValueObjects::Rectangle bounds,
        std::string text
    );

private:
    uint64_t generateWidgetId();
};

} // namespace MapleUI::Application::UseCases
