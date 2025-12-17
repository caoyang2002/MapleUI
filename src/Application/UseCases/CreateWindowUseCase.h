// src/Application/UseCases/CreateWindowUseCase.h
#pragma once
#include <memory>
#include <string>
#include "../../Domain/Entities/Window.h"
#include "../../Domain/Services/IWindowRepository.h"
#include "../../Domain/Services/IPlatformWindow.h"
#include "../../Domain/ValueObjects/Rectangle.h"

namespace MapleUI::Application::UseCases {

class CreateWindowUseCase {
private:
    std::shared_ptr<Domain::Services::IWindowRepository> repository_;
    std::shared_ptr<Domain::Services::IPlatformWindow> platform_;
    uint64_t nextId_;

public:
    CreateWindowUseCase(
        std::shared_ptr<Domain::Services::IWindowRepository> repository,
        std::shared_ptr<Domain::Services::IPlatformWindow> platform
    ) : repository_(repository), platform_(platform), nextId_(1) {}

    std::shared_ptr<Domain::Entities::Window> execute(
        const std::string& title,
        const Domain::ValueObjects::Rectangle& bounds
    );
};

} // namespace MapleUI::Application::UseCases
