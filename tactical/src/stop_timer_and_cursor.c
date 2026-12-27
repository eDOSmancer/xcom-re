#include "game.h"

/*
 * @00010300: stop the timer and hide the cursor. The cursor is only hidden
 * when the timer is off and the cursor not already hidden; the busy-wait
 * lets the timer's interrupt finish with cursor_ack first. The globals
 * are volatile: the interrupt changes them.
 */
void stop_timer_and_cursor(void)
{
    if (mouse_off != 0) {
        return;
    }
    if (mouse_off == 0 && cursor_hidden == 0) {
        cursor_ack = -1;
        last_mouse_x = -1;
        last_mouse_y = -1;
        while (cursor_ack != 0) {
            ; /* VOID */
        }
        cursor_hidden = -1;
        erase_cursor();
    }
    mouse_off = -1;
    remove_timer();
}
