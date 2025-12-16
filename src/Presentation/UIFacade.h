// ============================================================================
// src/Presentation/UIFacade.h
// ============================================================================
#pragma once

#include "../Domain/Entities/Window.h"
#include "../Domain/Entities/WindowId.h"
#include "../Domain/Common/Expected.h"
#include "../Domain/Events/KeyboardEvent.h"
#include "../Infrastructure/Platform/IWindowPlatform.h"
#include "../Infrastructure/Repositories/IWindowRepository.h"
#include "../Application/UseCases/CreateWindowUseCase.h"
#include "../Application/UseCases/ShowWindowUseCase.h"
#include "../Application/UseCases/CloseWindowUseCase.h"
#include "../Application/UseCases/ResizeWindowUseCase.h"
#include "../Application/Services/KeyActionHandler.h"
#include "../Domain/UI/Widget.h"
#include "WindowBuilder.h"
#include <memory>
#include <vector>
#include <functional>

namespace UILib::Presentation {

class UIFacade {
private:
    std::shared_ptr<Infrastructure::IWindowPlatform> platform_;
    std::shared_ptr<Infrastructure::IWindowRepository> repository_;

    std::unique_ptr<Application::CreateWindowUseCase> create_window_use_case_;
    std::unique_ptr<Application::ShowWindowUseCase> show_window_use_case_;
    std::unique_ptr<Application::CloseWindowUseCase> close_window_use_case_;
    std::unique_ptr<Application::ResizeWindowUseCase> resize_window_use_case_;

    // 键盘相关
    std::unique_ptr<Application::Services::KeyActionHandler> m_key_handler;
    std::vector<std::shared_ptr<Domain::Window>> m_windows;
    bool m_running{false};
    bool m_default_shortcuts_enabled{true};

    void setup_default_shortcuts();
    void process_keyboard_event(const Domain::Events::KeyPressedEvent& event);

public:
    UIFacade();

    /**
     * @brief 创建窗口
     */
    Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
    create_window(const Application::WindowDTO& dto);

    Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
    create_and_show_window(const Application::WindowDTO& dto);

    Domain::Expected<void, std::string>
    show_window(const Domain::Entities::WindowId& id);

    Domain::Expected<void, std::string>
    close_window(const Domain::Entities::WindowId& id);

    Domain::Expected<void, std::string>
    resize_window(const Domain::Entities::WindowId& id, int width, int height);

    std::vector<std::shared_ptr<Domain::Window>> all_windows();

    bool process_events();

    static WindowBuilder builder();

    // ========== 键盘交互 ==========

    /**
     * @brief 注册全局快捷键
     * @param key 按键
     * @param modifiers 修饰键
     * @param action 动作回调
     */
    void register_shortcut(
        Domain::Events::Key key,
        Domain::Events::KeyModifier modifiers,
        std::function<void()> action
    );

    /**
     * @brief 注册简单快捷键（无修饰键）
     */
    void register_shortcut(
        Domain::Events::Key key,
        std::function<void()> action
    );

    /**
     * @brief 为特定窗口注册按键处理
     */
    void register_window_key_handler(
        const Domain::Entities::WindowId& window_id,
        Domain::Events::Key key,
        std::function<void()> action
    );

    /**
     * @brief 移除快捷键
     */
    void unregister_shortcut(
        Domain::Events::Key key,
        Domain::Events::KeyModifier modifiers
    );

    /**
     * @brief 获取所有已注册的快捷键（用于显示帮助）
     */
    std::vector<std::string> get_registered_shortcuts() const;

    /**
     * @brief 设置是否启用默认快捷键
     */
    void enable_default_shortcuts(bool enable);


    // ========== 事件循环 ==========

    /**
     * @brief 运行主事件循环
     */
    void run();

    /**
     * @brief 停止事件循环
     */
    void stop();
};

} // namespace UILib::Presentation
