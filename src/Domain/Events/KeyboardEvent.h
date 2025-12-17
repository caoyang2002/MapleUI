// //==========================================================
// // 文件名: KeyboardEvent.h
// // 描述: 键盘事件定义
// //==========================================================
// #ifndef KEYBOARD_EVENT_H
// #define KEYBOARD_EVENT_H

// #include "../Entities/WindowId.h"
// #include <string>
// #include <cstdint>

// namespace UILib::Domain::Events {

// /**
//  * @brief 键盘按键枚举
//  */
// enum class Key : uint32_t {
//     // 字母键
//     A = 'A', B = 'B', C = 'C', D = 'D', E = 'E', F = 'F', G = 'G',
//     H = 'H', I = 'I', J = 'J', K = 'K', L = 'L', M = 'M', N = 'N',
//     O = 'O', P = 'P', Q = 'Q', R = 'R', S = 'S', T = 'T', U = 'U',
//     V = 'V', W = 'W', X = 'X', Y = 'Y', Z = 'Z',

//     // 数字键
//     Num0 = '0', Num1 = '1', Num2 = '2', Num3 = '3', Num4 = '4',
//     Num5 = '5', Num6 = '6', Num7 = '7', Num8 = '8', Num9 = '9',

//     // 功能键
//     F1 = 0x1000, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

//     // 控制键
//     Enter = 0x2000,
//     Escape,
//     Backspace,
//     Tab,
//     Space = ' ',

//     // 方向键
//     Left = 0x3000,
//     Right,
//     Up,
//     Down,

//     // 修饰键
//     Shift = 0x4000,
//     Control,
//     Alt,
//     Super,  // Windows键/Command键

//     // 其他
//     Delete = 0x5000,
//     Home,
//     End,
//     PageUp,
//     PageDown,
//     Insert,

//     Unknown = 0xFFFF
// };

// /**
//  * @brief 按键修饰符（可以组合）
//  */
// enum class KeyModifier : uint8_t {
//     None    = 0,
//     Shift   = 1 << 0,
//     Control = 1 << 1,
//     Alt     = 1 << 2,
//     Super   = 1 << 3
// };

// // 位运算操作符重载
// inline KeyModifier operator|(KeyModifier a, KeyModifier b) {
//     return static_cast<KeyModifier>(
//         static_cast<uint8_t>(a) | static_cast<uint8_t>(b)
//     );
// }

// inline KeyModifier operator&(KeyModifier a, KeyModifier b) {
//     return static_cast<KeyModifier>(
//         static_cast<uint8_t>(a) & static_cast<uint8_t>(b)
//     );
// }

// inline bool has_modifier(KeyModifier mods, KeyModifier check) {
//     return (static_cast<uint8_t>(mods) & static_cast<uint8_t>(check)) != 0;
// }

// /**
//  * @brief 按键按下事件
//  */
// struct KeyPressedEvent {
//     Entities::WindowId window_id;
//     Key key;
//     KeyModifier modifiers;
//     char32_t unicode_char;  // Unicode字符（如果有）
//     bool is_repeat;         // 是否是重复按键

//     KeyPressedEvent(
//         Entities::WindowId id,
//         Key k,
//         KeyModifier mods = KeyModifier::None,
//         char32_t ch = 0,
//         bool repeat = false
//     ) : window_id(id), key(k), modifiers(mods),
//         unicode_char(ch), is_repeat(repeat) {}
// };

// /**
//  * @brief 按键释放事件
//  */
// struct KeyReleasedEvent {
//     Entities::WindowId window_id;
//     Key key;
//     KeyModifier modifiers;

//     KeyReleasedEvent(
//         Entities::WindowId id,
//         Key k,
//         KeyModifier mods = KeyModifier::None
//     ) : window_id(id), key(k), modifiers(mods) {}
// };

// /**
//  * @brief 文本输入事件（用于处理文本输入，支持多字节字符）
//  */
// struct TextInputEvent {
//     Entities::WindowId window_id;
//     std::string text;  // UTF-8 编码的文本

//     TextInputEvent(Entities::WindowId id, std::string txt)
//         : window_id(id), text(std::move(txt)) {}
// };

// /**
//  * @brief 将按键转换为字符串（用于调试）
//  */
// inline std::string key_to_string(Key key) {
//     if (key >= Key::A && key <= Key::Z) {
//         return std::string(1, static_cast<char>(key));
//     }
//     if (key >= Key::Num0 && key <= Key::Num9) {
//         return std::string(1, static_cast<char>(key));
//     }

//     switch (key) {
//         case Key::F1: return "F1";
//         case Key::F2: return "F2";
//         case Key::F3: return "F3";
//         case Key::F4: return "F4";
//         case Key::F5: return "F5";
//         case Key::F6: return "F6";
//         case Key::F7: return "F7";
//         case Key::F8: return "F8";
//         case Key::F9: return "F9";
//         case Key::F10: return "F10";
//         case Key::F11: return "F11";
//         case Key::F12: return "F12";
//         case Key::Enter: return "Enter";
//         case Key::Escape: return "Escape";
//         case Key::Backspace: return "Backspace";
//         case Key::Tab: return "Tab";
//         case Key::Space: return "Space";
//         case Key::Left: return "Left";
//         case Key::Right: return "Right";
//         case Key::Up: return "Up";
//         case Key::Down: return "Down";
//         case Key::Shift: return "Shift";
//         case Key::Control: return "Control";
//         case Key::Alt: return "Alt";
//         case Key::Super: return "Super";
//         case Key::Delete: return "Delete";
//         case Key::Home: return "Home";
//         case Key::End: return "End";
//         case Key::PageUp: return "PageUp";
//         case Key::PageDown: return "PageDown";
//         case Key::Insert: return "Insert";
//         default: return "Unknown";
//     }
// }

// /**
//  * @brief 将修饰符转换为字符串
//  */
// inline std::string modifiers_to_string(KeyModifier mods) {
//     std::string result;
//     if (has_modifier(mods, KeyModifier::Shift)) result += "Shift+";
//     if (has_modifier(mods, KeyModifier::Control)) result += "Ctrl+";
//     if (has_modifier(mods, KeyModifier::Alt)) result += "Alt+";
//     if (has_modifier(mods, KeyModifier::Super)) result += "Super+";

//     // 移除末尾的 '+'
//     if (!result.empty() && result.back() == '+') {
//         result.pop_back();
//     }
//     return result;
// }

// } // namespace UILib::Domain::Events

// #endif // KEYBOARD_EVENT_H
