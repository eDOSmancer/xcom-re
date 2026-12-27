#include "game.h"

/*
 * @000374b0: if the busy flag is 1 and the mouse is inside one of the
 * rectangles in click_boxes, wait until the flag is cleared, close the
 * rectangles and return the number of that rectangle plus one. Otherwise
 * return 0.
 */
short click_box_under_mouse(void)
{
    short i;
    int result = 0;

    if (mouse_button == 1 && box_count != 0) {
        for (i = 0; i < box_count; i++) {
            if (click_boxes[i].top <= mouse_y
                && mouse_y < click_boxes[i].bottom
                && click_boxes[i].left <= mouse_x
                && mouse_x < click_boxes[i].right) {
                hide_cursor();
                call_with_low_word(2);
                shade_screen_rect(i);
                call_with_low_word(10);
                while (mouse_button != 0)
                    ; /* VOID: the handler clears the flag */
                shade_screen_rect(i);
                redraw_mouse_cursor();
                call_with_low_word(10);
                take_counter(1);
                take_counter(2);
                left_clicks_taken = 0;
                right_clicks_taken = 0;
                box_count = 0;
                return i + 1;
            }
        }
    }
    return result;
}
