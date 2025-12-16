// ============================================================================
// main.cpp - 键盘交互示例（修复线程问题）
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

// 显示帮助信息
void print_help() {
    std::cout << "\n=== 键盘快捷键帮助 ===" << std::endl;
    std::cout << "Escape       - 关闭当前窗口" << std::endl;
    std::cout << "Ctrl+Q       - 退出程序" << std::endl;
    std::cout << "Ctrl+N       - 创建新窗口" << std::endl;
    std::cout << "Ctrl+W       - 关闭当前窗口" << std::endl;
    std::cout << "Ctrl+R       - 调整窗口大小" << std::endl;
    std::cout << "F1           - 显示帮助" << std::endl;
    std::cout << "Space        - 打印窗口信息" << std::endl;
    std::cout << "Arrow Keys   - 移动窗口（演示）" << std::endl;
    std::cout << "========================\n" << std::endl;
}

int main() {
    setup_console();

    try {
        LOG_I("=== DDD Architecture with Keyboard Interaction ===");

        // 创建 UI 门面
        Presentation::UIFacade ui;
        LOG_D("UI Facade created");

        print_help();

        // 创建主窗口
        std::cout << "Creating main window..." << std::endl;
        auto main_window_result = ui.create_and_show_window(
            Presentation::UIFacade::builder()
                .with_title("Interactive Demo - Press F1 for Help")
                .with_size(800, 600)
                .at_position(100, 100)
                .build()
        );

        if (!main_window_result) {
            LOG_E("Failed to create main window:", main_window_result.error());
            return 1;
        }

        auto main_window = main_window_result.value();
        LOG_S("Main window created! ID:", main_window->id().value());

        // ========== 注册全局快捷键 ==========

        // F1 - 显示帮助
        ui.register_shortcut(Key::F1, []() {
            print_help();
        });

        // Ctrl+N - 创建新窗口
        // 注意：这里直接在主线程中创建窗口
        ui.register_shortcut(
            Key::N,
            KeyModifier::Control,
            [&ui]() {
                static int window_count = 1;
                LOG_I("Creating new window...");

                auto result = ui.create_and_show_window(
                    Presentation::UIFacade::builder()
                        .with_title("New Window " + std::to_string(++window_count))
                        .with_size(600, 400)
                        .at_position(150 + window_count * 30, 150 + window_count * 30)
                        .build()
                );

                if (result) {
                    LOG_S("New window created! ID:", result.value()->id().value());
                } else {
                    LOG_E("Failed to create window:", result.error());
                }
            }
        );

        // Ctrl+Q - 退出程序
        ui.register_shortcut(
            Key::Q,
            KeyModifier::Control,
            [&ui]() {
                LOG_I("Exiting program...");
                ui.stop();
            }
        );

        // Space - 打印窗口信息
        ui.register_shortcut(Key::Space, [&ui]() {
            std::cout << "\n=== Current Windows ===" << std::endl;
            auto windows = ui.all_windows();
            if (windows.empty()) {
                std::cout << "  No windows" << std::endl;
            } else {
                for (const auto& window : windows) {
                    std::cout << "  Window ID: " << window->id().value()
                             << " | Title: " << window->title().value()
                             << " | Size: " << window->size().width() << "x" << window->size().height()
                             << " | Visible: " << (window->is_visible() ? "Yes" : "No")
                             << std::endl;
                }
            }
            std::cout << "======================\n" << std::endl;
        });

        // Ctrl+R - 调整主窗口大小
        ui.register_shortcut(
            Key::R,
            KeyModifier::Control,
            [&ui, main_window]() {
                static bool enlarged = false;
                enlarged = !enlarged;

                auto new_size = enlarged ?
                    std::make_pair(1000, 800) :
                    std::make_pair(800, 600);

                LOG_I("Resizing window to", new_size.first, "x", new_size.second);
                auto result = ui.resize_window(
                    main_window->id(),
                    new_size.first,
                    new_size.second
                );

                if (result) {
                    LOG_S("Window resized successfully");
                } else {
                    LOG_E("Resize failed:", result.error());
                }
            }
        );

        // 方向键 - 移动窗口（演示 - 未实现）
        ui.register_shortcut(Key::Up, []() {
            LOG_D("Move window up (not implemented yet)");
        });

        ui.register_shortcut(Key::Down, []() {
            LOG_D("Move window down (not implemented yet)");
        });

        ui.register_shortcut(Key::Left, []() {
            LOG_D("Move window left (not implemented yet)");
        });

        ui.register_shortcut(Key::Right, []() {
            LOG_D("Move window right (not implemented yet)");
        });



        // ========== 订阅窗口事件 ==========

        main_window->subscribe_event<Domain::Events::WindowClosedEvent>(
            [](const auto& event) {
                LOG_I("Window", event.window_id.value(), "closed");
            }
        );

        main_window->subscribe_event<Domain::Events::WindowResizedEvent>(
            [](const auto& event) {
                LOG_I("Window", event.window_id.value(),
                     "resized to", event.new_size.width(), "x", event.new_size.height());
            }
        );

        // ===========
        // // 创建按钮
        auto button = std::make_shared<UILib::Domain::UI::Button>("Click Me!");
        button->set_position(10, 10);
        button->set_size(120, 40);

        // 设置样式
        button->set_background_color(UILib::Domain::UI::Color::Blue());
        button->set_foreground_color(UILib::Domain::UI::Color::White());

        // 设置点击回调
        button->set_on_click([]() {
            std::cout << "用户自定义的点击处理" << std::endl;
        });

        // ==========
        // 创建输入框
        auto input = std::make_shared<UILib::Domain::UI::TextInput>("Placeholder text...");
        input->set_position(10, 60);
        input->set_size(200, 30);

        // 监听文本变化
        input->on_text_changed([](const std::string& text) {
            std::cout << "Text: " << text << std::endl;
        });

        // 监听回车键
        input->on_enter_pressed([](const std::string& text) {
            std::cout << "Submit: " << text << std::endl;
        });

        // ==========
        auto label = std::make_shared<UILib::Domain::UI::Label>("Welcome!");
        label->set_position(10, 100);
        label->set_foreground_color(UILib::Domain::UI::Color::Blue());
        label->set_alignment(UILib::Domain::UI::TextAlignment::Center);

        // ========== 运行事件循环 ==========

        std::cout << "\nEntering event loop..." << std::endl;
        std::cout << "Press F1 for help" << std::endl;
        std::cout << "Press Ctrl+N to create a new window" << std::endl;
        std::cout << "Press Ctrl+Q to exit\n" << std::endl;

        ui.run();

        LOG_S("Program exited cleanly");
    }
    catch (const std::exception& e) {
        LOG_E("Error:", e.what());
        return 1;
    }

    return 0;
}
