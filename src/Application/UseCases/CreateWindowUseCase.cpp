

// ============================================================================
// src/Application/UseCases/CreateWindowUseCase.cpp
// ============================================================================
#include "CreateWindowUseCase.h"
#include "../../Domain/Entities/Window.h"

namespace MapleUI::Application::UseCases {

DTOs::WindowDTO CreateWindowUseCase::execute(const DTOs::CreateWindowRequest& request) {
    auto windowId = Domain::Entities::WindowId(generateId());
    auto window = std::make_shared<Domain::Entities::Window>(
        windowId,
        request.title,
        Domain::ValueObjects::Rectangle(
            request.x, request.y,
            request.width, request.height
        )
    );

    if (request.properties) {
        window->setProperties(*request.properties);
    }

    if (request.style) {
        window->setStyle(*request.style);
    }

    auto aggregate = std::make_shared<Domain::Aggregates::UITreeAggregate>(window);

    windowRepo_->save(aggregate);

    return DTOs::WindowDTO::fromEntity(window);
}

uint64_t CreateWindowUseCase::generateId() {
    return nextId_++;
}

} // namespace MapleUI::Application::UseCases
