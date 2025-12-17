

// src/Infrastructure/Platform/MacOS/MacOSPlatformWindow.mm
#import <Cocoa/Cocoa.h>
#import <Foundation/Foundation.h>
#include "MacOSPlatformWindow.h"
#include "../../../Domain/UI/Button.h"
#include "../../../Domain/UI/Label.h"
#include "../../../Domain/Events/WindowEvent.h"
#include "../../../Domain/Events/ButtonEvent.h"

using namespace MapleUI::Domain;

// Delegate for handling window events
@interface MacOSWindowDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@property (assign) Entities::WindowId windowId;
@property (assign) std::shared_ptr<Events::EventDispatcher>* dispatcher;
@end

@implementation MacOSWindowDelegate

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender {
    return YES;
}

- (void)windowWillClose:(NSNotification *)notification {
    if (*_dispatcher) {
        Events::WindowClosedEvent event(_windowId);
        (*_dispatcher)->dispatch(event);
    }
}

- (void)windowDidResize:(NSNotification *)notification {
    NSWindow* window = [notification object];
    NSRect frame = [window frame];

    if (*_dispatcher) {
        ValueObjects::Size newSize(frame.size.width, frame.size.height);
        Events::WindowResizedEvent event(_windowId, newSize);
        (*_dispatcher)->dispatch(event);
    }
}

@end

// Button target-action handler
@interface ButtonClickHandler : NSObject
@property (assign) std::weak_ptr<UI::Button>* button;
@property (assign) std::shared_ptr<Events::EventDispatcher>* dispatcher;
- (void)handleClick:(id)sender;
@end

@implementation ButtonClickHandler

- (void)handleClick:(id)sender {
    if (auto btn = (*_button).lock()) {
        btn->click();

        if (*_dispatcher) {
            Events::ButtonClickedEvent event(btn, btn->getClickCount());
            (*_dispatcher)->dispatch(event);
        }

        // Update button title
        if ([sender isKindOfClass:[NSButton class]]) {
            NSButton* nsButton = (NSButton*)sender;
            NSString* title = [NSString stringWithFormat:@"%s (%d)",
                              btn->getTitle().c_str(),
                              btn->getClickCount()];
            [nsButton setTitle:title];
        }
    }
}

@end

namespace MapleUI::Infrastructure::Platform {

MacOSPlatformWindow::MacOSPlatformWindow(std::shared_ptr<Events::EventDispatcher> dispatcher)
    : eventDispatcher_(dispatcher)
    , running_(false)
{}

MacOSPlatformWindow::~MacOSPlatformWindow() {
    for (auto& pair : windows_) {
        if (pair.second.nsWindow) {
            [(NSWindow*)pair.second.nsWindow close];
        }
    }
}

void MacOSPlatformWindow::create(const Entities::Window& window) {
    @autoreleasepool {
        NSRect frame = NSMakeRect(
            window.getBounds().position.x,
            window.getBounds().position.y,
            window.getBounds().size.width,
            window.getBounds().size.height
        );

        NSWindowStyleMask styleMask = NSWindowStyleMaskTitled;
        if (window.isClosable()) styleMask |= NSWindowStyleMaskClosable;
        if (window.isResizable()) styleMask |= NSWindowStyleMaskResizable;
        if (window.isMinimizable()) styleMask |= NSWindowStyleMaskMiniaturizable;

        NSWindow* nsWindow = [[NSWindow alloc] initWithContentRect:frame
                                                         styleMask:styleMask
                                                           backing:NSBackingStoreBuffered
                                                             defer:NO];

        [nsWindow setTitle:[NSString stringWithUTF8String:window.getTitle().c_str()]];

        MacOSWindowDelegate* delegate = [[MacOSWindowDelegate alloc] init];
        delegate.windowId = window.getId();
        delegate.dispatcher = new std::shared_ptr<Events::EventDispatcher>(eventDispatcher_);

        [nsWindow setDelegate:delegate];

        WindowData data;
        data.nsWindow = nsWindow;
        data.delegate = delegate;
        windows_[window.getId()] = data;

        // Dispatch creation event
        if (eventDispatcher_) {
            Events::WindowCreatedEvent event(window.getId());
            eventDispatcher_->dispatch(event);
        }
    }
}

void MacOSPlatformWindow::show(Entities::WindowId id) {
    NSWindow* window = findNSWindow(id);
    if (window) {
        [window makeKeyAndOrderFront:nil];
    }
}

void MacOSPlatformWindow::hide(Entities::WindowId id) {
    NSWindow* window = findNSWindow(id);
    if (window) {
        [window orderOut:nil];
    }
}

void MacOSPlatformWindow::close(Entities::WindowId id) {
    NSWindow* window = findNSWindow(id);
    if (window) {
        [window close];
        windows_.erase(id);
    }
}

void MacOSPlatformWindow::setTitle(Entities::WindowId id, const std::string& title) {
    NSWindow* window = findNSWindow(id);
    if (window) {
        [window setTitle:[NSString stringWithUTF8String:title.c_str()]];
    }
}

void MacOSPlatformWindow::setBounds(Entities::WindowId id, const ValueObjects::Rectangle& bounds) {
    NSWindow* window = findNSWindow(id);
    if (window) {
        NSRect frame = NSMakeRect(bounds.position.x, bounds.position.y,
                                 bounds.size.width, bounds.size.height);
        [window setFrame:frame display:YES];
    }
}

void MacOSPlatformWindow::center(Entities::WindowId id) {
    NSWindow* window = findNSWindow(id);
    if (window) {
        [window center];
    }
}

void MacOSPlatformWindow::addWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) {
    NSWindow* window = findNSWindow(windowId);
    if (!window) return;

    void* nativeWidget = createNativeWidget(windowId, widget);
    if (nativeWidget) {
        windows_[windowId].widgetMap[widget] = nativeWidget;
        [[window contentView] addSubview:(NSView*)nativeWidget];
    }
}

