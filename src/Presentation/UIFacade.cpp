// ============================================================================
// src/Presentation/UIFacade.cpp
// ============================================================================
#include "UIFacade.h"
#include <iostream>

namespace UILib::Presentation {

UIFacade::UIFacade()
    : platform_(Infrastructure::PlatformFactory::create())
    , repository_(std::make_shared<Infrastructure::WindowRepository>())
    , m_running(false)
    , m_default_shortcuts_enabled(true)
{
    std::cout << "[UIFacade] Initializing..." << std::endl;

    create_window_use_case_ = std::make_unique<Application::CreateWindowUseCase>(
        platform_, repository_
    );
    show_window_use_case_ = std::make_unique<Application::ShowWindowUseCase>(
        platform_, repository_
    );
    close_window_use_case_ = std::make_unique<Application::CloseWindowUseCase>(
        platform_, repository_
    );
    resize_window_use_case_ = std::make_unique<Application::ResizeWindowUseCase>(
        platform_, repository_
    );

    // 创建键盘动作处理器
    m_key_handler = std::make_unique<Application::Services::KeyActionHandler>();

    // ⭐ 关键：设置键盘回调给平台层
    platform_->set_key_callback([this](const Domain::Events::KeyPressedEvent& event) {
        this->process_keyboard_event(event);
    });

    // 设置默认快捷键
    if (m_default_shortcuts_enabled) {
        setup_default_shortcuts();
    }

    std::cout << "[UIFacade] Initialized successfully" << std::endl;
}

Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
UIFacade::create_window(const Application::WindowDTO& dto) {
    std::cout << "[UIFacade] create_window called" << std::endl;
    auto result = create_window_use_case_->execute(dto);
    std::cout << "[UIFacade] create_window result: "
              << (result.has_value() ? "success" : "failed") << std::endl;
    return result;
}

Domain::Expected<std::shared_ptr<Domain::Window>, std::string>
UIFacade::create_and_show_window(const Application::WindowDTO& dto) {
    std::cout << "[UIFacade] create_and_show_window called" << std::endl;

    auto result = create_window(dto);
    if (!result) {
        std::cerr << "[UIFacade] Failed to create window: " << result.error() << std::endl;
        return result;
    }

    std::cout << "[UIFacade] Window created, now showing..." << std::endl;
    auto window = result.value();

    std::cout << "[UIFacade] Calling show_window with ID: " << window->id().value() << std::endl;
    auto show_result = show_window(window->id());

    if (!show_result) {
        std::cerr << "[UIFacade] Failed to show window: " << show_result.error() << std::endl;
        close_window(window->id());
        std::string error = show_result.error();
        return Domain::unexpected<std::shared_ptr<Domain::Window>, std::string>(
            std::move(error)
        );
    }

    // 将窗口添加到列表
    m_windows.push_back(window);

    std::cout << "[UIFacade] Window shown successfully" << std::endl;
    return window;
}

Domain::Expected<void, std::string>
UIFacade::show_window(const Domain::Entities::WindowId& id) {
    std::cout << "[UIFacade] show_window called for ID: " << id.value() << std::endl;
    auto result = show_window_use_case_->execute(id);
    std::cout << "[UIFacade] show_window result: "
              << (result.has_value() ? "success" : "failed") << std::endl;
    if (!result) {
        std::cerr << "[UIFacade] show_window error: " << result.error() << std::endl;
    }
    return result;
}

Domain::Expected<void, std::string>
UIFacade::close_window(const Domain::Entities::WindowId& id) {
    std::cout << "[UIFacade] close_window called for ID: " << id.value() << std::endl;

    auto result = close_window_use_case_->execute(id);

    // 从列表中移除
    if (result) {
        m_windows.erase(
            std::remove_if(m_windows.begin(), m_windows.end(),
                [&id](const std::shared_ptr<Domain::Window>& w) {
                    return w->id() == id;
                }),
            m_windows.end()
        );
    }

    return result;
}

Domain::Expected<void, std::string>
UIFacade::resize_window(const Domain::Entities::WindowId& id, int width, int height) {
    std::cout << "[UIFacade] resize_window called for ID: " << id.value() << std::endl;
    try {
        return resize_window_use_case_->execute(
            id, Domain::WindowSize{width, height}
        );
    } catch (const std::exception& e) {
        std::cerr << "[UIFacade] resize_window exception: " << e.what() << std::endl;
        std::string error = std::string("Resize failed: ") + e.what();
        return Domain::unexpected_void<std::string>(std::move(error));
    }
}

std::vector<std::shared_ptr<Domain::Window>>
UIFacade::all_windows() {
    return m_windows;  // 返回我们维护的列表
}

void UIFacade::run() {
    std::cout << "[UIFacade] Starting event loop" << std::endl;
    m_running = true;
    platform_->run_event_loop();
    std::cout << "[UIFacade] Event loop ended" << std::endl;
}

bool UIFacade::process_events() {
    return platform_->process_events();
}

WindowBuilder UIFacade::builder() {
    return WindowBuilder{};
}

// ========== 键盘交互功能 ==========

void UIFacade::register_shortcut(
    Domain::Events::Key key,
    Domain::Events::KeyModifier modifiers,
    std::function<void()> action
) {
    m_key_handler->register_action(
        key,
        modifiers,
        [action](const Domain::Events::KeyPressedEvent&) {
            action();
        }
    );
}

void UIFacade::register_shortcut(
    Domain::Events::Key key,
    std::function<void()> action
) {
    register_shortcut(key, Domain::Events::KeyModifier::None, std::move(action));
}

void UIFacade::register_window_key_handler(
    const Domain::Entities::WindowId& window_id,
    Domain::Events::Key key,
    std::function<void()> action
) {
    m_key_handler->register_action(
        key,
        [window_id, action](const Domain::Events::KeyPressedEvent& event) {
            if (event.window_id == window_id) {
                action();
            }
        }
    );
}

void UIFacade::unregister_shortcut(
    Domain::Events::Key key,
    Domain::Events::KeyModifier modifiers
) {
    m_key_handler->unregister_action(key, modifiers);
}

std::vector<std::string> UIFacade::get_registered_shortcuts() const {
    std::vector<std::string> shortcuts;
    for (const auto& [combo, desc] : m_key_handler->get_registered_keys()) {
        shortcuts.push_back(desc);
    }
    return shortcuts;
}

void UIFacade::enable_default_shortcuts(bool enable) {
    m_default_shortcuts_enabled = enable;

    if (enable) {
        setup_default_shortcuts();
    } else {
        m_key_handler->clear_actions();
    }
}

void UIFacade::setup_default_shortcuts() {
    register_shortcut(Domain::Events::Key::Escape, [this]() {
        if (!m_windows.empty()) {
            auto window = m_windows.back();
            close_window(window->id());
        }
    });

    register_shortcut(
        Domain::Events::Key::Q,
        Domain::Events::KeyModifier::Control,
        [this]() {
            stop();
        }
    );
}

void UIFacade::process_keyboard_event(const Domain::Events::KeyPressedEvent& event) {
    m_key_handler->handle_key_press(event);
}

void UIFacade::stop() {
    m_running = false;
    // TODO: 需要实现真正的停止机制
}

} // namespace UILib::Presentation
