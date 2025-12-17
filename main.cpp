// main.cpp - DDD架构示例
#include <iostream>
#include <thread>
#include <chrono>
#include <memory>

// Domain
#include "src/Domain/Entities/Window.h"
#include "src/Domain/Entities/WindowId.h"
#include "src/Domain/UI/Button.h"
#include "src/Domain/UI/Label.h"
#include "src/Domain/Events/EventDispatcher.h"
#include "src/Domain/Events/ButtonEvent.h"
#include "src/Domain/Events/WindowEvent.h"

// Infrastructure
#include "src/Infrastructure/Repositories/WindowRepository.h"
#include "src/Infrastructure/Platform/MacOS/MacOSPlatformWindow.h"

// Application
#include "src/Application/UseCases/CreateWindowUseCase.h"
#include "src/Application/UseCases/ShowWindowUseCase.h"
#include "src/Application/UseCases/AddWidgetUseCase.h"
#include "src/Application/UseCases/UpdateWidgetUseCase.h"

// Presentation
#include "src/Presentation/UIFacade.h"

using namespace MapleUI;

// 全局状态（仅用于示例）
int g_clickCount = 0;
std::shared_ptr<Domain::UI::Label> g_countLabel;
std::shared_ptr<Presentation::UIFacade> g_uiFacade;
Domain::Entities::WindowId g_windowId;

// 后台任务
void backgroundTask() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(3));
        std::cout << "⏰ 后台运行中... 当前点击: " << g_clickCount << " 次" << std::endl;
    }
}

int main() {
    std::cout << "🚀 启动 MapleUI - DDD架构应用程序" << std::endl;
    std::cout << "==========================================" << std::endl;

    // 1. 创建基础设施层
    auto eventDispatcher = std::make_shared<Domain::Events::EventDispatcher>();
    auto windowRepository = std::make_shared<Infrastructure::Repositories::WindowRepository>();
    auto platformWindow = std::make_shared<Infrastructure::Platform::MacOSPlatformWindow>(eventDispatcher);

    // 2. 创建应用层（用例）
    auto createWindowUseCase = std::make_shared<Application::UseCases::CreateWindowUseCase>(
        windowRepository, platformWindow
    );
    auto showWindowUseCase = std::make_shared<Application::UseCases::ShowWindowUseCase>(
        windowRepository, platformWindow
    );
    auto addWidgetUseCase = std::make_shared<Application::UseCases::AddWidgetUseCase>(
        windowRepository, platformWindow
    );
    auto updateWidgetUseCase = std::make_shared<Application::UseCases::UpdateWidgetUseCase>(
        windowRepository, platformWindow
    );

    // 3. 创建表现层（Facade）
    g_uiFacade = std::make_shared<Presentation::UIFacade>(
        createWindowUseCase,
        showWindowUseCase,
        addWidgetUseCase,
        updateWidgetUseCase,
        platformWindow,
        eventDispatcher
    );

    // 4. 创建窗口
    auto window = g_uiFacade->createWindow(
        "MapleUI - DDD 架构演示",
        100, 100,
        400, 300
    );
    g_windowId = window->getId();

    std::cout << "✅ 窗口已创建，ID: " << g_windowId.value() << std::endl;

    // 5. 创建UI组件
    // 标题标签
    auto titleLabel = g_uiFacade->createLabel(
        g_windowId,
        100, 200, 200, 30,
        "C++ DDD 架构演示"
    );
    titleLabel->setFontSize(16);

    // 点击按钮
    auto button = g_uiFacade->createButton(
        g_windowId,
        150, 120, 100, 40,
        "点击我"
    );

    // 计数标签
    g_countLabel = g_uiFacade->createLabel(
        g_windowId,
        130, 80, 140, 30,
        "点击次数: 0"
    );

    // 6. 设置按钮点击事件处理
    button->setOnClick([button]() {
        g_clickCount++;
        std::cout << "✅ C++: 按钮被点击了 " << g_clickCount << " 次" << std::endl;

        // 更新计数标签
        if (g_countLabel) {
            g_countLabel->setText("点击次数: " + std::to_string(g_clickCount));
            g_uiFacade->updateWidget(g_windowId, g_countLabel);
        }

        // 每5次显示里程碑
        if (g_clickCount % 5 == 0) {
            std::cout << "🎉 里程碑: 已点击 " << g_clickCount << " 次！" << std::endl;
        }
    });

    // 7. 订阅按钮点击事件（通过事件分发器）
    g_uiFacade->onButtonClick([](const Domain::Events::ButtonClickedEvent& event) {
        std::cout << "📢 事件: 按钮点击事件被触发，次数: "
                  << event.getClickCount() << std::endl;
    });

    // 8. 订阅窗口关闭事件
    g_uiFacade->onWindowClose([](const Domain::Events::WindowClosedEvent& event) {
        std::cout << "📢 事件: 窗口关闭，ID: " << event.getWindowId().value() << std::endl;
    });

    // 9. 显示窗口
    g_uiFacade->showWindow(g_windowId);
    std::cout << "✅ 窗口已显示" << std::endl;

    // 10. 启动后台线程
    std::thread bgThread(backgroundTask);
    bgThread.detach();

    std::cout << "🎬 开始事件循环..." << std::endl;

    // 11. 运行事件循环
    g_uiFacade->run();

    std::cout << "👋 程序结束" << std::endl;
    std::cout << "📊 最终点击次数: " << g_clickCount << std::endl;

    return 0;
}

/*
 * DDD架构说明：
 *
 * 1. Domain Layer（领域层）
 *    - Entities: Window, WindowId
 *    - Value Objects: Position, Size, Rectangle
 *    - Domain Services: IWindowRepository, IPlatformWindow
 *    - UI Components: Button, Label, TextInput
 *    - Events: WindowEvent, ButtonEvent
 *
 * 2. Application Layer（应用层）
 *    - Use Cases: CreateWindowUseCase, ShowWindowUseCase, AddWidgetUseCase
 *    - 编排领域逻辑，但不包含业务规则
 *
 * 3. Infrastructure Layer（基础设施层）
 *    - WindowRepository: 窗口持久化
 *    - MacOSPlatformWindow: macOS平台实现
 *    - 平台特定代码都在这一层
 *
 * 4. Presentation Layer（表现层）
 *    - UIFacade: 提供简化的API给客户端
 *    - 隐藏复杂性，提供友好接口
 *
 * 优势：
 * - 清晰的职责分离
 * - 易于测试（可以mock各层）
 * - 平台无关的核心逻辑
 * - 易于扩展新平台（Windows、Linux）
 * - 符合SOLID原则
 */
