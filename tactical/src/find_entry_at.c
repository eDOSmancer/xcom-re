#include "game.h"

/*
 * @00039160: look for the map entry at (y, x, z) that has is_active set. The
 * search pointer is the global found_entry, so it ends on the entry found
 * (or at the end of the table when none matches); found_index gets its
 * index. Returns 1 when the entry's side equals active_side, 2 when
 * the entry has bit 0 set or the unit under the cursor is marked, and 0
 * otherwise.
 */
short find_entry_at(short y, short x, short z)
{
    short i;
    short result = 0;

    found_entry = entries;
    for (i = 0; i < 80; i++) {
        if (found_entry->is_active && y == found_entry->y
                && x == found_entry->x
                && found_entry->level == z) {
            if (found_entry->side == active_side) {
                found_index = i;
                result = 1;
                break;
            }
            if (found_entry->taken_over
                    || (DAT_00073a46 != 0 && current_entry->side == 1)) {
                result = 2;
            }
            found_index = i;
            break;
        }
        found_entry++;
    }
    return result;
}
