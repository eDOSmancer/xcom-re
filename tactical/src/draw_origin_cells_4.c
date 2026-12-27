#include "game.h"

/*
 * @000437e0: draw the cells of the current level, fourth variant.
 */
void draw_origin_cells_4(void)
{
    short step;
    short cells;
    short top;
    short y;
    short x;
    short i;

    build_view_planes(view_y - 5, view_x - 14);
    cells = 1;
    step = 16;
    for (i = 1; i < scroll_speed; i++) {
        cells *= 2;
        step = step >> 1;
    }
    if (scroll_speed == 5) {
        step = 2;
        cells = 8;
    }
    top = 16 - step;
    for (i = 0; i < cells; i++) {
        scroll_view_right_down(top);
        clip_left = 0;
        clip_top = 0;
        clip_bottom = 0x90;
        clip_right = step;
        x = (i * step) / 2 + (-top) / 2;
        y = -(top - i * step);
        draw_view_cells(x, y);
        clip_left = 0;
        clip_right = 320;
        clip_top = 0;
        clip_bottom = step / 2;
        draw_view_cells(x, y);
        copy_to_screen(1);
    }
}
