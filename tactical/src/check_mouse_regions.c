#include "game.h"

#define REGION_COUNT 21 /* records of 4 words: left, top, right, bottom */

/*
 * @00028c90: find the screen region under the mouse and run its command
 * (run_panel_button takes the region number 1 to 21). Always ends by calling
 * scroll_view_at_edge.
 */
void check_mouse_regions(void)
{
    short i;
    short found;
    unsigned short *region;

    if (left_clicks_taken != 0) {
        found = 0;
        region = (unsigned short *)mouse_regions;
        /* the (int) cast is what the original's 32-bit compare needs */
        for (i = 0; (int)i < REGION_COUNT; i++) {
            if (saved_click_x > region[0] && saved_click_x < region[2]
                && saved_click_y > region[1] && saved_click_y < region[3]) {
                found = i + 1;
                break;
            }
            region += 4;
        }
        if (found != 0) {
            run_panel_button(found);
        }
    }
    scroll_view_at_edge();
}
