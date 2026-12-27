#include "game.h"

#define ENTRY_COUNT 80
#define RANGE_DIVISOR 5    /* the range is divided by this for the line test */
#define STEP_LIMIT 20      /* steps that walk_to_target may take */

/*
 * @00019d20: weigh what a hit on cell (x, y, z) would reach: every active
 * entry on level z that the current unit still remembers, or that is on side
 * 1, and that stands on the cell or within range / 5 of it with a free way.
 * Side 1 takes 2 off the total, any other side adds 1.
 */
short weigh_entries_in_range(short x, short y, short z, short range)
{
    short total;
    short i;
    short limit;
    short found;
    struct entry14 *entry;

    total = 0;
    limit = range / RANGE_DIVISOR;
    for (i = 0, entry = entries; i < ENTRY_COUNT; i++, entry++) {
        if (entry->is_active != 0
                && (current_unit->memory_turns >= entry->turns_counted
                || entry->side == 1)
                && entry->level == z) {
            found = 0;
            if (entry->y == x && entry->x == y && entry->level == z) {
                found = 1;
            } else if (setup_line_and_sum(y, x, entry->x, entry->y)
                    <= limit) {
                setup_line(y, x, entry->x, entry->y);
                setup_ramp(y, x, z, entry->x, entry->y, entry->level);
                if (walk_to_target(y, x, z, entry->x, entry->y,
                        entry->level, STEP_LIMIT) != 0) {
                    found = 1;
                }
            }
            if (found != 0) {
                if (entry->side != 1) {
                    total++;
                } else {
                    total -= 2;
                }
            }
        }
    }
    return total;
}
