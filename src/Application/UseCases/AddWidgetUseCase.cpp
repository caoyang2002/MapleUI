

// src/Application/UseCases/AddWidgetUseCase.cpp
#include "AddWidgetUseCase.h"

namespace MapleUI::Application::UseCases {

bool AddWidgetUseCase::execute(
    Domain::Entities::WindowId windowId,
    std::shared_ptr<Domain::UI::Widget> widget
) {
    auto windowOpt = repository_->findById(windowId);
    if (!windowOpt) {
        return false;
    }

    auto window = *windowOpt;
    window->addWidget(widget);
    repository_->save(window);

    platform_->addWidget(windowId, widget);

    return true;
}

} // namespace MapleUI::Application::UseCases
