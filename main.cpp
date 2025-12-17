// main.cpp - 跨平台 DDD 架构示例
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
#include "src/Infrastructure/Platform/PlatformFactory.h"

// Application
#include "src/Application/UseCases/CreateWindowUseCase.h"
#include "src/Application/UseCases/ShowWindowUseCase.h"
#include "src/Application/UseCases/AddWidgetUseCase.h"
#include "src/Application/UseCases/UpdateWidgetUseCase.h"

// Presentation
#include "src/Presentation/UIFacade.h"

using namespace MapleUI;


#ifdef _WIN32
#include <windows.h>

void setupLogging() {
    // 获取 exe 所在目录
    char exePath[MAX_PATH];
    GetModuleFileNameA(nullptr, exePath, MAX_PATH);
    std::string exeDir = exePath;
    size_t pos = exeDir.find_last_of("\\/");
    if (pos != std::string::npos) {
        exeDir = exeDir.substr(0, pos);
    }

    // 重定向到日志文件
    std::string logFile = exeDir + "\\MapleUI.log";
    freopen(logFile.c_str(), "w", stdout);
    freopen(logFile.c_str(), "w", stderr);
}
#endif
// 全局状态（仅用于示例）
int g_clickCount = 0;
std::shared_ptr<Domain::UI::Label> g_countLabel;
std::shared_ptr<Presentation::UIFacade> g_uiFacade;
Domain::Entities::WindowId g_windowId;

// 后台任务
void backgroundTask() {
    int counter = 0;
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(3));
        counter++;

        std::cout << "⏰ [" << counter << "] 后台运行中... 当前点击: "
                  << g_clickCount << " 次" << std::endl;

        // 每隔一段时间更新UI（演示线程安全的UI更新）
        if (counter % 2 == 0 && g_uiFacade && g_countLabel) {
            g_uiFacade->runOnMainThread([counter]() {
                std::cout << "🔄 从后台线程更新 UI (计数: " << counter << ")" << std::endl;
            });
        }
    }
}

// 打印平台信息
void printPlatformInfo() {
    auto platform = Infrastructure::Platform::PlatformFactory::detectPlatform();
    std::string platformName = Infrastructure::Platform::PlatformFactory::getPlatformName(platform);

    std::cout << "===========================================" << std::endl;
    std::cout << "🖥️  MapleUI - 跨平台 DDD 架构应用程序" << std::endl;
    std::cout << "===========================================" << std::endl;
    std::cout << "📌 当前平台: " << platformName << std::endl;
    std::cout << "🏗️  架构模式: Domain-Driven Design (DDD)" << std::endl;
    std::cout << "📦 支持平台: macOS, Windows, Linux" << std::endl;
    std::cout << "===========================================" << std::endl;
    std::cout << std::endl;
}

