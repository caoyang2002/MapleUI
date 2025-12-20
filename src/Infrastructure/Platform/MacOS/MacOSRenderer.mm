// ============================================================================
// src/Infrastructure/Platform/MacOS/MacOSRenderer.mm - 坐标系修复版本
// ============================================================================
#import <Cocoa/Cocoa.h>
#import <Foundation/Foundation.h>
#include "MacOSRenderer.h"
#include <iostream>
#import <objc/runtime.h>

// ============================================================================
// Objective-C 包装器类
// ============================================================================

@interface MacOSWindowDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@property (assign) MapleUI::Domain::Entities::WindowId windowId;
@end

@implementation MacOSWindowDelegate

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender {
    return YES;
}

- (void)windowWillClose:(NSNotification *)notification {
    [NSApp stop:nil];
}

@end

@interface ButtonClickHandler : NSObject
@property (nonatomic, copy) void (^clickBlock)(void);
- (void)handleClick:(id)sender;
@end

@implementation ButtonClickHandler

- (void)handleClick:(id)sender {
    if (self.clickBlock) {
        self.clickBlock();
    }
}

@end

// ============================================================================
// C++ 实现
// ============================================================================

namespace MapleUI::Infrastructure::Platform {

// 简单的 Rectangle 结构体（如果需要）
struct Rectangle {
    int x, y;
    unsigned width, height;

    Rectangle(int x_ = 0, int y_ = 0, unsigned w_ = 500, unsigned h_ = 400)
        : x(x_), y(y_), width(w_), height(h_) {}
};

MacOSRenderer::MacOSRenderer() {
    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
    }
}

MacOSRenderer::~MacOSRenderer() {
    @autoreleasepool {
        for (auto& [id, window] : windows_) {
            if (window) {
                [window close];
            }
        }
        windows_.clear();

        for (auto& [handle, info] : widgets_) {
            if (handle) {
                NSView* view = (__bridge_transfer NSView*)handle;
                (void)view;
            }
        }
        widgets_.clear();
    }
}

// ============================================================================
// 坐标转换辅助函数
// ============================================================================

// 将 UI 坐标（左上角原点，Y 向下）转换为 macOS 坐标（左下角原点，Y 向上）
NSRect MacOSRenderer::convertToMacOSCoordinates(
    int x, int y, unsigned width, unsigned height,
    NSView* parentView
) {
    if (!parentView) {
        return NSMakeRect(x, y, width, height);
    }

    // 获取父视图的高度
    CGFloat parentHeight = [parentView bounds].size.height;

    // 转换 Y 坐标：macOS_y = parentHeight - ui_y - height
    CGFloat macOS_y = parentHeight - y - height;

    return NSMakeRect(x, macOS_y, width, height);
}

void* MacOSRenderer::createWidget(
    Domain::Services::VirtualTree::VNodeType type,
    void* parent
) {
    @autoreleasepool {
        NSView* parentView = getParentView(parent);

        switch (type) {
            case Domain::Services::VirtualTree::VNodeType::Button:
                return createButton(parentView);
            case Domain::Services::VirtualTree::VNodeType::Label:
                return createLabel(parentView);
            default:
                return nullptr;
        }
    }
}

void MacOSRenderer::updateWidget(
    void* handle,
    const std::unordered_map<std::string, std::any>& props
) {
    @autoreleasepool {
        if (!handle) return;

        auto it = widgets_.find(handle);
        if (it == widgets_.end()) return;

        switch (it->second.type) {
            case Domain::Services::VirtualTree::VNodeType::Button:
                updateButton(handle, props);
                break;
            case Domain::Services::VirtualTree::VNodeType::Label:
                updateLabel(handle, props);
                break;
            default:
                break;
        }
    }
}

void MacOSRenderer::deleteWidget(void* handle) {
    @autoreleasepool {
        if (!handle) return;

        auto it = widgets_.find(handle);
        if (it != widgets_.end()) {
            NSView* view = (__bridge NSView*)handle;
            [view removeFromSuperview];
            widgets_.erase(it);

            CFBridgingRelease(handle);
        }
    }
}

