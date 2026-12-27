#include "game.h"

/*
 * @00010370: one timer tick. Counts the tick, and while the mouse is
 * polled, counts new presses of the left and right buttons with the place
 * of the pointer, and redraws the cursor when it has moved.
 */
void poll_mouse(void)
{
    tick_count++;
    if (mouse_off == 0 && mouse_polling == -1) {
        previous_buttons = mouse_button;
        read_mouse();
        if ((mouse_button & 1) != 0 && (previous_buttons & 1) == 0) {
            left_clicks = left_clicks + 1;
            click_x = mouse_x;
            click_y = mouse_y;
        }
        if ((mouse_button & 2) != 0 && (previous_buttons & 2) == 0) {
            right_clicks = right_clicks + 1;
            click_x = mouse_x;
            click_y = mouse_y;
        }
        if (cursor_hidden == 0) {
            if (last_mouse_x != mouse_x || last_mouse_y != mouse_y) {
                erase_cursor();
                redraw_mouse_cursor();
                cursor_ack = 0;
            }
        } else {
            last_mouse_x = mouse_x;
            last_mouse_y = mouse_y;
            erase_cursor();
            cursor_ack = 0;
        }
    }
}
