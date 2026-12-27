#include "game.h"

#define MAP_ORIGIN 0x1430       /* column 48 of line 16 */
#define TILE_WIDTH 4
#define TILE_ROW_BYTES 1280     /* four lines of 320 pixels */
#define ROWS_BEFORE 18
#define COLS_BEFORE 27
#define CELL_PARTS 4            /* floor, two walls and object of a cell */
#define FIRST_TILE 35
#define SHADE_DARK 7
#define SHADE_UNSEEN 16

/*
 * @00042920: draw one level of the scanner map: for each cell in the window
 * around the view, the small tile of each of its four parts, darkened by the
 * lighter of the two light planes, or fully dark when the cell was not seen.
 * Inferred from equal stores in both branches: the last row and column are
 * computed first and copied in each branch.
 */
void draw_floor_tiles(short level)
{
    unsigned char *cell;
    short col_end;
    short cx;
    short cy;
    char *dst;
    short col_last;
    short index;
    short col;
    short row_last;
    short row;
    short tile;
    short col_start;
    short row_start;
    short row_end;
    short part;
    signed char shade;

    cell = (unsigned char *)map + level * (level_cells * 4);
    dst = screen + MAP_ORIGIN;
    index = level_cells * level;
    cx = view_x + 1;
    cy = view_y + 10;
    row_last = ROWS_BEFORE + 1 + cy;
    if (cy < ROWS_BEFORE + 1) {
        row_start = 0;
        dst += (ROWS_BEFORE - cy) * TILE_ROW_BYTES;
        row_end = row_last;
    } else {
        row_start = cy - ROWS_BEFORE;
        cell += row_start * grid_width * 4;
        index += grid_width * row_start;
        row_end = row_last;
    }
    col_last = COLS_BEFORE + 1 + cx;
    if (cx < COLS_BEFORE) {
        col_start = 0;
        dst += (COLS_BEFORE - cx) * TILE_WIDTH;
        col_end = col_last;
    } else {
        col_start = cx - COLS_BEFORE;
        cell += col_start * 4;
        index += col_start;
        col_end = col_last;
    }
    for (row = row_start; row < grid_height; row++) {
        if (row < row_end) {
            for (col = col_start; col < grid_width; col++) {
                for (part = 0; part < CELL_PARTS; part++) {
                    if (col < col_end && *cell != 0) {
                        tile = mcd_records[*cell].scan_g;
                        if (tile != 0) {
                            if (seemap[index] > 3) {
                                shade = source_map[index];
                                if (source_map_2[index] < shade) {
                                    shade = source_map_2[index];
                                }
                                if (shade > SHADE_DARK) {
                                    shade = SHADE_DARK;
                                }
                            } else {
                                shade = SHADE_UNSEEN;
                            }
                            draw_tile_shaded(dst, tile + FIRST_TILE, shade);
                        }
                    }
                    cell++;
                }
                dst += TILE_WIDTH;
                index++;
            }
            index += col_start;
            cell += col_start * 4;
            dst += TILE_ROW_BYTES - grid_width * TILE_WIDTH
                    + col_start * TILE_WIDTH;
        }
    }
}
