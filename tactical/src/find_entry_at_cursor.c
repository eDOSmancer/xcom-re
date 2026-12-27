#include "game.h"

#define TILE_UNITS      16      /* x and y positions are in 16ths of a cell */
#define LEVEL_UNITS     24      /* the level position is in 24ths */
#define GROUP_SIZE      4       /* entries checked from the facing group */
#define MODE_GROUP      5       /* mode that searches the group of entries */

/*
 * @00045ab0: test whether the cursor (cursor_x, cursor_y,
 * cursor_z) is on the position given by point_x, point_y and
 * point_z. For mode 5 the search goes through the group of four
 * entries that the current entry (cursor_entry) selects by its facing, and
 * stops at the first entry with the position. Other modes test the position
 * against the mode in cursor_tile_type. Returns 1 if the position is found,
 * otherwise 0 (the callee leaves edx at 0).
 * cursor_entry is left at the entry where the search stopped.
 */
short find_entry_at_cursor(short kind)
{
    short found;
    short i;

    trace_shot_path(0);
    found = 0;
    if (kind == MODE_GROUP) {
        if (hit_unit != 0) {
            if (point_x / TILE_UNITS == cursor_x
                && point_y / TILE_UNITS == cursor_y
                && point_z / LEVEL_UNITS == cursor_z) {
                found = 1;
            } else if (found == 0) {
                if (cursor_entry->in_group != 0) {
                    /* i is reused: first the facing, then the counter */
                    i = cursor_entry->part;
                    cursor_entry -= i;
                    for (i = 0; i < GROUP_SIZE; i++) {
                        if (point_x / TILE_UNITS
                                == cursor_entry->x
                            && point_y / TILE_UNITS
                                == cursor_entry->y
                            && point_z / LEVEL_UNITS
                                == cursor_entry->level) {
                            found = 1;
                            break;
                        }
                        cursor_entry++;
                    }
                }
            }
        }
    } else if (hit_terrain != 0
        && point_x / TILE_UNITS == cursor_x
        && point_y / TILE_UNITS == cursor_y
        && point_z / LEVEL_UNITS == cursor_z
        && kind == cursor_tile_type) {
        found = 1;
    }
    return found;
}
