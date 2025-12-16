// ============================================================================
// src/Domain/Entities/Window.h
// DDD 设计：Window 作为聚合根，通过 Canvas 管理 UI
// ============================================================================
#pragma once
#include <memory>
#include <optional>
#include "WindowId.h"
#include "../ValueObjects/WindowTitle.h"
#include "../ValueObjects/Size.h"
#include "../ValueObjects/Position.h"
#include "Rectangle.h"
#include "../Events/WindowEvent.h"
#include "../Events/EventDispatcher.h"
#include "../UI/Canvas.h"
#include "../Services/IRenderService.h"
#include "log_macros.h"

namespace UILib::Domain {

enum class WindowState {
    Normal,
    Minimized,
    Maximized,
    Hidden,
    Closed
};

/**
 * @brief Window - 聚合根
 *
 * 职责：
 * 1. 管理窗口的生命周期和状态
 * 2. 持有一个根 Canvas（聚合）
 * 3. 协调窗口事件和 UI 事件
 * 4. 维护窗口的不变量
 * 5. 通过依赖注入提供渲染服务
 */
class Window {
private:
    // ========== 聚合根标识 ==========
    Entities::WindowId id_;

    // ========== 窗口属性（值对象）==========
    WindowTitle title_;
    WindowRectangle bounds_;
    WindowState state_;
    bool visible_;

    // ========== 聚合内实体 ==========
    std::shared_ptr<UI::Canvas> root_canvas_;  // 根画布（Window 的一部分）

    // ========== 领域事件 ==========
    Events::EventDispatcher event_dispatcher_;

    // ========== 渲染服务（依赖注入）==========
    std::shared_ptr<Services::IRenderService> render_service_;

public:
    Window(WindowTitle title, WindowSize size, WindowPosition position = WindowPosition{100, 100})
        : id_{}
        , title_(std::move(title))
        , bounds_(position, size)
        , state_(WindowState::Hidden)
        , visible_(false)
        , root_canvas_(std::make_shared<UI::Canvas>())
    {
        // 根画布大小与窗口一致（维护不变量）
        root_canvas_->set_bounds({0, 0, size.width(), size.height()});
    }

    // ========== 聚合根标识 ==========
    [[nodiscard]] const Entities::WindowId& id() const noexcept { return id_; }

    // ========== 属性访问器 ==========
    [[nodiscard]] const WindowTitle& title() const noexcept { return title_; }
    [[nodiscard]] const WindowRectangle& bounds() const noexcept { return bounds_; }
    [[nodiscard]] WindowSize size() const noexcept { return bounds_.size(); }
    [[nodiscard]] WindowPosition position() const noexcept { return bounds_.position(); }
    [[nodiscard]] WindowState state() const noexcept { return state_; }
    [[nodiscard]] bool is_visible() const noexcept { return visible_; }
    [[nodiscard]] bool is_closed() const noexcept { return state_ == WindowState::Closed; }

    // ========== 渲染服务注入（DDD关键）==========

    /**
     * @brief 设置渲染服务（依赖注入）
     * @note 由Application层在创建窗口时注入
     */
    void set_render_service(std::shared_ptr<Services::IRenderService> service) {
        render_service_ = service;

        // 级联注入到Canvas
        if (root_canvas_) {
            root_canvas_->set_render_service(service);
        }
    }

    std::shared_ptr<Services::IRenderService> render_service() const {
        return render_service_;
    }

    // ========== 访问聚合内实体（通过聚合根）==========

    /**
     * @brief 获取根画布
     * @note 外部通过根画布添加 UI 组件，保持聚合边界
     */
    [[nodiscard]] std::shared_ptr<UI::Canvas> canvas() noexcept {
        return root_canvas_;
    }

    [[nodiscard]] std::shared_ptr<const UI::Canvas> canvas() const noexcept {
        return root_canvas_;
    }

    // ========== 窗口生命周期（领域行为）==========

    void show() {
        if (!visible_ && state_ != WindowState::Closed) {
            visible_ = true;
            state_ = WindowState::Normal;

            event_dispatcher_.dispatch(Events::WindowCreatedEvent{
                .window_id = id_,
                .size = bounds_.size(),
                .position = bounds_.position()
            });
        }
    }

    void hide() {
        if (visible_) {
            visible_ = false;
            state_ = WindowState::Hidden;
        }
    }

    void close() {
        if (state_ != WindowState::Closed) {
            state_ = WindowState::Closed;
            visible_ = false;

            event_dispatcher_.dispatch(Events::WindowClosedEvent{
                .window_id = id_
            });
        }
    }

    // ========== 窗口几何变换（维护不变量）==========

    void resize(WindowSize new_size) {
        if (state_ == WindowState::Closed) return;

        auto old_size = bounds_.size();
        bounds_ = WindowRectangle(bounds_.position(), new_size);

        // 维护不变量：根画布大小必须与窗口一致
        if (root_canvas_) {
            root_canvas_->set_size(new_size.width(), new_size.height());
        }

        event_dispatcher_.dispatch(Events::WindowResizedEvent{
            .window_id = id_,
            .old_size = old_size,
            .new_size = new_size
        });
    }

    void move(WindowPosition new_position) {
        if (state_ == WindowState::Closed) return;

        auto old_position = bounds_.position();
        bounds_ = WindowRectangle(new_position, bounds_.size());

        event_dispatcher_.dispatch(Events::WindowMovedEvent{
            .window_id = id_,
            .old_position = old_position,
            .new_position = new_position
        });
    }

    void minimize() {
        if (state_ == WindowState::Normal) {
            state_ = WindowState::Minimized;
        }
    }

    void maximize() {
        if (state_ == WindowState::Normal) {
            state_ = WindowState::Maximized;
        }
    }

    void restore() {
        if (state_ == WindowState::Minimized || state_ == WindowState::Maximized) {
            state_ = WindowState::Normal;
        }
    }

    void set_title(WindowTitle new_title) {
        title_ = std::move(new_title);
    }

    // ========== 渲染（委托给聚合内实体）==========

    /**
     * @brief 渲染窗口内容
     * @note 通过聚合根协调渲染
     */
    void render() {
        LOG_DEBUG("Window 开始渲染");
        if (visible_ && root_canvas_ && render_service_) {
            root_canvas_->render();
        } else {
            if (!render_service_) {
                LOG_DEBUG("Window 渲染失败：render_service 未设置");
            }
        }
    }

    // ========== 事件处理（聚合根协调）==========

    bool handle_mouse_press(int x, int y) {
        if (!visible_ || !root_canvas_) return false;
        return root_canvas_->handle_mouse_press(x, y);
    }

    bool handle_mouse_release(int x, int y) {
        if (!visible_ || !root_canvas_) return false;
        return root_canvas_->handle_mouse_release(x, y);
    }

    bool handle_mouse_move(int x, int y) {
        if (!visible_ || !root_canvas_) return false;
        return root_canvas_->handle_mouse_move(x, y);
    }

    // ========== 领域事件订阅 ==========

    template<typename Event>
    void subscribe_event(Events::EventHandler<Event> handler) {
        event_dispatcher_.subscribe(std::move(handler));
    }

    Events::EventDispatcher& event_dispatcher() {
        return event_dispatcher_;
    }
};

} // namespace UILib::Domain
