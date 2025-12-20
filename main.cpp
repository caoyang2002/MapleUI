// ============================================================================
// main.cpp - 修复 Computed 依赖追踪
// ============================================================================
#include "src/Presentation/UIFacade.h"
#include "src/Infrastructure/Repositories/InMemoryWindowRepository.h"
#include "src/Infrastructure/Platform/PlatformFactory.h"
#include "src/Application/Services/UIApplicationService.h"
#include "src/Presentation/Declarative/WindowBuilder.h"
#include "src/Presentation/Declarative/WidgetBuilder.h"
#include <iostream>
#include <memory>

using namespace MapleUI;

int main() {
    std::cout << "==========================================" << std::endl;
    std::cout << "🚀 MapleUI 2.0 - DDD Architecture" << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << std::endl;

    try {
        // ====== 1. Infrastructure Layer Setup ======
        std::cout << "📦 Initializing infrastructure layer..." << std::endl;

        auto windowRepo = std::make_shared<
            Infrastructure::Repositories::InMemoryWindowRepository>();

        auto platformRenderer =
            Infrastructure::Platform::PlatformFactory::createRenderer();

        if (!platformRenderer) {
            std::cerr << "❌ Failed to create platform renderer" << std::endl;
            return 1;
        }

        std::cout << "✅ Infrastructure layer initialized" << std::endl;

        // ====== 2. Application Layer Setup ======
        std::cout << "📦 Initializing application layer..." << std::endl;

        auto appService = std::make_shared<
            Application::Services::UIApplicationService>(windowRepo);

        std::cout << "✅ Application layer initialized" << std::endl;

        // ====== 3. Presentation Layer Setup ======
        std::cout << "📦 Initializing presentation layer..." << std::endl;

        auto ui = std::make_shared<Presentation::UIFacade>(
            appService, platformRenderer);

        std::cout << "✅ Presentation layer initialized" << std::endl;
        std::cout << std::endl;

        // ====== 4. Create Reactive State ======
        std::cout << "🔄 Creating reactive state..." << std::endl;

        auto count = ui->signal<int>(0);
        auto message = ui->signal<std::string>("Welcome to MapleUI 2.0!");

        auto countText = ui->computed<std::string>([count]() {
            return "Count: " + std::to_string(count->get());
        });

        auto buttonText = ui->computed<std::string>([count]() {
            int c = count->get();
            if (c == 0) {
                return std::string("Click Me! 🎯");
            }
            return "Clicked " + std::to_string(c) + " times";
        });

        // 🔧 关键修复：手动连接 Computed 到它们依赖的 Signal
        std::cout << "🔗 Connecting Computed dependencies..." << std::endl;
        Domain::Services::Reactive::connectComputed(count, countText);
        Domain::Services::Reactive::connectComputed(count, buttonText);
        std::cout << "✅ Dependencies connected" << std::endl;

        std::cout << "✅ Reactive state created" << std::endl;
        std::cout << std::endl;

        // ====== 5. Build Declarative UI with Auto Layout ======
        std::cout << "🎨 Building declarative UI..." << std::endl;

        auto windowId = ui->build([=]() {
                using namespace Presentation::Declarative;

                auto window = WindowBuilder()
                    .title("MapleUI 2.0 - DDD Architecture Demo")
                    .size(600, 550)
                    .position(100, 100);

                const int windowWidth = 600;
                const int centerX = windowWidth / 2;
                const int spacing = 20;
                int currentY = 30;

            // 1. Title label
            auto titleLabel = std::make_shared<LabelBuilder>();
            titleLabel->text("🚀 MapleUI 2.0")
                      .position(centerX - 150, currentY)
                      .size(300, 45)
                      .fontSize(22);
            window.child(titleLabel);
            currentY += 45 + spacing;

            // 2. Description label
            auto descLabel = std::make_shared<LabelBuilder>();
            descLabel->text("Domain-Driven Design Architecture")
                     .position(centerX - 175, currentY)
                     .size(350, 28)
                     .fontSize(13);
            window.child(descLabel);
            currentY += 28 + spacing;

            // 3. Separator
            auto separator = std::make_shared<LabelBuilder>();
            separator->text("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━")
                     .position(centerX - 150, currentY)
                     .size(300, 18)
                     .fontSize(10);
            window.child(separator);
            currentY += 18 + spacing + 5;

            // 4. Message label (reactive)
            auto msgLabel = std::make_shared<LabelBuilder>();
            msgLabel->text(message->get())
                    .position(centerX - 200, currentY)
                    .size(400, 32)
                    .fontSize(15);
            window.child(msgLabel);
            currentY += 32 + spacing;

            // 5. Count label (computed)
            auto countLabel = std::make_shared<LabelBuilder>();
            countLabel->text(countText->get())
                      .position(centerX - 100, currentY)
                      .size(200, 36)
                      .fontSize(18);
            window.child(countLabel);
            currentY += 36 + spacing + 10;

            // 6. Main button
            auto mainButton = std::make_shared<ButtonBuilder>();
            mainButton->text(buttonText->get())
                      .position(centerX - 90, currentY)
                      .size(180, 50)
                      .onClick([count, message]() {
                          int newCount = count->get() + 1;
                          std::cout << "\n🖱️  Button clicked! New count: " << newCount << std::endl;
                          count->set(newCount);

                          if (newCount % 5 == 0) {
                              message->set("🎉 Milestone: " + std::to_string(newCount) + " clicks!");
                          } else {
                              message->set("Keep clicking!");
                          }
                      });
            window.child(mainButton);
            currentY += 50 + spacing + 5;

            // 7. Reset and Exit buttons
            const int buttonWidth = 120;
            const int buttonGap = 20;
            const int buttonsStartX = centerX - buttonWidth - buttonGap / 2;

            auto resetButton = std::make_shared<ButtonBuilder>();
            resetButton->text("Reset 🔄")
                       .position(buttonsStartX, currentY)
                       .size(buttonWidth, 42)
                       .onClick([count, message]() {
                           count->set(0);
                           message->set("Counter reset!");
                           std::cout << "🔄 Counter reset" << std::endl;
                       });
            window.child(resetButton);

            auto exitButton = std::make_shared<ButtonBuilder>();
            exitButton->text("Exit 👋")
                      .position(buttonsStartX + buttonWidth + buttonGap, currentY)
                      .size(buttonWidth, 42)
                      .onClick([ui]() {
                          std::cout << "👋 Exit button clicked" << std::endl;
                          if (ui) {
                              ui->stop();
                          }
                      });
            window.child(exitButton);
            currentY += 42 + spacing + 10;

            // 8. Info label
            auto infoLabel = std::make_shared<LabelBuilder>();
            infoLabel->text("DDD: Domain • Application • Infrastructure • Presentation")
                     .position(centerX - 285, currentY)
                     .size(570, 28)
                     .fontSize(11)
                     .color(Domain::ValueObjects::Color(100, 100, 100, 255));
            window.child(infoLabel);

            return window;
        });

        // 🔧 绑定 Signal 和 Computed 到 Widget
        std::cout << "🔗 Binding signals to widgets..." << std::endl;
        ui->bindSignal(windowId, 3, message);      // msgLabel (Signal)
        ui->bindSignal(windowId, 4, countText);    // countLabel (Computed)
        // Note: buttonText 会在按钮的 onClick 中自动更新，因为按钮绑定了它
        std::cout << "✅ Signals bound" << std::endl;

        std::cout << "✅ UI built successfully with auto-layout" << std::endl;
        std::cout << "   Window ID: " << windowId.value() << std::endl;
        std::cout << "   Layout: Vertical flow with 20px spacing" << std::endl;
        std::cout << std::endl;

        // ====== 6. Show Window ======
        std::cout << "👁️  Showing window..." << std::endl;
        ui->showWindow(windowId);
        std::cout << "✅ Window shown" << std::endl;
        std::cout << std::endl;

        // ====== 7. Run Event Loop ======
        std::cout << "==========================================" << std::endl;
        std::cout << "🎬 Starting event loop..." << std::endl;
        std::cout << "💡 Tip: Close the window to exit" << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << std::endl;

        ui->run();

        // ====== 8. Cleanup ======
        std::cout << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << "👋 Application terminated" << std::endl;
        std::cout << "📊 Final count: " << count->get() << std::endl;
        std::cout << "🙏 Thank you for using MapleUI 2.0!" << std::endl;
        std::cout << "==========================================" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "❌ Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
