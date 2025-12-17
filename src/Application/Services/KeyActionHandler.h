// //==========================================================
// // 文件名: KeyActionHandler.h
// // 描述: 键盘动作处理器 - 将按键映射到具体动作
// //==========================================================
// #ifndef KEY_ACTION_HANDLER_H
// #define KEY_ACTION_HANDLER_H

// #include "../../Domain/Events/KeyboardEvent.h"
// #include <functional>
// #include <unordered_map>
// #include <memory>
// #include <vector>

// namespace UILib::Application::Services {

// /**
//  * @brief 键盘动作类型
//  */
// enum class KeyActionType {
//     CloseWindow,
//     ResizeWindow,
//     MoveWindow,
//     MinimizeWindow,
//     MaximizeWindow,
//     Custom
// };

// /**
//  * @brief 按键组合（用作 map 的 key）
//  */
// struct KeyCombination {
//     Domain::Events::Key key;
//     Domain::Events::KeyModifier modifiers;

//     bool operator==(const KeyCombination& other) const {
//         return key == other.key && modifiers == other.modifiers;
//     }
// };

// } // namespace UILib::Application::Services

// // 为 KeyCombination 添加 hash 函数
// namespace std {
//     template<>
//     struct hash<UILib::Application::Services::KeyCombination> {
//         size_t operator()(const UILib::Application::Services::KeyCombination& k) const {
//             return hash<uint32_t>()(static_cast<uint32_t>(k.key)) ^
//                    (hash<uint8_t>()(static_cast<uint8_t>(k.modifiers)) << 1);
//         }
//     };
// }

// namespace UILib::Application::Services {

// /**
//  * @brief 键盘动作处理器
//  */
// class KeyActionHandler {
// public:
//     using ActionCallback = std::function<void(const Domain::Events::KeyPressedEvent&)>;

//     KeyActionHandler() {
//         register_default_actions();
//     }

//     /**
//      * @brief 注册按键组合和对应的动作
//      */
//     void register_action(
//         Domain::Events::Key key,
//         Domain::Events::KeyModifier modifiers,
//         ActionCallback callback
//     ) {
//         KeyCombination combo{key, modifiers};
//         m_actions[combo] = std::move(callback);
//     }

//     /**
//      * @brief 注册按键（无修饰符）
//      */
//     void register_action(Domain::Events::Key key, ActionCallback callback) {
//         register_action(key, Domain::Events::KeyModifier::None, std::move(callback));
//     }

//     /**
//      * @brief 处理按键事件
//      */
//     bool handle_key_press(const Domain::Events::KeyPressedEvent& event) {
//         KeyCombination combo{event.key, event.modifiers};

//         auto it = m_actions.find(combo);
//         if (it != m_actions.end()) {
//             it->second(event);
//             return true;  // 事件已处理
//         }

//         return false;  // 事件未处理
//     }

//     /**
//      * @brief 移除按键绑定
//      */
//     void unregister_action(Domain::Events::Key key, Domain::Events::KeyModifier modifiers) {
//         KeyCombination combo{key, modifiers};
//         m_actions.erase(combo);
//     }

//     /**
//      * @brief 清除所有动作
//      */
//     void clear_actions() {
//         m_actions.clear();
//     }

//     /**
//      * @brief 获取所有注册的按键组合（用于显示帮助信息）
//      */
//     std::vector<std::pair<KeyCombination, std::string>> get_registered_keys() const {
//         std::vector<std::pair<KeyCombination, std::string>> keys;
//         for (const auto& [combo, _] : m_actions) {
//             std::string desc = Domain::Events::modifiers_to_string(combo.modifiers) +
//                              Domain::Events::key_to_string(combo.key);
//             keys.emplace_back(combo, desc);
//         }
//         return keys;
//     }

// private:
//     /**
//      * @brief 注册默认的快捷键
//      */
//     void register_default_actions() {
//         // 这里可以注册一些默认的快捷键
//         // 具体的动作会在 UIFacade 中绑定
//     }

//     std::unordered_map<KeyCombination, ActionCallback> m_actions;
// };

// } // namespace UILib::Application::Services

// #endif // KEY_ACTION_HANDLER_H
