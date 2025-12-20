

// ============================================================================
// src/Application/UseCases/CreateWindowUseCase.h
// ============================================================================
#pragma once
#include "../../Domain/Repositories/IWindowRepository.h"
#include "../../Domain/Aggregates/UITreeAggregate.h"
#include "../DTOs/WindowDTO.h"
#include <memory>

namespace MapleUI::Application::UseCases {

class CreateWindowUseCase {
private:
    std::shared_ptr<Domain::Repositories::IWindowRepository> windowRepo_;
    uint64_t nextId_ = 1;

public:
    explicit CreateWindowUseCase(
        std::shared_ptr<Domain::Repositories::IWindowRepository> windowRepo
    ) : windowRepo_(windowRepo) {}

    DTOs::WindowDTO execute(const DTOs::CreateWindowRequest& request);

private:
    uint64_t generateId();
};

} // namespace MapleUI::Application::UseCases
