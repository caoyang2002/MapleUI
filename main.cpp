// ============================================================================
// main.cpp
// ============================================================================
#include "src/Presentation/UIFacade.h"
#include <iostream>
#include <thread>
#include <chrono>

using namespace UILib;

int main() {
    try {
        // 创建UI门面
        Presentation::UIFacade ui;

        std::cout << std::endl;

        // 示例1: 使用构建器模式创建窗口
        std::cout << "创建窗口1..." << std::endl;
        auto window1_result = ui.create_and_show_window(
            Presentation::UIFacade::builder()
                .with_title("DDD架构演示窗口")
                .with_size(800, 600)
                .at_position(100, 100)
                .build()
        );

        if (!window1_result) {
            std::cerr << "创建窗口1失败: " << window1_result.error() << std::endl;
            return 1;
        }

        auto window1 = window1_result.value();
        std::cout << "窗口1创建成功！ID: " << window1->id().value() << std::endl;

        // 示例2: 创建第二个窗口
        std::cout << "创建窗口2..." << std::endl;
        auto window2_result = ui.create_and_show_window(
            Presentation::UIFacade::builder()
                .with_title("第二个窗口")
                .with_size(600, 400)
                .at_position(200, 200)
                .build()
        );

        if (window2_result) {
            auto window2 = window2_result.value();
            std::cout << "窗口2创建成功！ID: " << window2->id().value() << std::endl;

            // 订阅窗口事件
            window2->subscribe_event<Domain::Events::WindowResizedEvent>(
                [](const auto& event) {
                    std::cout << "窗口 " << event.window_id.value() << " 大小改变: "
                             << event.new_size.width() << "x" << event.new_size.height()
                             << std::endl;
                }
            );
        }

        // 示例3: 演示窗口操作
        std::cout << std::endl << "3秒后调整窗口1大小..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));

        auto resize_result = ui.resize_window(window1->id(), 1000, 700);
        if (resize_result) {
            std::cout << "窗口1大小已调整" << std::endl;
        } else {
            std::cerr << "调整大小失败: " << resize_result.error() << std::endl;
        }

        // 打印所有窗口
        std::cout << std::endl << "当前所有窗口:" << std::endl;
        for (const auto& window : ui.all_windows()) {
            std::cout << "  - ID: " << window->id().value()
                     << ", 标题: " << window->title().value()
                     << ", 大小: " << window->size().width() << "x" << window->size().height()
                     << ", 状态: " << (window->is_visible() ? "可见" : "隐藏")
                     << std::endl;
        }

        std::cout << std::endl << "进入事件循环...（关闭窗口退出）" << std::endl;

        // 运行事件循环
        ui.run();

        std::cout << "程序退出" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
