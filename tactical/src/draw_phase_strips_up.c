#include "game.h"

#define FULL_SIZE 16 /* strip size with a single strip */
#define WINDOW_HEIGHT 0x90

/*
 * @00043280: the other variant of the phase strips (see draw_phase_strips).
 * Each step of scroll_speed above 1 doubles the number of strips and halves
 * the strip size. The strips are twice that size wide; the clip window is
 * WINDOW_HEIGHT lines high and strip i is drawn at i * width - offset.
 */
void draw_phase_strips_up(void)
{
    short step;
    short i;
    short size;
    short width;
    short offset;

    step = 1;
    build_view_planes(view_y - 5, view_x - 14);
    size = FULL_SIZE;
    i = step;
    while (i < scroll_speed) {
        i++;
        step *= 2;
        size = size >> 1;
    }
    width = size * 2;
    offset = 2 * FULL_SIZE - width;
    clip_left = 0;
    clip_right = width;
    clip_top = 0;
    clip_bottom = WINDOW_HEIGHT;
    for (i = 0; i < step; i++) {
        scroll_view_right(offset);
        draw_view_cells(0, -(offset - i * width));
        copy_to_screen(1);
    }
}