int main() {

    #ifdef _WIN32
        setupLogging();
    #endif

    // 打印平台信息
    printPlatformInfo();

    std::cout << "🚀 正在初始化应用程序..." << std::endl;

    try {
        // 1. 创建基础设施层（使用工厂自动检测平台）
        auto eventDispatcher = std::make_shared<Domain::Events::EventDispatcher>();
        auto windowRepository = std::make_shared<Infrastructure::Repositories::WindowRepository>();

        // 使用工厂创建平台特定实现
        auto platformWindow = Infrastructure::Platform::PlatformFactory::createPlatformWindow(
            eventDispatcher,
            Infrastructure::Platform::PlatformType::Auto
        );

        if (!platformWindow) {
            std::cerr << "❌ 无法创建平台窗口实现" << std::endl;
            return 1;
        }

        std::cout << "✅ 平台层初始化完成" << std::endl;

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

        std::cout << "✅ 应用层初始化完成" << std::endl;

        // 3. 创建表现层（Facade）
        auto eventLoop = std::static_pointer_cast<Domain::Services::IEventLoop>(platformWindow);
        g_uiFacade = std::make_shared<Presentation::UIFacade>(
            createWindowUseCase,
            showWindowUseCase,
            addWidgetUseCase,
            updateWidgetUseCase,
            eventLoop,
            eventDispatcher
        );

        std::cout << "✅ 表现层初始化完成" << std::endl;
        std::cout << std::endl;

        // 4. 创建窗口
        std::cout << "🏗️  创建主窗口..." << std::endl;
        auto window = g_uiFacade->createWindow(
            "MapleUI - 跨平台演示",
            100, 100,
            500, 350
        );
        g_windowId = window->getId();

        std::cout << "✅ 窗口已创建，ID: " << g_windowId.value() << std::endl;

        // 5. 创建UI组件
        std::cout << "🎨 添加 UI 组件..." << std::endl;

        // 顶部标题
        auto titleLabel = g_uiFacade->createLabel(
            g_windowId,
            100, 250, 300, 35,
            "🚀 MapleUI 跨平台框架"
        );
        titleLabel->setFontSize(18);

        // 平台信息标签
        auto platformLabel = g_uiFacade->createLabel(
            g_windowId,
            100, 210, 300, 25,
            "基于 DDD 架构 · 完全跨平台"
        );
        platformLabel->setFontSize(12);

        // 点击按钮
        auto button = g_uiFacade->createButton(
            g_windowId,
            175, 140, 150, 45,
            "点击我 🎯"
        );

        // 计数标签
        g_countLabel = g_uiFacade->createLabel(
            g_windowId,
            150, 100, 200, 30,
            "点击次数: 0"
        );

        // 说明标签
        auto infoLabel = g_uiFacade->createLabel(
            g_windowId,
            100, 50, 300, 40,
            "这是一个跨平台的 DDD 架构示例\n支持 macOS、Windows 和 Linux"
        );
        infoLabel->setFontSize(11);

        std::cout << "✅ UI 组件添加完成" << std::endl;

        // 6. 设置按钮点击事件处理
        button->setOnClick([button]() {
            g_clickCount++;
            std::cout << "✅ C++: 按钮被点击了 " << g_clickCount << " 次" << std::endl;

            // 更新计数标签
            if (g_countLabel && g_uiFacade) {
                std::string newText = "点击次数: " + std::to_string(g_clickCount);
                g_countLabel->setText(newText);
                g_uiFacade->updateWidget(g_windowId, g_countLabel);
            }

            // 更新按钮标题
            std::string newTitle = "点击我 🎯 (" + std::to_string(g_clickCount) + ")";
            button->setTitle(newTitle);
            g_uiFacade->updateWidget(g_windowId, button);

            // 每5次显示里程碑
            if (g_clickCount % 5 == 0) {
                std::cout << "🎉 里程碑: 已点击 " << g_clickCount << " 次！" << std::endl;
            }

            // 每10次显示特殊信息
            if (g_clickCount % 10 == 0) {
                std::cout << "🌟 太棒了！你已经点击了 " << g_clickCount << " 次！" << std::endl;
            }
        });

        // 7. 订阅领域事件（通过事件分发器）
        std::cout << "📡 订阅领域事件..." << std::endl;

        // 订阅按钮点击事件
        g_uiFacade->onButtonClick([](const Domain::Events::ButtonClickedEvent& event) {
            std::cout << "📢 [事件] 按钮点击事件被触发 - 次数: "
                      << event.getClickCount() << std::endl;
        });

        // 订阅窗口关闭事件
        g_uiFacade->onWindowClose([](const Domain::Events::WindowClosedEvent& event) {
            std::cout << "📢 [事件] 窗口关闭 - ID: " << event.getWindowId().value() << std::endl;
            std::cout << "👋 感谢使用 MapleUI！" << std::endl;
        });

        std::cout << "✅ 事件订阅完成" << std::endl;
        std::cout << std::endl;

        // 8. 显示窗口
        std::cout << "👁️  显示窗口..." << std::endl;
        g_uiFacade->showWindow(g_windowId);
        std::cout << "✅ 窗口已显示" << std::endl;

        // 9. 启动后台线程（演示多线程）
        std::cout << "🧵 启动后台监控线程..." << std::endl;
        std::thread bgThread(backgroundTask);
        bgThread.detach();
        std::cout << "✅ 后台线程已启动" << std::endl;
        std::cout << std::endl;

        // 10. 运行事件循环
        std::cout << "===========================================" << std::endl;
        std::cout << "🎬 开始事件循环..." << std::endl;
        std::cout << "💡 提示: 关闭窗口即可退出程序" << std::endl;
        std::cout << "===========================================" << std::endl;
        std::cout << std::endl;

        g_uiFacade->run();

        // 11. 程序结束
        std::cout << std::endl;
        std::cout << "===========================================" << std::endl;
        std::cout << "👋 程序结束" << std::endl;
        std::cout << "📊 总点击次数: " << g_clickCount << std::endl;
        std::cout << "🙏 感谢使用 MapleUI 跨平台框架！" << std::endl;
        std::cout << "===========================================" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "❌ 错误: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

/*
 * 🎯 MapleUI 跨平台架构说明
 * ==========================================
 *
 * 📚 DDD 分层架构：
 *
 * 1️⃣ Domain Layer（领域层）- 核心业务逻辑
 *    ├─ Entities: Window, WindowId
 *    ├─ Value Objects: Position, Size, Rectangle
 *    ├─ UI Components: Button, Label, TextInput
 *    ├─ Events: WindowEvent, ButtonEvent, EventDispatcher
 *    └─ Services (接口): IWindowRepository, IPlatformWindow, IEventLoop
 *
 * 2️⃣ Application Layer（应用层）- 用例编排
 *    ├─ CreateWindowUseCase: 创建窗口
 *    ├─ ShowWindowUseCase: 显示窗口
 *    ├─ AddWidgetUseCase: 添加组件
 *    └─ UpdateWidgetUseCase: 更新组件
 *
 * 3️⃣ Infrastructure Layer（基础设施层）- 技术实现
 *    ├─ Repositories: WindowRepository
 *    ├─ Platform Factory: 平台检测与创建
 *    └─ Platform Implementations:
 *        ├─ MacOSPlatformWindow (AppKit/Cocoa)
 *        ├─ WindowsPlatformWindow (Win32 API)
 *        └─ LinuxPlatformWindow (X11)
 *
 * 4️⃣ Presentation Layer（表现层）- 统一接口
 *    └─ UIFacade: 简化的 API，隐藏复杂性
 *
 * 🎨 平台支持：
 *    ✅ macOS - 使用 AppKit/Cocoa 框架
 *    ✅ Windows - 使用 Win32 API
 *    ✅ Linux - 使用 X11
 *
 * 💡 核心特性：
 *    ✅ 完全跨平台（一次编写，处处运行）
 *    ✅ 领域驱动设计（清晰的职责分离）
 *    ✅ 事件驱动架构（松耦合）
 *    ✅ 类型安全（强类型系统）
 *    ✅ 内存安全（智能指针）
 *    ✅ 线程安全（支持多线程）
 *    ✅ 易于测试（可 mock 各层）
 *    ✅ 易于扩展（添加新平台/组件）
 *
 * 🔧 编译命令：
 *    macOS:   mkdir build && cd build && cmake .. && make
 *    Windows: mkdir build && cd build && cmake .. && cmake --build .
 *    Linux:   mkdir build && cd build && cmake .. && make
 *
 * 📖 更多信息请参考 README.md
 */
