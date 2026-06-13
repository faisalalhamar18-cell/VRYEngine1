#include "Vry_Windowing_Macos.h"
#include "Vry_Log_Errors.hpp"
#include "../../VRY_AAA_System/VRY_Hardware/Keyboard.hpp"
#include "../../VRY_AAA_System/VRY_Hardware/Mouse.hpp"

#if defined(__APPLE__)
#import <Cocoa/Cocoa.h>
#endif

namespace Vry {

    Vry_Windowing_Macos::Vry_Windowing_Macos() {}
    Vry_Windowing_Macos::~Vry_Windowing_Macos() {}

    bool Vry_Windowing_Macos::initialize(int width, int height, std::string_view title) {
#if defined(__APPLE__)
        @autoreleasepool {
            [NSApplication sharedApplication];
            [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];

            NSRect frame = NSMakeRect(0, 0, width, height);
            NSWindow* window = [[NSWindow alloc] initWithContentRect:frame
                                                           styleMask:(NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskResizable)
                                                             backing:NSBackingStoreBuffered
                                                               defer:NO];
            
            [window setTitle:[NSString stringWithUTF8String:title.data()]];
            
            // تفعيل استقبال أحداث الماوس حتى لو تحرك الماوس بدون ضغط
            [window setAcceptsMouseMovedEvents:YES];
            
            [window makeKeyAndOrderFront:nil];
            [NSApp finishLaunching];

            m_native_window_handle = (__bridge void*)window;
        }
#endif
        VRY_CORE_INFO("WINDOW", "Cocoa Windowing Subsystem Initialized Successfully.");
        return true;
    }

    void Vry_Windowing_Macos::poll_events() {
#if defined(__APPLE__)
        @autoreleasepool {
            // الاحتفاظ بآخر موضع للماوس لحساب الفارق (Delta)
            static NSPoint lastMousePosition = [NSEvent mouseLocation];
            
            NSEvent* event;
            while ((event = [NSApp nextEventMatchingMask:NSEventMaskAny
                                               untilDate:[NSDate distantPast]
                                                  inMode:NSDefaultRunLoopMode
                                                 dequeue:YES])) {
                
                switch ([event type]) {
                    case NSEventTypeKeyDown: {
                        int keyCode = [event keyCode];
                        if (keyCode < 256) Vry::Keyboard::set_key_state(keyCode, true);
                        break;
                    }
                    case NSEventTypeKeyUp: {
                        int keyCode = [event keyCode];
                        if (keyCode < 256) Vry::Keyboard::set_key_state(keyCode, false);
                        break;
                    }
                    case NSEventTypeMouseMoved:
                    case NSEventTypeLeftMouseDragged:
                    case NSEventTypeRightMouseDragged: {
                        // حساب الـ Delta الحقيقي المتوقع في ألعاب الـ 3D
                        Vry::Mouse::delta_x = [event deltaX];
                        Vry::Mouse::delta_y = [event deltaY];
                        
                        NSPoint location = [event locationInWindow];
                        Vry::Mouse::update_position(location.x, location.y);
                        break;
                    }
                    default:
                        break;
                }
                [NSApp sendEvent:event];
                [NSApp updateWindows];
            }
            
            if ([NSApp windows].count == 0) {
                m_should_close = true;
            }
        }
#endif
    }

    void Vry_Windowing_Macos::shutdown() {
        VRY_CORE_WARN("WINDOW", "MacOS Windowing subsystem closed clean.");
    }
}