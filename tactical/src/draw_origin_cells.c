#include "game.h"

/*
 * @00043340: draw the cells of the current level around the origin: one
 * row of cells per step, each drawn with draw_view_cells and then copied.
 */
void draw_origin_cells(void)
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
        y = top - i * step;
        scroll_view_left_down(top);
        clip_left = 320 - step;
        clip_right = 320;
        clip_top = 0;
        clip_bottom = 0x90;
        x = (i * step) / 2 + (-top) / 2;
        draw_view_cells(x, y);
        clip_left = 0;
        clip_right = 320;
        clip_top = 0;
        clip_bottom = step / 2;
        draw_view_cells(x, y);
        copy_to_screen(1);
    }
}
