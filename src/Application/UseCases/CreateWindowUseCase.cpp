// ============================================================================
// src/Application/UseCases/CreateWindowUseCase.cpp
// 修改版：使用原生渲染服务
// ============================================================================
#include "CreateWindowUseCase.h"
#include <iostream>

// 平台特定头文件
#ifdef __APPLE__
    #include "../../Infrastructure/Platform/MacOSImpl.h"
    #include "../../Infrastructure/Services/MacOSNativeRenderService.h"
#endif

namespace UILib::Application {

CreateWindowUseCase::CreateWindowUseCase(
    std::shared_ptr<Infrastructure::IWindowPlatform> platform,
    std::shared_ptr<Infrastructure::IWindowRepository> repository)
    : platform_(std::move(platform))
    , repository_(std::move(repository))
{
    std::cout << "[CreateWindowUseCase] Initialized" << std::endl;
}

Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
CreateWindowUseCase::execute(const WindowDTO& dto) {
    std::cout << "[CreateWindowUseCase] Executing..." << std::endl;

    try {
        // 1. 创建领域窗口
        std::cout << "[CreateWindowUseCase] Creating domain window..." << std::endl;
        auto window = std::make_shared<Domain::Window>(
            Domain::WindowTitle{dto.title},
            Domain::WindowSize{dto.width, dto.height},
            Domain::WindowPosition{
                dto.x.value_or(100),
                dto.y.value_or(100)
            }
        );

        // 2. 创建平台窗口
        std::cout << "[CreateWindowUseCase] Creating platform window..." << std::endl;
        auto platform_result = platform_->create_window(*window);
        if (!platform_result) {
            std::cerr << "[CreateWindowUseCase] Platform creation failed: "
                     << platform_result.error().message << std::endl;
            return Domain::unexpected<std::shared_ptr<Domain::Window>, std::string>(
                "Platform error: " + platform_result.error().message
            );
        }

        auto platform_handle = std::move(platform_result.value());

        // ========== 注入原生渲染服务 ==========
        std::cout << "[CreateWindowUseCase] Setting up native render service..." << std::endl;

#ifdef __APPLE__
        auto* macos_handle = dynamic_cast<Infrastructure::MacOSWindowHandle*>(
            platform_handle.get()
        );

        if (macos_handle && macos_handle->window) {
            std::cout << "[CreateWindowUseCase] Creating macOS native render service..." << std::endl;

            // 创建原生渲染服务
            auto render_service = std::make_shared<Infrastructure::MacOSNativeRenderService>(
                macos_handle->window
            );

            // 注入到Window
            window->set_render_service(render_service);

            std::cout << "[CreateWindowUseCase] Native render service injected!" << std::endl;
        } else {
            std::cerr << "[CreateWindowUseCase] Warning: Failed to get macOS window handle" << std::endl;
        }
#elif defined(_WIN32)
        // TODO: Windows原生渲染服务
        std::cout << "[CreateWindowUseCase] Windows native render not implemented yet" << std::endl;
#elif defined(__linux__)
        // TODO: Linux原生渲染服务
        std::cout << "[CreateWindowUseCase] Linux native render not implemented yet" << std::endl;
#endif

        // 3. 添加到仓储
        std::cout << "[CreateWindowUseCase] Adding to repository..." << std::endl;
        repository_->add(window, std::move(platform_handle));

        std::cout << "[CreateWindowUseCase] Success!" << std::endl;
        return window;

    } catch (const std::exception& e) {
        std::cerr << "[CreateWindowUseCase] Exception: " << e.what() << std::endl;
        return Domain::unexpected<std::shared_ptr<Domain::Window>, std::string>(
            std::string("Failed to create window: ") + e.what()
        );
    }
}

} // namespace UILib::Application
