#include "game.h"

#define GRID_CELLS 29          /* the view planes: 29 x 29 a level */
#define LEVEL_CELLS (GRID_CELLS * GRID_CELLS)
#define LEVEL_HEIGHT 24         /* pixels */
#define STEP_X 16               /* pixels from a cell to the next one */
#define STEP_Y 8
#define FIRST_X 144             /* first cell, level view_z */
#define FIRST_Y (-184)
#define MARGIN_X 32             /* cells begin up to this far outside */
#define MARGIN_TOP 40
#define WINDOW_WIDTH 320
#define WINDOW_HEIGHT 144

/*
 * @0003fb00: draws the whole map window: sets the clip area to it, fills the
 * view planes and draws 29 x 29 cells from (view_y - 5, view_x - 14) on.
 * Each cell is drawn from the last level back to view_z, or back to level 0
 * when layer_view_mode is 2. For draw_map_cell, mark_plane ..
 * map_at_cell point at the cell and level in the map planes and in the view
 * planes. The next cell of a row lies 16 pixels right and 8 down, the next
 * row 16 left and 8 down.
 */
void draw_view_window(void)
{
    short col;
    short y;
    short x;
    short level;
    short top;
    unsigned char *plane_2;
    short j;
    long *map_cell;
    unsigned char *source_2;
    int cell;
    short i;
    short lowest;
    short row;
    unsigned char *source;
    unsigned char *plane;
    short *plane_3;
    unsigned char *seen;

    clip_left = 0;
    clip_right = WINDOW_WIDTH;
    clip_top = 0;
    clip_bottom = WINDOW_HEIGHT;
    if (layer_view_mode == 2) {
        lowest = 0;
    } else {
        lowest = view_z;
    }
    row = view_y - 5;
    y = FIRST_Y;
    col = view_x - 14;
    x = FIRST_X;
    build_view_planes(row, col);
    cell = (grid_levels - 1) * level_cells + (row * grid_width + col);
    map_cell = map + cell;
    source = source_map + cell;
    source_2 = source_map_2 + cell;
    seen = seemap + cell;
    cell = (grid_levels - 1) * LEVEL_CELLS;
    plane = unit_plane + cell;
    plane_2 = item_plane + cell;
    plane_3 = level_cell_table + cell;
    for (i = 0; i < GRID_CELLS; i++) {
        for (j = 0; j < GRID_CELLS; j++) {
            if (x < clip_right && x > clip_left - MARGIN_X) {
                top = y + (grid_levels - 1 - view_z) * LEVEL_HEIGHT;
                map_at_cell = map_cell;
                source_cell = source;
                source_2_cell = source_2;
                seen_cell = seen;
                entry_plane = plane;
                slot_plane = plane_2;
                mark_plane = plane_3;
                for (level = grid_levels - 1; level >= lowest; level--) {
                    if (top < clip_bottom && top > clip_top - MARGIN_TOP) {
                        draw_map_cell(top, x, row, col, level);
                    }
                    top -= LEVEL_HEIGHT;
                    map_at_cell -= level_cells;
                    source_cell -= level_cells;
                    source_2_cell -= level_cells;
                    seen_cell -= level_cells;
                    entry_plane -= LEVEL_CELLS;
                    slot_plane -= LEVEL_CELLS;
                    mark_plane -= LEVEL_CELLS;
                }
            }
            y += STEP_Y;
            x += STEP_X;
            col++;
            map_cell++;
            source++;
            source_2++;
            seen++;
            plane++;
            plane_2++;
            plane_3++;
        }
        row++;
        col -= GRID_CELLS;
        y -= (GRID_CELLS - 1) * STEP_Y;
        x -= (GRID_CELLS + 1) * STEP_X;
        cell = grid_width - GRID_CELLS;
        map_cell += cell;
        source += cell;
        source_2 += cell;
        seen += cell;
    }
}
