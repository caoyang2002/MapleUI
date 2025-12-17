

// src/Application/UseCases/ShowWindowUseCase.h
#pragma once
#include <memory>
#include "../../Domain/Entities/WindowId.h"
#include "../../Domain/Services/IWindowRepository.h"
#include "../../Domain/Services/IPlatformWindow.h"

namespace MapleUI::Application::UseCases {

class ShowWindowUseCase {
private:
    std::shared_ptr<Domain::Services::IWindowRepository> repository_;
    std::shared_ptr<Domain::Services::IPlatformWindow> platform_;

public:
    ShowWindowUseCase(
        std::shared_ptr<Domain::Services::IWindowRepository> repository,
        std::shared_ptr<Domain::Services::IPlatformWindow> platform
    ) : repository_(repository), platform_(platform) {}

    bool execute(Domain::Entities::WindowId windowId);
};

} // namespace MapleUI::Application::UseCases
