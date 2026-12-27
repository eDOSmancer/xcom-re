#include "game.h"

#define WINDOW_SIZE 40
#define CELL_BYTES 4

/*
 * @000210f0: start a spread from every marked cell (grid_base) of a window
 * of 40 x 40 cells whose origin is window_origin_y (y), window_origin_x (x).
 * The window is first cut to the map (window_left .. window_right). On every
 * level a marked cell spreads to the cell below, to the walls of the next
 * cells in x and y, and to its own four parts.
 */
void start_spreads_in_window(void)
{
    short x;
    short y;
    short z;
    short d;
    unsigned char *cells;
    unsigned char *flag;

    cells = (unsigned char *)map;
    flag = (unsigned char *)grid_base;
    if (window_origin_y < 0) {
        window_top = 0;
    } else {
        window_top = window_origin_y;
        cells += window_origin_y * grid_width * CELL_BYTES;
        flag += window_origin_y * grid_width;
    }
    if (window_origin_x < 0) {
        window_left = 0;
    } else {
        cells += window_origin_x * CELL_BYTES;
        flag += window_origin_x;
        window_left = window_origin_x;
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
            for (x = window_left; x < window_right;
                    x++, cells += CELL_BYTES, flag++) {
                if (*flag != 0) {
                    if (z - 1 >= 0) {
                        blast_cell(cells - level_cells * CELL_BYTES, 0,
                            *flag, x, y, z - 1);
                    }
                    if (x + 1 < grid_width && cells[CELL_BYTES + 1] != 0) {
                        blast_cell(cells + CELL_BYTES, 1, *flag, x + 1, y,
                            z);
                    }
                    if (y + 1 < grid_height
                            && cells[grid_width * CELL_BYTES + 2] != 0) {
                        blast_cell(cells + grid_width * CELL_BYTES, 2,
                            *flag, x, y + 1, z);
                    }
                    for (d = 0; d < CELL_BYTES; d++) {
                        if (cells[d] != 0) {
                            blast_cell(cells, d, *flag, x, y, z);
                        }
                    }
                }
            }
            cells += (grid_width - (window_right - window_left)) * CELL_BYTES;
            flag += grid_width - (window_right - window_left);
        }
        cells += (level_cells - (window_bottom - window_top) * grid_width)
                 * CELL_BYTES;
        flag += level_cells - (window_bottom - window_top) * grid_width;
    }
}
