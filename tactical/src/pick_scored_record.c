#include "game.h"

/*
 * @00019af0: for each entry of the table at entries that counts
 * (is_active set, turns_counted not above memory_turns of the unit
 * current_unit, side not 1) try the 24-byte records at route_records: a record
 * that passes walk_to_target from the entry's cell and again towards the
 * origin scores `limit` minus five times the distance from setup_line_and_sum.
 * Returns the index of the record with the highest score, or -1.
 */
short pick_scored_record(short limit)
{
    short best = -1;
    short best_score = 0;
    short i;
    short j;
    short cost;
    struct entry14 *entry;
    unsigned char *rec;
    unsigned char x;
    unsigned char z;
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char y;

    for (i = 0, entry = entries; i < 80; i++, entry++) {
        if (entry->is_active
            && current_unit->memory_turns >= entry->turns_counted
                && entry->side != 1) {
            y = entry->y;
            x = entry->x;
            z = entry->level;
            for (rec = route_records, j = 0; j < route_count;
                    j++, rec += 24) {
                a = rec[0];
                b = rec[1];
                c = rec[2];
                setup_line(b, a, x, y);
                setup_ramp(b, a, c, x, y, z);
                if (walk_to_target(b, a, c, x, y, z, 20) != 0) {
                    setup_line(b, a, current_x, current_y);
                    setup_ramp(b, a, c, current_x, current_y,
                               current_z);
                    if (walk_to_target(b, a, c, current_x,
                                     current_y, current_z,
                                     20) != 0) {
                        cost = setup_line_and_sum(b, a, entry->x,
                                                  entry->y);
                        if (limit - 5 * cost > best_score) {
                            best = j;
                            best_score = limit - cost * 5;
                        }
                    }
                }
            }
        }
    }
    return best;
}
