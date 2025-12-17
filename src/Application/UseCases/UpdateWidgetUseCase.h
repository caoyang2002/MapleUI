

// src/Application/UseCases/UpdateWidgetUseCase.h
#pragma once
#include <memory>
#include "../../Domain/Entities/WindowId.h"
#include "../../Domain/UI/Widget.h"
#include "../../Domain/Services/IWindowRepository.h"
#include "../../Domain/Services/IPlatformWindow.h"

namespace MapleUI::Application::UseCases {

class UpdateWidgetUseCase {
private:
    std::shared_ptr<Domain::Services::IWindowRepository> repository_;
    std::shared_ptr<Domain::Services::IPlatformWindow> platform_;

public:
    UpdateWidgetUseCase(
        std::shared_ptr<Domain::Services::IWindowRepository> repository,
        std::shared_ptr<Domain::Services::IPlatformWindow> platform
    ) : repository_(repository), platform_(platform) {}

    bool execute(Domain::Entities::WindowId windowId, std::shared_ptr<Domain::UI::Widget> widget);
};

} // namespace MapleUI::Application::UseCases
