#include "game.h"

#define STRIP_STEP 20      /* position change for each frame */

/*
 * @00044f20: moves the strip position globe_radius back to the copy in
 * strip_row_saved in steps of STRIP_STEP. Each step draws the strips and the
 * frame and copies the screen. The position ends at the copy.
 */
void restore_strip_position(void)
{
    short position;

    position = globe_radius;
    if (strip_row_saved < position) {
        do {
            globe_radius = position;
            draw_stats_panel();
            refresh_globe_layers();
            draw_slot_markers();
            copy_to_screen(1);
            position -= STRIP_STEP;
        } while (strip_row_saved < position);
    }
    globe_radius = strip_row_saved;
}
