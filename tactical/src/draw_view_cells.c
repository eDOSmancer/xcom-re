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
#define MARGIN_BOTTOM 20

/*
 * @0003fe60: draws the map cells inside the clip area, as draw_view_window
 * does, but with the picture moved by (d_y, d_x) pixels. It leaves the clip
 * area and the view planes as they are, and also draws cells that begin less
 * than 20 pixels below the clip area.
 */
void draw_view_cells(short d_y, short d_x)
{
    short i;
    short y;
    unsigned char *seen;
    short top;
    short lowest;
    short x;
    short row;
    short level;
    int plane_cell;
    int skip;
    short *plane_3;
    short j;
    long *map_cell;
    unsigned char *source_2;
    int cell;
    unsigned char *source;
    unsigned char *plane_2;
    short col;
    unsigned char *plane;

    if (layer_view_mode == 2) {
        lowest = 0;
    } else {
        lowest = view_z;
    }
    row = view_y - 5;
    col = view_x - 14;
    y = FIRST_Y + d_y;
    x = FIRST_X + d_x;
    cell = grid_width * row + (grid_levels - 1) * level_cells + col;
    map_cell = &map[cell];
    source = source_map + cell;
    source_2 = source_map_2 + cell;
    seen = seemap + cell;
    plane_cell = (grid_levels - 1) * LEVEL_CELLS;
    plane = unit_plane + plane_cell;
    plane_2 = item_plane + plane_cell;
    plane_3 = level_cell_table + plane_cell;
    for (i = 0; i < GRID_CELLS; i++) {
        for (j = 0; j < GRID_CELLS; j++) {
            if (x < clip_right && x > clip_left - MARGIN_X) {
                top = (grid_levels - 1 - view_z) * LEVEL_HEIGHT + y;
                map_at_cell = map_cell;
                source_cell = source;
                source_2_cell = source_2;
                seen_cell = seen;
                entry_plane = plane;
                slot_plane = plane_2;
                mark_plane = plane_3;
                for (level = grid_levels - 1; level >= lowest; level--) {
                    if (top < clip_bottom + MARGIN_BOTTOM
                            && top > clip_top - MARGIN_TOP) {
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
        skip = grid_width - GRID_CELLS;
        map_cell += skip;
        source += skip;
        source_2 += skip;
        seen += skip;
    }
}
