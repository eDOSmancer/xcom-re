#include "game.h"

#define GRID_CELLS 29          /* the view planes hold 29 x 29 cells a level */
#define LEVEL_CELLS (GRID_CELLS * GRID_CELLS)
#define LEVEL_HEIGHT 24         /* pixels */
#define NO_ENTRY 0xff
#define FULL_DARK 16

/*
 * @0003e240: draws a list of cells, moved by (d_row, d_col), on the given
 * level. The screen position follows from the distance to the origin of the
 * view (view_y, view_x) and from how many levels the cells lie below the
 * selected one (view_z). mark_plane .. map_at_cell are left pointing at
 * the cell in the map planes and in the view planes for the drawing routines.
 * A cell with draw_unit set gets the unit that stands on it, in the darker
 * of its two shades, or fully dark when seemap says that the cell is not
 * seen; any other cell is drawn whole by draw_map_cell.
 */
void draw_cell_list(struct cell_ref *list, short count, short d_row,
        short d_col, short level)
{
    short shade;
    short col;
    short y;
    short row;
    short i;
    short dr;
    short seen;
    struct entry14 *entry;
    int cell;
    short dc;
    short x;

    for (i = 0; i < count; i++, list++) {
        row = d_row + list->row;
        col = d_col + list->col;
        dr = row - view_y;
        dc = col - view_x;
        y = (dr + dc) * 8 - 32;
        x = 288 - dr * 16 + dc * 16;
        if (level < view_z) {
            switch (view_z - level) {
            case 1:
                y -= LEVEL_HEIGHT;
                break;
            case 2:
                y -= 2 * LEVEL_HEIGHT;
                break;
            case 3:
                y -= 3 * LEVEL_HEIGHT;
                break;
            }
        }
        cell = level * level_cells + row * grid_width + col;
        map_at_cell = map + cell;
        source_cell = source_map + cell;
        source_2_cell = source_map_2 + cell;
        seen_cell = seemap + cell;
        cell = level * LEVEL_CELLS + (row - view_y + 5) * GRID_CELLS
                + col - view_x + 14;
        entry_plane = unit_plane + cell;
        slot_plane = item_plane + cell;
        mark_plane = level_cell_table + cell;
        if (list->draw_unit != 0) {
            if (col >= 0 && col < grid_width && row >= 0
                    && row < grid_height) {
                entry = &entries[*entry_plane];
                if (*entry_plane != NO_ENTRY) {
                    seen = *seen_cell;
                    if (seen > 3) {
                        shade = *source_cell;
                        if (shade > *source_2_cell) {
                            shade = *source_2_cell;
                        }
                    } else {
                        shade = FULL_DARK;
                    }
                    if (entry->in_group) {
                        draw_unit_by_kind(entry->source, y, x, 0, shade,
                                entry->part);
                    } else {
                        draw_unit_by_kind(entry->source, y, x, 0, shade, 0);
                    }
                }
            }
        } else {
            if (list->flag_04 != 0) {
                first_layer = 1;
            }
            draw_map_cell(y, x, row, col, level);
            first_layer = 0;
        }
    }
}
