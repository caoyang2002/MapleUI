

// src/Application/UseCases/UpdateWidgetUseCase.cpp
#include "UpdateWidgetUseCase.h"

namespace MapleUI::Application::UseCases {

bool UpdateWidgetUseCase::execute(
    Domain::Entities::WindowId windowId,
    std::shared_ptr<Domain::UI::Widget> widget
) {
    auto windowOpt = repository_->findById(windowId);
    if (!windowOpt) {
        return false;
    }

    platform_->updateWidget(windowId, widget);

    return true;
}

} // namespace MapleUI::Application::UseCases
