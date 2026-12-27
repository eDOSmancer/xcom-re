#include "game.h"

/*
 * @0001cae0: pick a random map entry that can be reached. An entry counts
 * when its is_active is set, its side is not 1, it is not a secondary of a
 * group, and its turns_counted does not exceed the unit's memory_turns. Each
 * counting entry scores a random roll up to 20 minus the cost of the line to
 * it; the entry with the highest score is returned, or -1 when none counts.
 */
short pick_reachable_entry(void)
{
    short i;
    short best;
    short best_score;
    struct entry14 *entry;
    short score;

    best = -1;
    best_score = -100;
    for (i = 0, entry = entries; i < 80; i++, entry++) {
        if (entry->is_active != 0 && entry->side != 1 &&
            (entry->in_group == 0 || entry->part == 0) &&
            current_unit->memory_turns >= entry->turns_counted) {
            score = random_upto(20) - setup_line_and_sum(current_x,
                current_y, entry->x, entry->y);
            if (score > best_score) {
                best_score = score;
                best = i;
            }
        }
    }
    return best;
}
