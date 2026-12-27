#include "game.h"

/*
 * @000431b0: draws the strips of the phase wipe from the top of the
 * window downwards on the right of the screen. Each step of scroll_speed
 * above 1 doubles the number of strips and halves the strip size (16 at
 * first); the strips are twice that size high. The first strip starts at
 * 32 - size and each next one is one size higher up.
 */
void draw_phase_strips_down(void)
{
    short rows;
    short size;
    short top;
    short i;

    rows = 1;
    build_view_planes(view_y - 5, view_x - 14);
    size = 16;
    for (i = 1; i < scroll_speed; i++) {
        rows += rows;
        size = size >> 1;
    }
    size += size;
    top = 32 - size;
    clip_left = 320 - size;
    clip_right = 320;
    clip_top = 0;
    clip_bottom = 144;
    for (i = 0; i < rows; i++) {
        scroll_view_left(top);
        draw_view_cells(0, top - i * size);
        copy_to_screen(1);
    }
}
