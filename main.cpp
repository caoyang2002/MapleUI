// ============================================================================
// main.cpp - DDD 架构使用示例
// ============================================================================
#include "src/Domain/UI/Label.h"
#include "src/Domain/UI/TextInput.h"
#include "src/Presentation/UIFacade.h"
#include "src/Domain/Events/KeyboardEvent.h"
#include "src/Domain/UI/Button.h"
#include <iostream>
#include "logger/include.h"

#ifdef _WIN32
#include <windows.h>
void setup_console() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
#else
void setup_console() {}
#endif

using namespace UILib;
using namespace UILib::Domain::Events;

int main() {
    setup_console();

    try {
            LOG_I("=== DDD Architecture Demo ===");

            // ========== 应用层：通过 Facade 创建窗口 ==========
            Presentation::UIFacade ui;

            auto main_window_result = ui.create_and_show_window(
                Presentation::UIFacade::builder()
                    .with_title("Login Form - DDD Architecture")
                    .with_size(800, 600)
                    .at_position(100, 100)
                    .build()
            );

            if (!main_window_result) {
                LOG_E("Failed to create window:", main_window_result.error());
                return 1;
            }

            auto main_window = main_window_result.value();
            LOG_S("Window created! ID:", main_window->id().value());

            // ========== 重要：检查渲染服务是否已注入 ==========
            auto canvas = main_window->canvas();
            if (!canvas->render_service()) {
                LOG_E("❌ Canvas render service not set!");
                return 1;
            } else {
                LOG_S("✅ Canvas render service OK!");
            }

            // ========== 表示层：构建 UI 组件树 ==========

            // 创建标题
            auto title = std::make_shared<Domain::UI::Label>("Login Form");
            title->set_position(20, 20);
            title->set_foreground_color(Domain::UI::Color::Blue());
            title->set_font_size(24);

            // 创建用户名输入框
            auto username = std::make_shared<Domain::UI::TextInput>("Username");
            username->set_position(20, 60);
            username->set_size(280, 30);

            // 创建密码输入框
            auto password = std::make_shared<Domain::UI::TextInput>("Password");
            password->set_position(20, 100);
            password->set_size(280, 30);

            // 创建提交按钮
            auto submit_btn = std::make_shared<Domain::UI::Button>("Submit");
            submit_btn->set_position(20, 140);
            submit_btn->set_size(280, 40);
            submit_btn->set_on_click([username, password]() {
                std::cout << "\n=== Login Attempt ===" << std::endl;
                std::cout << "Username: " << username->text() << std::endl;
                std::cout << "Password: " << password->text() << std::endl;
            });

            // 创建取消按钮
            auto cancel_btn = std::make_shared<Domain::UI::Button>("Cancel");
            cancel_btn->set_position(20, 190);
            cancel_btn->set_size(280, 40);
            cancel_btn->set_on_click([username, password]() {
                username->set_text("");
                password->set_text("");
                std::cout << "Form cleared" << std::endl;
            });

            // ========== 通过 Canvas 聚合根添加组件 ==========
            LOG_I("Adding widgets to canvas...");
            canvas->add_widget(title);
            canvas->add_widget(username);
            canvas->add_widget(password);
            canvas->add_widget(submit_btn);
            canvas->add_widget(cancel_btn);

            // ========== 验证组件是否获得了渲染服务 ==========
            LOG_I("Checking widget render services...");
            if (title->render_service()) {
                LOG_S("✅ Title has render service");
            } else {
                LOG_E("❌ Title missing render service");
            }

            if (submit_btn->render_service()) {
                LOG_S("✅ Submit button has render service");
            } else {
                LOG_E("❌ Submit button missing render service");
            }

            // ========== 立即渲染一次 ==========
            LOG_I("Performing initial render...");
            main_window->render();

            // ========== 设置快捷键 ==========
            ui.register_shortcut(Key::F1, []() {
                std::cout << "\n=== Keyboard Shortcuts ===" << std::endl;
                std::cout << "F1         - Show this help" << std::endl;
                std::cout << "Ctrl+N     - New window" << std::endl;
                std::cout << "Ctrl+Q     - Quit application" << std::endl;
                std::cout << "Tab        - Switch between fields" << std::endl;
                std::cout << "Enter      - Submit form" << std::endl;
            });

            ui.register_shortcut(Key::Enter, [submit_btn]() {
                std::cout << "Enter pressed - triggering submit" << std::endl;
                submit_btn->handle_mouse_press(25, 145);
                submit_btn->handle_mouse_release(25, 145);
            });

            // ========== 订阅领域事件 ==========
            main_window->subscribe_event<Domain::Events::WindowResizedEvent>(
                [main_window](const auto& event) {
                    LOG_I("Window resized:",
                          event.new_size.width(), "x", event.new_size.height());
                    // 重新渲染
                    main_window->render();
                }
            );

            std::cout << "\n=== Application Started ===" << std::endl;
            std::cout << "Press F1 for help" << std::endl;
            std::cout << "Press Ctrl+Q to exit\n" << std::endl;

            // ========== 运行事件循环 ==========
            ui.run();

            LOG_S("Program exited cleanly");

        } catch (const std::exception& e) {
            LOG_E("Error:", e.what());
            return 1;
        }

        return 0;
    }