void MacOSRenderer::createPlatformWindow(
    Domain::Entities::WindowId id,
    std::shared_ptr<Domain::Services::VirtualTree::VNode> vTree
) {
    @autoreleasepool {
        auto title = vTree->getProp<std::string>("title").value_or("MapleUI Window");

        Rectangle bounds(100, 100, 500, 400);

        try {
            if (vTree->hasProp("bounds")) {
                auto boundsAny = vTree->props.at("bounds");
            }
        } catch (...) {
        }

        NSRect frame = NSMakeRect(bounds.x, bounds.y, bounds.width, bounds.height);

        NSWindow* window = [[NSWindow alloc]
            initWithContentRect:frame
            styleMask:NSWindowStyleMaskTitled |
                     NSWindowStyleMaskClosable |
                     NSWindowStyleMaskResizable |
                     NSWindowStyleMaskMiniaturizable
            backing:NSBackingStoreBuffered
            defer:NO];

        [window setTitle:[NSString stringWithUTF8String:title.c_str()]];

        MacOSWindowDelegate* delegate = [[MacOSWindowDelegate alloc] init];
        delegate.windowId = id;
        [window setDelegate:delegate];

        windows_[id] = window;

        // 🔧 关键修复：创建子控件并回写 nativeHandle
        NSView* contentView = [window contentView];
        std::cout << "🎨 Creating " << vTree->children.size() << " native widgets..." << std::endl;

        size_t index = 0;
        for (const auto& child : vTree->children) {
            void* widget = createWidget(child->type, (__bridge void*)contentView);
            if (widget) {
                // 🔧 关键修复：回写 nativeHandle 到 VNode
                child->nativeHandle = widget;
                std::cout << "  ✅ Widget " << index << " created, nativeHandle: "
                          << widget << std::endl;

                updateWidget(widget, child->props);
            } else {
                std::cout << "  ❌ Failed to create widget " << index << std::endl;
            }
            index++;
        }

        std::cout << "✅ All native widgets created" << std::endl;

        [window makeKeyAndOrderFront:nil];
    }
}

void MacOSRenderer::applyDiffs(
    Domain::Entities::WindowId id,
    const std::vector<Domain::Services::VirtualTree::Diff>& diffs
) {
    @autoreleasepool {
        NSWindow* window = findWindow(id);
        if (!window) return;

        for (const auto& diff : diffs) {
            switch (diff.type) {
                case Domain::Services::VirtualTree::DiffType::Create:
                    if (diff.newNode) {
                        void* widget = createWidget(
                            diff.newNode->type,
                            (__bridge void*)[window contentView]
                        );
                        if (widget) {
                            updateWidget(widget, diff.newNode->props);
                        }
                    }
                    break;

                case Domain::Services::VirtualTree::DiffType::Update:
                    if (diff.newNode && diff.newNode->nativeHandle) {
                        updateWidget(diff.newNode->nativeHandle, diff.newNode->props);
                    }
                    break;

                case Domain::Services::VirtualTree::DiffType::Delete:
                    if (diff.oldNode && diff.oldNode->nativeHandle) {
                        deleteWidget(diff.oldNode->nativeHandle);
                    }
                    break;

                default:
                    break;
            }
        }
    }
}

void MacOSRenderer::runEventLoop(std::function<void()> onFrame) {
    @autoreleasepool {
        frameCallback_ = std::move(onFrame);
        running_ = true;

        [NSApp activateIgnoringOtherApps:YES];
        [NSApp run];

        running_ = false;
    }
}

void MacOSRenderer::stopEventLoop() {
    @autoreleasepool {
        running_ = false;
        [NSApp stop:nil];

        NSEvent* event = [NSEvent otherEventWithType:NSEventTypeApplicationDefined
                                             location:NSMakePoint(0, 0)
                                        modifierFlags:0
                                            timestamp:0
                                         windowNumber:0
                                              context:nil
                                              subtype:0
                                                data1:0
                                                data2:0];
        [NSApp postEvent:event atStart:YES];
    }
}

void MacOSRenderer::runOnMainThread(std::function<void()> task) {
    dispatch_async(dispatch_get_main_queue(), ^{
        task();
    });
}

// ============================================================================
// 私有辅助方法
// ============================================================================

NSWindow* MacOSRenderer::findWindow(Domain::Entities::WindowId id) {
    auto it = windows_.find(id);
    return it != windows_.end() ? it->second : nullptr;
}

NSView* MacOSRenderer::getParentView(void* parent) {
    if (!parent) {
        if (!windows_.empty()) {
            return [windows_.begin()->second contentView];
        }
        return nil;
    }

    return (__bridge NSView*)parent;
}

void* MacOSRenderer::createButton(NSView* parent) {
    NSButton* button = [[NSButton alloc] initWithFrame:NSMakeRect(0, 0, 100, 30)];
    [button setBezelStyle:NSBezelStyleRounded];
    [button setTitle:@"Button"];

    if (parent) {
        [parent addSubview:button];
    }

    void* handle = (__bridge_retained void*)button;

    // 设置默认的 target-action（会在 updateButton 中更新）
    ButtonClickHandler* handler = [[ButtonClickHandler alloc] init];
    [button setTarget:handler];
    [button setAction:@selector(handleClick:)];

    // 保持 handler 的引用（否则会被释放）
    objc_setAssociatedObject(button, "clickHandler", handler, OBJC_ASSOCIATION_RETAIN);

    WidgetInfo info;
    info.nativeHandle = handle;
    info.type = Domain::Services::VirtualTree::VNodeType::Button;
    info.parentView = parent;
    widgets_[handle] = info;

    return handle;
}

