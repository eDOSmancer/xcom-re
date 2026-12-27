#include "game.h"

#define BITS_PER_BYTE 8
#define WINDOW_SIZE 40      /* cells of the map view, each way */
#define SMOKE_MARK 2        /* blast_kind of a cell with smoke */

/*
 * @00021870: fill the cells in the window of the map view that are set in
 * grid_base with smoke. The window starts at (window_origin_x,
 * window_origin_y) and is clipped to the map; its limits are kept in
 * window_left to window_right.
 */
void smoke_cells_in_window(void)
{
    short z;
    short y;
    short x;
    unsigned char *grid = (unsigned char *)grid_base;
    struct cell_mark *mark;
    int step;
    int index;
    short byte_no;
    short bit;
    unsigned char mask;

    if (window_origin_y < 0) {
        window_top = 0;
    } else {
        window_top = window_origin_y;
        grid += window_origin_y * grid_width;
    }
    if (window_origin_x < 0) {
        window_left = 0;
    } else {
        window_left = window_origin_x;
        grid += window_origin_x;
    }
    if (window_origin_x + WINDOW_SIZE < grid_width) {
        window_right = window_origin_x + WINDOW_SIZE;
    } else {
        window_right = grid_width;
    }
    if (window_origin_y + WINDOW_SIZE < grid_height) {
        window_bottom = window_origin_y + WINDOW_SIZE;
    } else {
        window_bottom = grid_height;
    }
    for (z = 0; z < grid_levels; z++) {
        for (y = window_top; y < window_bottom; y++) {
            for (x = window_left; x < window_right; x++) {
                if (*grid != 0) {
                    mark = find_or_free_mark(x, y, z);
                    if (mark != NULL) {
                        mark->blast_kind = SMOKE_MARK;
                        mark->y_00 = y;
                        mark->x_01 = x;
                        mark->z_02 = z;
                        mark->fuel_left = 0;
                        mark->count_03 = random_upto(8) + 7;
                        mark->flag_07 = 0;
                        mark->frame_offset = random_upto(3);
                        index = z * level_cells + y * grid_height + x;
                        mark->step_05 = 0;
                        byte_no = index / BITS_PER_BYTE;
                        bit = index % BITS_PER_BYTE;
                        mask = 1;
                        mask <<= bit;
                        smoke_bitmap[byte_no] |= mask;
                    }
                }
                grid++;
            }
            step = grid_width - (window_right - window_left);
            grid += step;
        }
        step = level_cells - (window_bottom - window_top) * grid_width;
        grid += step;
    }
}
