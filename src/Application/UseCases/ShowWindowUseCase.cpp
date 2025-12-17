

// src/Application/UseCases/ShowWindowUseCase.cpp
#include "ShowWindowUseCase.h"

namespace MapleUI::Application::UseCases {

bool ShowWindowUseCase::execute(Domain::Entities::WindowId windowId) {
    auto windowOpt = repository_->findById(windowId);
    if (!windowOpt) {
        return false;
    }

    auto window = *windowOpt;
    window->show();
    repository_->save(window);

    platform_->show(windowId);

    return true;
}

} // namespace MapleUI::Application::UseCases