void* MacOSRenderer::createLabel(NSView* parent) {
    NSTextField* label = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 200, 20)];
    [label setBezeled:NO];
    [label setDrawsBackground:NO];
    [label setEditable:NO];
    [label setSelectable:NO];
    [label setStringValue:@"Label"];

    if (parent) {
        [parent addSubview:label];
    }

    void* handle = (__bridge_retained void*)label;

    WidgetInfo info;
    info.nativeHandle = handle;
    info.type = Domain::Services::VirtualTree::VNodeType::Label;
    info.parentView = parent;
    widgets_[handle] = info;

    return handle;
}

void MacOSRenderer::updateButton(
    void* handle,
    const std::unordered_map<std::string, std::any>& props
) {
    if (!handle) return;

    NSButton* button = (__bridge NSButton*)handle;
    NSView* parentView = [button superview];

    // 更新标题
    if (auto title = props.find("title"); title != props.end()) {
        try {
            auto str = std::any_cast<std::string>(title->second);
            [button setTitle:[NSString stringWithUTF8String:str.c_str()]];
        } catch (const std::bad_any_cast&) {}
    }

    // 🔧 关键修复：处理 onClick 回调
    if (auto onClick = props.find("onClick"); onClick != props.end()) {
        try {
            auto callback = std::any_cast<std::function<void()>>(onClick->second);

            // 获取已存在的 handler
            ButtonClickHandler* handler = objc_getAssociatedObject(button, "clickHandler");
            if (handler) {
                // 更新 handler 的 block
                handler.clickBlock = ^{
                    callback();
                };
                std::cout << "✅ Button onClick handler bound successfully" << std::endl;
            }
        } catch (const std::bad_any_cast& e) {
            std::cerr << "❌ Failed to cast onClick callback: " << e.what() << std::endl;
        }
    }

    // 更新位置和大小（使用坐标转换）
    try {
        int x = 0, y = 0;
        unsigned w = 100, h = 30;

        if (auto xProp = props.find("x"); xProp != props.end()) {
            x = std::any_cast<int>(xProp->second);
        }
        if (auto yProp = props.find("y"); yProp != props.end()) {
            y = std::any_cast<int>(yProp->second);
        }
        if (auto wProp = props.find("width"); wProp != props.end()) {
            w = std::any_cast<unsigned>(wProp->second);
        }
        if (auto hProp = props.find("height"); hProp != props.end()) {
            h = std::any_cast<unsigned>(hProp->second);
        }

        NSRect frame = convertToMacOSCoordinates(x, y, w, h, parentView);
        [button setFrame:frame];
    } catch (...) {}

    // 更新启用状态
    if (auto enabled = props.find("enabled"); enabled != props.end()) {
        try {
            bool isEnabled = std::any_cast<bool>(enabled->second);
            [button setEnabled:isEnabled];
        } catch (const std::bad_any_cast&) {}
    }
}

void MacOSRenderer::updateLabel(
    void* handle,
    const std::unordered_map<std::string, std::any>& props
) {
    if (!handle) return;

    NSTextField* label = (__bridge NSTextField*)handle;
    NSView* parentView = [label superview];

    // 更新文本
    if (auto text = props.find("text"); text != props.end()) {
        try {
            auto str = std::any_cast<std::string>(text->second);
            [label setStringValue:[NSString stringWithUTF8String:str.c_str()]];
        } catch (const std::bad_any_cast&) {
        }
    }

    // 更新字体大小
    if (auto fontSize = props.find("fontSize"); fontSize != props.end()) {
        try {
            int size = std::any_cast<int>(fontSize->second);
            [label setFont:[NSFont systemFontOfSize:size]];
        } catch (const std::bad_any_cast&) {
        }
    }

    // 更新位置和大小（使用坐标转换）
    try {
        int x = 0, y = 0;
        unsigned w = 200, h = 20;

        if (auto xProp = props.find("x"); xProp != props.end()) {
            try {
                x = std::any_cast<int>(xProp->second);
            } catch (...) {}
        }

        if (auto yProp = props.find("y"); yProp != props.end()) {
            try {
                y = std::any_cast<int>(yProp->second);
            } catch (...) {}
        }

        if (auto wProp = props.find("width"); wProp != props.end()) {
            try {
                w = std::any_cast<unsigned>(wProp->second);
            } catch (...) {}
        }

        if (auto hProp = props.find("height"); hProp != props.end()) {
            try {
                h = std::any_cast<unsigned>(hProp->second);
            } catch (...) {}
        }

        // 🔧 关键修复：转换坐标系
        NSRect frame = convertToMacOSCoordinates(x, y, w, h, parentView);
        [label setFrame:frame];
    } catch (...) {
    }
}

} // namespace MapleUI::Infrastructure::Platform
