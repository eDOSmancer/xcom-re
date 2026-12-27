#include "game.h"

/*
 * @000430e0: draws the strips of the phase wipe from the top of the
 * window upwards on the left of the screen. Each step of scroll_speed
 * above 1 doubles the number of strips and halves the strip size (16 at
 * first). The first strip starts at 16 - size and each next one is one
 * size higher up.
 */
void draw_view_rows(void)
{
    short rows;
    short half;
    short top;
    short i;

    rows = 1;
    build_view_planes(view_y - 5, view_x - 14);
    half = 16;
    for (i = 1; i < scroll_speed; i++) {
        rows += rows;
        half = half >> 1;
    }
    top = 16 - half;
    clip_left = 0;
    clip_right = 320;
    clip_top = 144 - half;
    clip_bottom = 144;
    for (i = 0; i < rows; i++) {
        scroll_view_up(top);
        draw_view_cells(top - i * half, 0);
        copy_to_screen(1);
    }
}
