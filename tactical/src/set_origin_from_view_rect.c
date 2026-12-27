#include "game.h"

/*
 * @00028d40: when the view point (saved_click_x, saved_click_y) lies strictly
 * inside one of the 10 rectangles of view_rects (y0 x0 y1 x1), sets the
 * origin to the place of the entry of that rectangle, if a marker may be
 * drawn and the rectangle index is below number_box_count. Then clears
 * left_clicks_taken and right_clicks_taken.
 */
void set_origin_from_view_rect(void)
{
    short found;
    short i;
    unsigned short *p;

    if (left_clicks_taken == 0 || number_box_count == 0) {
        return;
    }
    found = 0;
    p = view_rects[0];
    /* (int)i: the original compares the loop counter as a 32-bit value */
    for (i = 0; (int)i < 10; i++) {
        if (saved_click_x > p[0] &&
            saved_click_x < p[2] &&
            saved_click_y > p[1] &&
            saved_click_y < p[3]) {
            found = i + 1;
            break;
        }
        p += 4;
    }
    if (found != 0 && screen_mode != 0 && number_box_count > found - 1) {
        set_origin(box_entries[found]->y,
                   box_entries[found]->x,
                   box_entries[found]->level);
        left_clicks_taken = 0;
        right_clicks_taken = 0;
    }
}
