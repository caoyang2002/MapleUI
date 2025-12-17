

// src/Application/UseCases/CreateWindowUseCase.cpp
#include "CreateWindowUseCase.h"

namespace MapleUI::Application::UseCases {

std::shared_ptr<Domain::Entities::Window> CreateWindowUseCase::execute(
    const std::string& title,
    const Domain::ValueObjects::Rectangle& bounds
) {
    // Create domain entity
    auto windowId = Domain::Entities::WindowId(nextId_++);
    auto window = std::make_shared<Domain::Entities::Window>(windowId, title, bounds);

    // Save to repository
    repository_->save(window);

    // Create platform window
    platform_->create(*window);

    return window;
}

} // namespace MapleUI::Application::UseCases
