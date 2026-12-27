#include "game.h"

/*
 * @0001cba0: count the entries of entries that are shown at the current
 * mode active_side and whose turns_counted is not above the memory_turns of the
 * unit current_unit. Returns the count.
 */
unsigned short count_visible_entries(void)
{
    short i;
    short count = 0;
    struct entry14 *entry = entries;

    for (i = 0; i < 80; i++) {
        if (entry->is_active != 0 &&
            ((entry->side == 0 && active_side == 1) ||
             (active_side == 2 && entry->side == 1)) &&
            (entry->in_group == 0 || entry->part == 0) &&
            current_unit->memory_turns >= entry->turns_counted) {
            count++;
        }
        entry++;
    }
    return count;
}
