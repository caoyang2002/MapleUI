// // ============================================================================
// // src/Infrastructure/Services/MacOSNativeRenderService.h
// // macOS原生控件渲染服务
// // ============================================================================
// #pragma once
// #ifdef __APPLE__

// #include "../../Domain/Services/IRenderService.h"
// #include <objc/objc.h>
// #include <objc/runtime.h>
// #include <objc/message.h>
// #include <CoreGraphics/CoreGraphics.h>
// #include <map>

// namespace UILib::Infrastructure {

// /**
//  * @brief macOS原生控件句柄
//  */
// struct MacOSNativeControl : public Domain::Services::NativeControlHandle {
//     id ns_control{nullptr};
//     int callback_id{0};

//     MacOSNativeControl() = default;
//     ~MacOSNativeControl() override;
// };

// /**
//  * @brief macOS原生渲染服务
//  */
// class MacOSNativeRenderService : public Domain::Services::IRenderService {
// private:
//     id ns_window_;
//     id content_view_;

//     // 回调管理
//     static std::map<int, std::function<void()>> button_callbacks_;
//     static std::map<int, std::function<void(const std::string&)>> text_input_callbacks_;
//     static int next_callback_id_;

// public:
//     explicit MacOSNativeRenderService(void* window_handle);
//     ~MacOSNativeRenderService() override;

//     // ========== 原生控件创建 ==========

//     std::unique_ptr<Domain::Services::NativeControlHandle> create_label(
//         const std::string& text,
//         int x, int y, int width, int height,
//         int font_size,
//         const Domain::UI::Color& text_color
//     ) override;

//     std::unique_ptr<Domain::Services::NativeControlHandle> create_button(
//         const std::string& text,
//         int x, int y, int width, int height,
//         std::function<void()> on_click
//     ) override;

//     std::unique_ptr<Domain::Services::NativeControlHandle> create_text_input(
//         const std::string& placeholder,
//         int x, int y, int width, int height,
//         std::function<void(const std::string&)> on_text_changed
//     ) override;

//     // ========== 控件更新 ==========

//     void update_control_text(Domain::Services::NativeControlHandle& handle, const std::string& text) override;
//     std::string get_control_text(Domain::Services::NativeControlHandle& handle) override;

//     void set_control_visible(Domain::Services::NativeControlHandle& handle, bool visible) override;
//     void set_control_enabled(Domain::Services::NativeControlHandle& handle, bool enabled) override;
//     void set_control_position(Domain::Services::NativeControlHandle& handle, int x, int y) override;
//     void set_control_size(Domain::Services::NativeControlHandle& handle, int width, int height) override;

//     // ========== 容器管理 ==========

//     void add_control(Domain::Services::NativeControlHandle& handle) override;
//     void remove_control(Domain::Services::NativeControlHandle& handle) override;

//     // ========== 自定义绘制接口 ==========

//     void begin_draw() override;
//     void end_draw() override;

//     void fill_rect(int x, int y, int width, int height, const Domain::UI::Color& color) override;
//     void draw_rect(int x, int y, int width, int height, const Domain::UI::Color& color, int border_width) override;
//     void draw_text(const std::string& text, int x, int y, int font_size, const Domain::UI::Color& color) override;
//     void draw_line(int x1, int y1, int x2, int y2, const Domain::UI::Color& color, int line_width) override;
//     void clear(const Domain::UI::Color& color) override;

//     Domain::WindowSize measure_text(const std::string& text, int font_size) override;

//     // ========== 平台支持查询 ==========

//     bool supports_native_controls() const override { return true; }

//     // ========== 静态回调处理 ==========

//     static void handle_button_click(id self, SEL _cmd, id sender);
//     static void handle_text_changed(id self, SEL _cmd, id notification);

// private:
//     CGRect flip_rect(int x, int y, int width, int height);
// };

// } // namespace UILib::Infrastructure

// #endif // __APPLE__
