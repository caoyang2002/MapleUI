

// ============================================================================
// src/Application/UseCases/AddWidgetUseCase.cpp
// ============================================================================
#include "AddWidgetUseCase.h"
#include "../../Domain/Entities/Widget.h"

namespace MapleUI::Application::UseCases {

bool AddWidgetUseCase::execute(const DTOs::AddWidgetRequest& request) {
    auto aggregate = windowRepo_->findById(request.windowId);
    if (!aggregate) {
        return false;
    }

    // TODO: Create widget from DTO

    windowRepo_->save(aggregate);
    return true;
}

std::shared_ptr<Domain::Entities::Button> AddWidgetUseCase::createButton(
    Domain::ValueObjects::Rectangle bounds,
    std::string title
) {
    auto widgetId = Domain::Entities::WidgetId(generateWidgetId());
    return std::make_shared<Domain::Entities::Button>(
        widgetId, bounds, std::move(title)
    );
}

std::shared_ptr<Domain::Entities::Label> AddWidgetUseCase::createLabel(
    Domain::ValueObjects::Rectangle bounds,
    std::string text
) {
    auto widgetId = Domain::Entities::WidgetId(generateWidgetId());
    return std::make_shared<Domain::Entities::Label>(
        widgetId, bounds, std::move(text)
    );
}

uint64_t AddWidgetUseCase::generateWidgetId() {
    return nextWidgetId_++;
}

} // namespace MapleUI::Application::UseCases
