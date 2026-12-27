#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"

#define SCREEN_BYTES 0xfa00 /* 320 * 200 pixels */

/*
 * @0003e610: switch to mode 13h, make video memory screen 0 and a new
 * buffer screen 1, and start the mouse. The program ends when there is no
 * memory for the buffer or no mouse.
 */
void setup_screens_and_mouse(void)
{
    short mouse;

    set_video_mode_13h();
    screen_buffers[0] = video_memory;
    set_screen_buffer(0, screen_buffers[0]);
    shadow_screen = _nmalloc(SCREEN_BYTES);
    if (shadow_screen == NULL) {
        printf("couldn't allocate shadow screen");
        exit(0);
    }
    screen_buffers[1] = shadow_screen;
    set_screen_buffer(1, screen_buffers[1]);
    DAT_0006a7bc = DAT_000684cc;
    mouse = start_mouse(&mouse_start, (int)DAT_000684cc);
    redraw_cursor();
    if (mouse != 1) {
        stop_timer_and_cursor();
        wait_retraces(1);
        set_text_mode();
        exit(0);
    }
}
