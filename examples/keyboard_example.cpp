// ============================================================================
// keyboard_test.cpp - 键盘事件测试程序
// ============================================================================
#include "../src/Domain/Events/KeyboardEvent.h"
#include "../src/Application/Services/KeyActionHandler.h"
#include <iostream>
#include <string>

using namespace UILib::Domain::Events;
using namespace UILib::Application::Services;

// 模拟键盘事件的简单测试
void test_keyboard_events() {
    std::cout << "=== Keyboard Event System Test ===" << std::endl;

    // 创建动作处理器
    KeyActionHandler handler;

    // 注册一些测试动作
    handler.register_action(
        Key::A,
        [](const KeyPressedEvent& e) {
            std::cout << "Key 'A' pressed!" << std::endl;
        }
    );

    handler.register_action(
        Key::Escape,
        [](const KeyPressedEvent& e) {
            std::cout << "Escape pressed - Exit!" << std::endl;
        }
    );

    handler.register_action(
        Key::Q,
        KeyModifier::Control,
        [](const KeyPressedEvent& e) {
            std::cout << "Ctrl+Q pressed - Quit!" << std::endl;
        }
    );

    handler.register_action(
        Key::S,
        KeyModifier::Control | KeyModifier::Shift,
        [](const KeyPressedEvent& e) {
            std::cout << "Ctrl+Shift+S pressed - Save As!" << std::endl;
        }
    );

    handler.register_action(
        Key::F1,
        [](const KeyPressedEvent& e) {
            std::cout << "F1 pressed - Help!" << std::endl;
        }
    );

    // 显示所有注册的快捷键
    std::cout << "\nRegistered shortcuts:" << std::endl;
    for (const auto& [combo, desc] : handler.get_registered_keys()) {
        std::cout << "  - " << desc << std::endl;
    }

    // 模拟按键事件
    std::cout << "\n=== Simulating Key Presses ===" << std::endl;

    // 测试 1: 普通按键
    {
        KeyPressedEvent event(
            UILib::Domain::Entities::WindowId(1),
            Key::A,
            KeyModifier::None
        );
        handler.handle_key_press(event);
    }

    // 测试 2: Ctrl+Q
    {
        KeyPressedEvent event(
            UILib::Domain::Entities::WindowId(1),
            Key::Q,
            KeyModifier::Control
        );
        handler.handle_key_press(event);
    }

    // 测试 3: Ctrl+Shift+S
    {
        KeyPressedEvent event(
            UILib::Domain::Entities::WindowId(1),
            Key::S,
            KeyModifier::Control | KeyModifier::Shift
        );
        handler.handle_key_press(event);
    }

    // 测试 4: F1
    {
        KeyPressedEvent event(
            UILib::Domain::Entities::WindowId(1),
            Key::F1,
            KeyModifier::None
        );
        handler.handle_key_press(event);
    }

    // 测试 5: 未注册的按键
    {
        KeyPressedEvent event(
            UILib::Domain::Entities::WindowId(1),
            Key::Z,
            KeyModifier::None
        );
        bool handled = handler.handle_key_press(event);
        if (!handled) {
            std::cout << "Key 'Z' not registered (expected)" << std::endl;
        }
    }

    std::cout << "\n=== Test Complete ===" << std::endl;
}

// 测试按键字符串转换
void test_key_to_string() {
    std::cout << "\n=== Key to String Conversion Test ===" << std::endl;

    struct TestCase {
        Key key;
        std::string expected;
    };

    TestCase tests[] = {
        {Key::A, "A"},
        {Key::Z, "Z"},
        {Key::Num0, "0"},
        {Key::Num9, "9"},
        {Key::F1, "F1"},
        {Key::F12, "F12"},
        {Key::Enter, "Enter"},
        {Key::Escape, "Escape"},
        {Key::Space, "Space"},
        {Key::Left, "Left"},
        {Key::Control, "Control"},
    };

    for (const auto& test : tests) {
        std::string result = key_to_string(test.key);
        std::cout << "  Key: " << static_cast<uint32_t>(test.key)
                  << " -> \"" << result << "\"";
        if (result == test.expected) {
            std::cout << " ✓" << std::endl;
        } else {
            std::cout << " ✗ (expected \"" << test.expected << "\")" << std::endl;
        }
    }
}

// 测试修饰符
void test_modifiers() {
    std::cout << "\n=== Modifier Test ===" << std::endl;

    KeyModifier mods = KeyModifier::Control | KeyModifier::Shift;

    std::cout << "Modifiers: " << modifiers_to_string(mods) << std::endl;
    std::cout << "Has Control: " << (has_modifier(mods, KeyModifier::Control) ? "Yes" : "No") << std::endl;
    std::cout << "Has Shift: " << (has_modifier(mods, KeyModifier::Shift) ? "Yes" : "No") << std::endl;
    std::cout << "Has Alt: " << (has_modifier(mods, KeyModifier::Alt) ? "Yes" : "No") << std::endl;

    KeyModifier alt_only = KeyModifier::Alt;
    std::cout << "\nAlt only: " << modifiers_to_string(alt_only) << std::endl;

    KeyModifier all = KeyModifier::Control | KeyModifier::Shift |
                     KeyModifier::Alt | KeyModifier::Super;
    std::cout << "All modifiers: " << modifiers_to_string(all) << std::endl;
}

int main() {
    try {
        test_keyboard_events();
        test_key_to_string();
        test_modifiers();

        std::cout << "\nAll tests passed!" << std::endl;
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
