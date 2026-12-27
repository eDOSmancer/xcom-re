#include "game.h"

#define EDGE 4 /* mouse distance from the screen edge that scrolls */
#define SCREEN_RIGHT 0x13b
#define SCREEN_BOTTOM 0xc5
#define NEAR_LIMIT 0x32 /* the mouse is near a corner on this side */
#define FAR_LIMIT 0x96

/*
 * @0002abb0: scroll the view while the mouse is held at the border of the
 * screen. The border and the corner decide the direction (phase 1 to 8,
 * passed to run_phase), within the limits of the map. When the loop starts
 * a first redraw of the view rectangles is made. The limits set on the
 * rectangle after it have no effect, because new values follow at once.
 */
void scroll_view_at_edge(void)
{
    short stop = 0;
    short drawn = 0;
    short x = mouse_x;
    short y = mouse_y;
    short phase;
    short left;

    if ((left_clicks_taken != 0 || scroll_type != 0) && mouse_check_due != 0) {
        do {
            mouse_on_map = 0;
            x = mouse_x;
            y = mouse_y;
            phase = 0;
            if (drawn == 0
                && (x < EDGE || x > SCREEN_RIGHT || y < EDGE
                    || y > SCREEN_BOTTOM)) {
                left = 0x120 - mouse_cell_dy * 16 + mouse_cell_dx * 16;

                clip_left = left - 16;
                clip_right = left + 48;
                if (clip_right > 0x140) {
                    clip_right = 0x140;
                }
                clip_top = 0;
                clip_bottom = 0x90;
                draw_view_cells(0, 0);
                if (clip_top < 0) {
                    clip_top = 0;
                }
                if (clip_left < 0) {
                    clip_left = 0;
                }
                if (clip_bottom > 0x90) {
                    clip_bottom = 0x90;
                }
                if (clip_right > 0x140) {
                    clip_right = 0x140;
                }
                clip_left = 0x120;
                clip_right = 0x140;
                clip_top = 0;
                clip_bottom = 0x90;
                draw_view_cells(0, 0);
                drawn = 1;
            }
            if (x < EDGE) {
                if (y < NEAR_LIMIT && view_x > 1) {
                    view_x--;
                    phase = 8;
                } else if (y > FAR_LIMIT && view_y < grid_height - 12) {
                    phase = 6;
                    view_y++;
                } else if (view_x > 1 && view_y < grid_height - 12) {
                    phase = 7;
                    view_x--;
                    view_y++;
                }
            } else if (x > SCREEN_RIGHT) {
                if (y < NEAR_LIMIT && view_y > -8) {
                    view_y--;
                    phase = 2;
                } else if (y > FAR_LIMIT && view_x < grid_width - 2) {
                    view_x++;
                    phase = 4;
                } else if (view_y > -8 && view_x < grid_width - 2) {
                    phase = 3;
                    view_x++;
                    view_y--;
                }
            } else if (y < EDGE) {
                if (x <= NEAR_LIMIT && view_x > 1) {
                    view_x--;
                    phase = 8;
                } else if (x >= 0x10e && view_y > -8) {
                    phase = 2;
                    view_y--;
                } else if (view_x > 1 && view_y > -8) {
                    phase = 1;
                    view_x--;
                    view_y--;
                }
            } else if (y > SCREEN_BOTTOM) {
                if (x >= 0x10e && view_x < grid_width - 2) {
                    view_x++;
                    phase = 4;
                } else if (x <= NEAR_LIMIT && view_y < grid_height - 12) {
                    phase = 6;
                    view_y++;
                } else if (view_x < grid_width - 2
                           && view_y < grid_height - 12) {
                    phase = 5;
                    view_x++;
                    view_y++;
                }
            }
            if (phase != 0) {
                run_phase(phase);
            }
if (scroll_type != 0) {
                if (y > 3 && y < 0xc4 && x > 3 && x < 0x13c) {
                    stop = 1;
                }
            } else if (mouse_button == 0) {
                stop = 1;
            }
        } while (stop == 0);
        if (drawn != 0) {
            take_counter(1);
            take_counter(2);
            left_clicks_taken = 0;
            right_clicks_taken = 0;
        }
    }
}
