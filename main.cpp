// ============================================================================
// main.cpp
// ============================================================================
#include "src/Presentation/UIFacade.h"
#include <iostream>
#include <thread>
#include <chrono>
#include "logger/include.h"
#ifdef _WIN32
#include <windows.h>
// 设置Windows控制台为UTF-8编码
void setup_console()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
#else
void setup_console()
{
    // Linux/macOS 不需要特殊设置
}
#endif

using namespace UILib;

int main()
{
    // 设置控制台编码
    setup_console();

    try
    {
        // 创建UI门面
        Presentation::UIFacade ui;
        LOG_DEBUG("UI Facade created");
        std::cout << "=== DDD Architecture  ===" << std::endl;
        std::cout << "Using C++20 features: concepts, constexpr, expected, three-way comparison" << std::endl;
        std::cout << std::endl;

        // 示例1: 使用构建器模式创建窗口
        std::cout << "Creating Window 1..." << std::endl;
        auto window1_result = ui.create_and_show_window(
            Presentation::UIFacade::builder()
                .with_title("DDD Architecture Demo Window")
                .with_size(800, 600)
                .at_position(100, 100)
                .build());

        if (!window1_result)
        {
            std::cerr << "Failed to create Window 1: " << window1_result.error() << std::endl;
            return 1;
        }

        auto window1 = window1_result.value();
        std::cout << "Window 1 created successfully! ID: " << window1->id().value() << std::endl;

        // 示例2: 创建第二个窗口
        std::cout << "Creating Window 2..." << std::endl;
        auto window2_result = ui.create_and_show_window(
            Presentation::UIFacade::builder()
                .with_title("Second Window")
                .with_size(600, 400)
                .at_position(200, 200)
                .build());

        if (window2_result)
        {
            auto window2 = window2_result.value();
            std::cout << "Window 2 created successfully! ID: " << window2->id().value() << std::endl;

            // 订阅窗口事件
            window2->subscribe_event<Domain::Events::WindowResizedEvent>(
                [](const auto &event)
                {
                    std::cout << "Window " << event.window_id.value() << " resized: "
                              << event.new_size.width() << "x" << event.new_size.height()
                              << std::endl;
                });
        }

        // 示例3: 演示窗口操作
        std::cout << std::endl
                  << "Resizing Window 1 in 3 seconds..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));

        auto resize_result = ui.resize_window(window1->id(), 1000, 700);
        if (resize_result)
        {
            std::cout << "Window 1 resized" << std::endl;
        }
        else
        {
            std::cerr << "Resize failed: " << resize_result.error() << std::endl;
        }

        // 打印所有窗口
        std::cout << std::endl
                  << "Current windows:" << std::endl;
        for (const auto &window : ui.all_windows())
        {
            std::cout << "  - ID: " << window->id().value()
                      << ", Title: " << window->title().value()
                      << ", Size: " << window->size().width() << "x" << window->size().height()
                      << ", State: " << (window->is_visible() ? "Visible" : "Hidden")
                      << std::endl;
        }

        std::cout << std::endl
                  << "Entering event loop... (close windows to exit)" << std::endl;

        // 运行事件循环
        ui.run();

        std::cout << "Program exited" << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
