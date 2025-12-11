// ============================================================================
// src/Application/UseCases/CreateWindowUseCase.h
// ============================================================================
#pragma once
#include "../../Domain/Entities/Window.h"
#include "../../Domain/Common/Expected.h"
#include "../../Infrastructure/Platform/IWindowPlatform.h"
#include "../../Infrastructure/Repositories/IWindowRepository.h"
#include "../DTOs/WindowDTO.h"
#include <memory>

namespace UILib::Application {

class CreateWindowUseCase {
private:
    std::shared_ptr<Infrastructure::IWindowPlatform> platform_;
    std::shared_ptr<Infrastructure::IWindowRepository> repository_;

public:
    CreateWindowUseCase(
        std::shared_ptr<Infrastructure::IWindowPlatform> platform,
        std::shared_ptr<Infrastructure::IWindowRepository> repository);

    Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
    execute(const WindowDTO& dto);
};

} // namespace UILib::Application
