#include "game.h"

#define FULL_SIZE 16 /* strip height with a single strip */
#define SCREEN_WIDTH 320

/*
 * @00043020: draw the phase picture as strips. Each step of scroll_speed
 * above 1 doubles the number of strips and halves the strip height (FULL_SIZE
 * at first). The clip window is the top SCREEN_WIDTH x size part of the
 * screen; strip i is drawn at i * size - offset.
 */
void draw_phase_strips(void)
{
    short step;
    short i;
    short size;
    short offset;

    step = 1;
    i = step;
    build_view_planes(view_y - 5, view_x - 14);
    size = FULL_SIZE;
    while (i < scroll_speed) {
        i++;
        step *= 2;
        size = size >> 1;
    }
    offset = FULL_SIZE - size;
    clip_bottom = size;
    clip_left = 0;
    clip_right = SCREEN_WIDTH;
    clip_top = 0;
    for (i = 0; i < step; i++) {
        scroll_view_down(offset);
        draw_view_cells(i * size - offset, 0);
        copy_to_screen(1);
    }
}
