#import <Cocoa/Cocoa.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#import <QuartzCore/QuartzCore.h>
#include "game.h"
#include "pretty.h"

static bool running = true;

static uint32_t pixels[SCREEN_WIDTH * SCREEN_HEIGHT];

static void show_pixels(CALayer *layer) {
    CGColorSpaceRef colors = CGColorSpaceCreateDeviceRGB();
    CGContextRef context = CGBitmapContextCreate(
        pixels, SCREEN_WIDTH, SCREEN_HEIGHT, 8, SCREEN_WIDTH * 4, colors,
        (uint32_t)kCGImageAlphaNoneSkipFirst | (uint32_t)kCGBitmapByteOrder32Little);
    CGImageRef image = CGBitmapContextCreateImage(context);
    [CATransaction setDisableActions:YES]; // no cross-fade between frames
    [layer setContents:(id)image];
    CGImageRelease(image);
    CGContextRelease(context);
    CGColorSpaceRelease(colors);
}

@interface WindowDelegate : NSObject <NSWindowDelegate>
@end

@implementation WindowDelegate
- (void)windowWillClose:(NSNotification *)notification {
    (void)notification; // unused, this silences the warning
    running = false;
}
@end

// ./snake           retro mode
// ./snake pretty    pretty mode
int main(int argc, char **argv) {
    bool pretty = argc > 1 && strcmp(argv[1], "pretty") == 0;
    if (argc > 1 && !pretty && strcmp(argv[1], "retro") != 0) {
        fprintf(stderr, "Usage: %s [retro|pretty]\n", argv[0]);
        return 1;
    }

    srand((unsigned)time(NULL)); // Seed once, so the food is different every game

    CALayer *layer; // declared out here so the game loop can see it

    // Declare game vars
    double next_tick = CFAbsoluteTimeGetCurrent() + TICK_SECONDS;
    Snake snake = create_snake();
    int direction = 0;

    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];

        NSWindow *window = [[NSWindow alloc]
            initWithContentRect:NSMakeRect(0, 0, SCREEN_WIDTH * 3, SCREEN_HEIGHT * 3)
                      styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable
                        backing:NSBackingStoreBuffered
                          defer:NO];
        [window setReleasedWhenClosed:NO];
        [window setTitle:@"Snake"];
        [window setDelegate:[[WindowDelegate alloc] init]];
        layer = [CALayer layer];
        [layer setMagnificationFilter:kCAFilterNearest]; // sharp pixels, no blur
        [[window contentView] setLayer:layer];
        [[window contentView] setWantsLayer:YES];

        update_game_display(pixels, &snake, direction);
        if (pretty) {
            pretty_draw(pixels, &snake, direction); // Draws over the retro picture
        }
        show_pixels(layer);
        [window center];
        [window makeKeyAndOrderFront:nil];

        [NSApp finishLaunching];
        [NSApp activateIgnoringOtherApps:YES];
    }

    

    while (running) {
        @autoreleasepool {
            NSEvent *event = [NSApp nextEventMatchingMask:NSEventMaskAny
                                                untilDate:[NSDate dateWithTimeIntervalSinceReferenceDate:next_tick]
                                                   inMode:NSDefaultRunLoopMode
                                                  dequeue:YES];

            if (event && [event type] == NSEventTypeKeyDown) {
                switch([event keyCode]) {
                    case 126: direction = 0; break; // up
                    case 125: direction = 1; break; // down
                    case 123: direction = 2; break; // left
                    case 124: direction = 3; break; // right
                }
            } else if (event) {
                [NSApp sendEvent:event];
            }

            double now = CFAbsoluteTimeGetCurrent();
            if (now >= next_tick) {
                // update the game here.
                update_game_display(pixels, &snake, direction);
                if (pretty) {
                    pretty_draw(pixels, &snake, direction);
                }
                next_tick = now + (game_state == 0 ? TICK_SECONDS : END_SCREEN_TICK_SECONDS);
                show_pixels(layer);
            }
        }
    }
    return 0;
}