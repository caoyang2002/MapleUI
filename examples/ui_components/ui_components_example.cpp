//==========================================================
// ui_components_example.cpp - UI 组件使用示例
//==========================================================
#include "../src/Domain/UI/Widget.h"
#include "../src/Domain/UI/Button.h"
#include "../src/Domain/UI/TextInput.h"
#include "../src/Domain/UI/Label.h"
#include <iostream>
#include <memory>

using namespace UILib::Domain::UI;

void example_button() {
    std::cout << "=== Button Example ===" << std::endl;

    // 创建按钮
    auto button = std::make_shared<Button>("Click Me!");
    button->set_position(10, 10);
    button->set_size(120, 40);
    button->set_background_color(Color::Blue());
    button->set_foreground_color(Color::White());

    // 设置点击回调
    button->set_on_click([]() {
        std::cout << "Button was clicked!" << std::endl;
    });

    // 模拟鼠标事件
    std::cout << "Simulating mouse press at (50, 25)..." << std::endl;
    button->handle_mouse_press(50, 25);

    std::cout << "Simulating mouse release at (50, 25)..." << std::endl;
    button->handle_mouse_release(50, 25);

    std::cout << std::endl;
}

void example_text_input() {
    std::cout << "=== TextInput Example ===" << std::endl;

    // 创建文本输入框
    auto input = std::make_shared<TextInput>("Enter your name...");
    input->set_position(10, 60);
    input->set_size(200, 30);

    // 设置文本改变回调
    input->on_text_changed([](const std::string& text) {
        std::cout << "Text changed: " << text << std::endl;
    });

    // 设置回车回调
    input->on_enter_pressed([](const std::string& text) {
        std::cout << "Enter pressed! Text: " << text << std::endl;
    });

    // 模拟获取焦点
    input->set_focused(true);

    // 模拟键盘输入
    using Key = UILib::Domain::Events::Key;
    using KeyMod = UILib::Domain::Events::KeyModifier;
    using KeyEvent = UILib::Domain::Events::KeyPressedEvent;
    using WinId = UILib::Domain::Entities::WindowId;

    std::cout << "Simulating keyboard input: 'H', 'i'..." << std::endl;
    input->handle_key_press(KeyEvent(WinId(0), Key::H, KeyMod::None, 'H'));
    input->handle_key_press(KeyEvent(WinId(0), Key::I, KeyMod::None, 'i'));

    std::cout << "Current text: " << input->text() << std::endl;

    std::cout << "Simulating Backspace..." << std::endl;
    input->handle_key_press(KeyEvent(WinId(0), Key::Backspace, KeyMod::None));

    std::cout << "Current text: " << input->text() << std::endl;

    std::cout << std::endl;
}

void example_label() {
    std::cout << "=== Label Example ===" << std::endl;

    // 创建标签
    auto label = std::make_shared<Label>("Welcome to MapleUI!");
    label->set_position(10, 100);
    label->set_size(300, 25);
    label->set_foreground_color(Color::Blue());
    label->set_alignment(TextAlignment::Center);

    std::cout << "Label text: " << label->text() << std::endl;
    std::cout << "Label position: (" << label->x() << ", " << label->y() << ")" << std::endl;
    std::cout << "Label size: " << label->width() << "x" << label->height() << std::endl;

    std::cout << std::endl;
}

void example_composite() {
    std::cout << "=== Composite Widget Example ===" << std::endl;

    // 创建一个登录表单
    auto container = std::make_shared<Widget>();
    container->set_bounds({10, 10, 300, 150});

    // 用户名标签
    auto username_label = std::make_shared<Label>("Username:");
    username_label->set_position(20, 20);

    // 用户名输入框
    auto username_input = std::make_shared<TextInput>();
    username_input->set_position(20, 45);
    username_input->set_size(260, 30);

    // 密码标签
    auto password_label = std::make_shared<Label>("Password:");
    password_label->set_position(20, 80);

    // 密码输入框
    auto password_input = std::make_shared<TextInput>();
    password_input->set_position(20, 105);
    password_input->set_size(260, 30);

    // 登录按钮
    auto login_button = std::make_shared<Button>("Login");
    login_button->set_position(20, 145);
    login_button->set_size(260, 35);
    login_button->set_background_color(Color::Green());
    login_button->set_foreground_color(Color::White());

    login_button->set_on_click([username_input, password_input]() {
        std::cout << "Login clicked!" << std::endl;
        std::cout << "Username: " << username_input->text() << std::endl;
        std::cout << "Password: " << password_input->text() << std::endl;
    });

    // 添加到容器
    container->add_child(username_label);
    container->add_child(username_input);
    container->add_child(password_label);
    container->add_child(password_input);
    container->add_child(login_button);

    std::cout << "Container has " << container->children().size() << " children" << std::endl;

    std::cout << std::endl;
}

void example_states() {
    std::cout << "=== Widget States Example ===" << std::endl;

    auto button = std::make_shared<Button>("Hover Me");
    button->set_bounds({10, 10, 120, 40});

    std::cout << "Initial state: Normal" << std::endl;

    // 模拟鼠标悬停
    std::cout << "Mouse enters button area..." << std::endl;
    button->handle_mouse_move(50, 25);  // Inside
    std::cout << "State: " << (button->state() == WidgetState::Hovered ? "Hovered" : "Other") << std::endl;

    // 模拟按下
    std::cout << "Mouse pressed..." << std::endl;
    button->handle_mouse_press(50, 25);
    std::cout << "State: " << (button->state() == WidgetState::Pressed ? "Pressed" : "Other") << std::endl;

    // 模拟释放
    std::cout << "Mouse released..." << std::endl;
    button->handle_mouse_release(50, 25);
    std::cout << "State: " << (button->state() == WidgetState::Hovered ? "Hovered" : "Other") << std::endl;

    // 模拟鼠标离开
    std::cout << "Mouse leaves button area..." << std::endl;
    button->handle_mouse_move(200, 200);  // Outside
    std::cout << "State: " << (button->state() == WidgetState::Normal ? "Normal" : "Other") << std::endl;

    std::cout << std::endl;
}

int main() {
    std::cout << "MapleUI - UI Components Example\n" << std::endl;

    example_button();
    example_text_input();
    example_label();
    example_composite();
    example_states();

    std::cout << "All examples completed!" << std::endl;
    return 0;
}
