#include "game.h"

#define BITS_PER_BYTE 8
#define WINDOW_SIZE 40      /* cells of the map view, each way */
#define CELL_BYTES 4        /* floor, west wall, north wall, object */
#define FIRE_MARK 1         /* blast_kind of a burning cell */
#define MAX_COUNT 12

/*
 * @00021ad0: set the cells in the window of the map view on fire that were
 * hit hard enough. The window starts at (window_origin_x, window_origin_y) and
 * is clipped to the map; its limits are kept in window_left to window_right.
 * Every part of a cell burns when the value of the cell in grid_base is
 * more than 10 to 30, at random.
 */
void ignite_cells_in_window(void)
{
    short z;
    short y;
    short x;
    short i;
    unsigned char *cell = (unsigned char *)map;
    unsigned char *grid = (unsigned char *)grid_base;
    struct mcd_rec *terrain;
    struct cell_mark *mark;
    int code;
    int step;
    int index;
    short byte_no;
    short bit;
    short shade;
    unsigned char mask;

    if (window_origin_y < 0) {
        window_top = 0;
    } else {
        window_top = window_origin_y;
        cell += window_origin_y * grid_width * CELL_BYTES;
        grid += window_origin_y * grid_width;
    }
    if (window_origin_x < 0) {
        window_left = 0;
    } else {
        window_left = window_origin_x;
        cell += window_origin_x * CELL_BYTES;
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
                    for (i = 0; i < CELL_BYTES; i++) {
                        if (cell[i] != 0) {
                            code = cell[i];
                            terrain = &mcd_records[code];
                            if (*grid > random_upto(20) + 10) {
                                mark = find_or_free_mark(x, y, z);
                                if (mark != NULL) {
                                    mark->blast_kind = DAT_000922f0 = 1;
                                    mark->y_00 = y;
                                    mark->x_01 = x;
                                    mark->z_02 = z;
                                    mark->fuel_left = terrain->fuel + 1;
                                    mark->count_03
                                            = 15 - terrain->flammable / 10;
                                    if (mark->count_03 <= 0) {
                                        mark->count_03 = 1;
                                    }
                                    if (mark->count_03 > MAX_COUNT) {
                                        mark->count_03 = MAX_COUNT;
                                    }
                                    mark->flag_07 = 0;
                                    shade = random_upto(3);
                                    mark->frame_offset = shade;
                                    index = z * level_cells + y * grid_height
                                            + x;
                                    byte_no = index / BITS_PER_BYTE;
                                    mark->step_05 = 0;
                                    bit = index % BITS_PER_BYTE;
                                    mask = 1;
                                    mask <<= bit;
                                    smoke_bitmap[byte_no] |= mask;
                                }
                            }
                        }
                    }
                }
                cell += CELL_BYTES;
                grid++;
            }
            step = grid_width - (window_right - window_left);
            cell += step * CELL_BYTES;
            grid += step;
        }
        step = level_cells - (window_bottom - window_top) * grid_width;
        cell += step * CELL_BYTES;
        grid += step;
    }
}
