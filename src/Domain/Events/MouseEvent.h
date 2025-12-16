//==========================================================
// 文件名: MouseEvent.h
// 描述: 鼠标事件定义
//==========================================================
#ifndef MOUSE_EVENT_H
#define MOUSE_EVENT_H

#include "../Entities/WindowId.h"
#include <cstdint>

namespace UILib::Domain::Events {

/**
 * @brief 鼠标按钮
 */
enum class MouseButton {
    Left,
    Right,
    Middle,
    Unknown
};

/**
 * @brief 鼠标事件基类
 */
struct MouseEvent {
    Entities::WindowId window_id;
    int x;
    int y;

    MouseEvent(Entities::WindowId id, int x, int y)
        : window_id(id), x(x), y(y) {}
};

/**
 * @brief 鼠标按下事件
 */
struct MousePressedEvent : public MouseEvent {
    MouseButton button;

    MousePressedEvent(Entities::WindowId id, int x, int y, MouseButton btn)
        : MouseEvent(id, x, y), button(btn) {}
};

/**
 * @brief 鼠标释放事件
 */
struct MouseReleasedEvent : public MouseEvent {
    MouseButton button;

    MouseReleasedEvent(Entities::WindowId id, int x, int y, MouseButton btn)
        : MouseEvent(id, x, y), button(btn) {}
};

/**
 * @brief 鼠标移动事件
 */
struct MouseMovedEvent : public MouseEvent {
    MouseMovedEvent(Entities::WindowId id, int x, int y)
        : MouseEvent(id, x, y) {}
};

/**
 * @brief 鼠标滚轮事件
 */
struct MouseScrollEvent : public MouseEvent {
    float delta_x;
    float delta_y;

    MouseScrollEvent(Entities::WindowId id, int x, int y, float dx, float dy)
        : MouseEvent(id, x, y), delta_x(dx), delta_y(dy) {}
};

} // namespace UILib::Domain::Events

#endif // MOUSE_EVENT_H
