

// ============================================================================
// src/Application/UseCases/ShowWindowUseCase.h
// ============================================================================
#pragma once
#include "../../Domain/Entities/Window.h"
#include "../../Domain/Entities/WindowId.h"
#include "../../Domain/Common/Expected.h"
#include "../../Domain/Services/WindowService.h"
#include "../../Infrastructure/Platform/IWindowPlatform.h"
#include "../../Infrastructure/Repositories/IWindowRepository.h"
#include <memory>

namespace UILib::Application {

class ShowWindowUseCase {
private:
    std::shared_ptr<Infrastructure::IWindowPlatform> platform_;
    std::shared_ptr<Infrastructure::IWindowRepository> repository_;

public:
    ShowWindowUseCase(
        std::shared_ptr<Infrastructure::IWindowPlatform> platform,
        std::shared_ptr<Infrastructure::IWindowRepository> repository);

    Domain::Expected<void, std::string>
    execute(const Domain::Entities::WindowId& window_id);
};

} // namespace UILib::Application
