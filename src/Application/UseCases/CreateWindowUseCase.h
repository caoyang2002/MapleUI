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
#include <string>

namespace UILib::Application {

/**
 * @brief 创建窗口用例
 *
 * DDD Application Layer 用例
 * 职责：
 * 1. 编排领域对象创建
 * 2. 协调基础设施服务
 * 3. 注入必要的依赖（如渲染服务）
 */
class CreateWindowUseCase {
private:
    std::shared_ptr<Infrastructure::IWindowPlatform> platform_;
    std::shared_ptr<Infrastructure::IWindowRepository> repository_;

public:
    CreateWindowUseCase(
        std::shared_ptr<Infrastructure::IWindowPlatform> platform,
        std::shared_ptr<Infrastructure::IWindowRepository> repository
    );

    /**
     * @brief 执行创建窗口用例
     *
     * 流程：
     * 1. 创建 Domain::Window（领域对象）
     * 2. 创建平台窗口句柄
     * 3. 注入渲染服务到窗口
     * 4. 添加到仓储
     */
    Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
    execute(const WindowDTO& dto);
};

} // namespace UILib::Application
