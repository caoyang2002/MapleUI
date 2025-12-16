// ============================================================================
// src/Domain/Services/IRenderService.h
// 修复版：前向声明避免循环包含
// ============================================================================
#pragma once
#include "../ValueObjects/Size.h"
#include <string>
#include <memory>
#include <functional>

// ========== 前向声明 ==========
namespace UILib::Domain::UI {
    struct Color;  // 前向声明
}

namespace UILib::Domain::Services {

struct NativeControlHandle {
    void* platform_data{nullptr};
    virtual ~NativeControlHandle() = default;
};

class IRenderService {
public:
    virtual ~IRenderService() = default;

    virtual std::unique_ptr<NativeControlHandle> create_label(
        const std::string& text,
        int x, int y, int width, int height,
        int font_size,
        const UI::Color& text_color
    ) = 0;

    virtual std::unique_ptr<NativeControlHandle> create_button(
        const std::string& text,
        int x, int y, int width, int height,
        std::function<void()> on_click
    ) = 0;

    virtual std::unique_ptr<NativeControlHandle> create_text_input(
        const std::string& placeholder,
        int x, int y, int width, int height,
        std::function<void(const std::string&)> on_text_changed
    ) = 0;

    virtual void update_control_text(NativeControlHandle& handle, const std::string& text) = 0;
    virtual std::string get_control_text(NativeControlHandle& handle) = 0;

    virtual void set_control_visible(NativeControlHandle& handle, bool visible) = 0;
    virtual void set_control_enabled(NativeControlHandle& handle, bool enabled) = 0;
    virtual void set_control_position(NativeControlHandle& handle, int x, int y) = 0;
    virtual void set_control_size(NativeControlHandle& handle, int width, int height) = 0;

    virtual void add_control(NativeControlHandle& handle) = 0;
    virtual void remove_control(NativeControlHandle& handle) = 0;

    virtual void begin_draw() = 0;
    virtual void end_draw() = 0;

    virtual void fill_rect(int x, int y, int width, int height, const UI::Color& color) = 0;
    virtual void draw_rect(int x, int y, int width, int height, const UI::Color& color, int border_width) = 0;
    virtual void draw_text(const std::string& text, int x, int y, int font_size, const UI::Color& color) = 0;
    virtual void draw_line(int x1, int y1, int x2, int y2, const UI::Color& color, int line_width) = 0;
    virtual void clear(const UI::Color& color) = 0;

    virtual WindowSize measure_text(const std::string& text, int font_size) = 0;
    virtual bool supports_native_controls() const = 0;
};

} // namespace UILib::Domain::Services
