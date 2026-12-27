#include "game.h"

#define ENTRY_COUNT 80
#define MAX_COST 100

/*
 * @0001a6a0: choose the entry that the current unit can best walk to. An
 * entry counts when it is active, was seen recently enough for the unit
 * (memory_turns) and is not of side 1. The record of route_records that is
 * nearest to it and from which it can be reached in a straight line is
 * found first; plan_path_to_record then scores the way there. Returns the
 * index of the best entry, or -1 when there is none.
 */
short choose_entry_to_approach(void)
{
    struct entry14 *entry;
    struct spawn_point *record;
    short best = -1;
    short best_score = 0;
    short i;
    short j = 0;
    short nearest;
    short least;
    short cost;
    short score;
    unsigned char x;
    unsigned char y;
    unsigned char level;
    unsigned char to_x;
    unsigned char to_level;
    unsigned char to_y;

    for (i = 0, entry = entries; i < ENTRY_COUNT; i++, entry++) {
        if (entry->is_active != 0
                && current_unit->memory_turns >= entry->turns_counted
                && entry->side != 1) {
            to_y = entry->y;
            to_x = entry->x;
            to_level = entry->level;
            record = (struct spawn_point *)route_records;
            nearest = -1;
            least = MAX_COST;
            for (j = 0; j < route_count;
                    j++, record++) {
                y = record->y;
                x = record->x;
                level = record->level;
                setup_line(x, y, to_x, to_y);
                setup_ramp(x, y, level, to_x, to_y, to_level);
                if (walk_to_target(x, y, level, to_x, to_y, to_level, 20)
                        != 0) {
                    cost = setup_line_and_sum(x, y, entry->x, entry->y);
                    if (cost < least) {
                        nearest = j;
                        least = cost;
                    }
                }
            }
            if (nearest != -1) {
                score = plan_path_to_record(nearest, i);
                if (score > best_score) {
                    best = i;
                    best_score = score;
                }
            }
        }
    }
    return best;
}
