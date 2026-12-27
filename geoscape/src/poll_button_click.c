#include "game.h"

/*
 * @0003a250: when the mouse is inside one of the boxes of the screen (the
 * list of box_count boxes), plays the click: sound 1, the box is shown
 * with invert_button_box, the flag is waited for, sound 2, then the box list
 * is
 * emptied. Returns the 1-based number of the box that was hit, 0 if none.
 */
short poll_button_click(void)
{
    short box;
    short result = 0; /* the original keeps this 0 and returns it at the end */

    if (mouse_button == 1) {
        if (box_count != 0) {
            for (box = 0; box < box_count; box++) {
                if (button_boxes[box].top <= mouse_y
                    && mouse_y < button_boxes[box].bottom
                    && button_boxes[box].left <= mouse_x
                    && mouse_x < button_boxes[box].right) {
                    hide_cursor();
                    wait_retraces(2);
                    play_sound(1, 0x3f, 0xa0);
                    invert_button_box(box);
                    wait_retraces(10);
                    wait_for_flag();
                    invert_button_box(box);
                    redraw_cursor();
                    wait_retraces(10);
                    init_counters();
                    play_sound(2, 0x3f, 0xa0);
                    box_count = 0;
                    return box + 1;
                }
            }
        }
    }
    return result;
}