void MacOSPlatformWindow::updateWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) {
    auto& data = windows_[windowId];
    auto it = data.widgetMap.find(widget);
    if (it == data.widgetMap.end()) return;

    void* nativeWidget = it->second;

    if (widget->getType() == UI::WidgetType::Button) {
        auto btn = std::static_pointer_cast<UI::Button>(widget);
        updateNativeButton((NSButton*)nativeWidget, btn);
    } else if (widget->getType() == UI::WidgetType::Label) {
        auto label = std::static_pointer_cast<UI::Label>(widget);
        updateNativeLabel((NSTextField*)nativeWidget, label);
    }
}

void MacOSPlatformWindow::removeWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) {
    auto& data = windows_[windowId];
    auto it = data.widgetMap.find(widget);
    if (it != data.widgetMap.end()) {
        [(NSView*)it->second removeFromSuperview];
        data.widgetMap.erase(it);
    }
}

void MacOSPlatformWindow::run() {
    @autoreleasepool {
        NSApplication* app = [NSApplication sharedApplication];
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];
        [app activateIgnoringOtherApps:YES];

        running_ = true;
        [app run];
        running_ = false;
    }
}

void MacOSPlatformWindow::stop() {
    @autoreleasepool {
        NSApplication* app = [NSApplication sharedApplication];
        [app stop:nil];
        running_ = false;
    }
}

void MacOSPlatformWindow::runOnMainThread(std::function<void()> task) {
    dispatch_async(dispatch_get_main_queue(), ^{
        task();
    });
}

NSWindow* MacOSPlatformWindow::findNSWindow(Entities::WindowId id) {
    auto it = windows_.find(id);
    return (it != windows_.end()) ? it->second.nsWindow : nullptr;
}

void* MacOSPlatformWindow::createNativeWidget(Entities::WindowId windowId, std::shared_ptr<UI::Widget> widget) {
    @autoreleasepool {
        NSRect frame = NSMakeRect(
            widget->getBounds().position.x,
            widget->getBounds().position.y,
            widget->getBounds().size.width,
            widget->getBounds().size.height
        );

        if (widget->getType() == UI::WidgetType::Button) {
            auto btn = std::static_pointer_cast<UI::Button>(widget);
            NSButton* button = [[NSButton alloc] initWithFrame:frame];
            [button setTitle:[NSString stringWithUTF8String:btn->getTitle().c_str()]];
            [button setBezelStyle:NSBezelStyleRounded];

            ButtonClickHandler* handler = [[ButtonClickHandler alloc] init];
            handler.button = new std::weak_ptr<UI::Button>(btn);
            handler.dispatcher = new std::shared_ptr<Events::EventDispatcher>(eventDispatcher_);

            [button setTarget:handler];
            [button setAction:@selector(handleClick:)];

            return button;

        } else if (widget->getType() == UI::WidgetType::Label) {
            auto label = std::static_pointer_cast<UI::Label>(widget);
            NSTextField* textField = [[NSTextField alloc] initWithFrame:frame];
            [textField setStringValue:[NSString stringWithUTF8String:label->getText().c_str()]];
            [textField setBezeled:NO];
            [textField setDrawsBackground:NO];
            [textField setEditable:NO];
            [textField setSelectable:NO];

            NSTextAlignment alignment = NSTextAlignmentCenter;
            if (label->getAlignment() == UI::TextAlignment::Left) {
                alignment = NSTextAlignmentLeft;
            } else if (label->getAlignment() == UI::TextAlignment::Right) {
                alignment = NSTextAlignmentRight;
            }
            [textField setAlignment:alignment];
            [textField setFont:[NSFont systemFontOfSize:label->getFontSize()]];

            return textField;
        }

        return nullptr;
    }
}

void MacOSPlatformWindow::updateNativeButton(NSButton* button, std::shared_ptr<UI::Button> btnWidget) {
    [button setTitle:[NSString stringWithUTF8String:btnWidget->getTitle().c_str()]];
    [button setEnabled:btnWidget->isEnabled()];
    [button setHidden:!btnWidget->isVisible()];
}

void MacOSPlatformWindow::updateNativeLabel(NSTextField* label, std::shared_ptr<UI::Label> labelWidget) {
    [label setStringValue:[NSString stringWithUTF8String:labelWidget->getText().c_str()]];
    [label setHidden:!labelWidget->isVisible()];
}

} // namespace MapleUI::Infrastructure::Platform
