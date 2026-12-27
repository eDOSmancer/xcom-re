#include "game.h"

#define RECORD_SIZE 24
#define MAX_CANDIDATES 10
#define WALK_RANGE 20
#define NEAR 30           /* closer than this counts for a record */

/*
 * An empty function: the original starts a new block of instructions at the
 * top of several functions of this file, as an expanded function without
 * parameters does. That it was a debugging hook is inferred.
 */
static void debug_hook(void)
{
}


/*
 * Return the entry with the given number.
 */
static struct entry14 *entry_at(short index)
{
    debug_hook();
    return &entries[index];
}


/*
 * @0001bec0: choose one of the 24-byte records of route_records for the
 * entry with the given index. A first pass collects the records that the
 * entry can reach (up to 7, or up to 3 when DAT_00075722 is 0); a second
 * pass scores each of them with a random part, count_sector_entries and the
 * distances from the origin and from the entry, and returns the best one.
 * Returns -1 when no record qualifies.
 */
short pick_record_for_entry(short who)
{
    short candidate[MAX_CANDIDATES] = {
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
    };
    short best = -1;
    unsigned char *record = route_records;
    struct entry14 *entry;
    short count;
    short k;
    short best_score;
    short ok;
    short i;
    short score;
    short rec;

    debug_hook();
    entry = entry_at(who);
    count = 0;
    for (i = 0; i < route_count; i++, record += RECORD_SIZE) {
        setup_line(record[1], record[0], entry->x, entry->y);
        setup_ramp(record[1], record[0], record[2],
                   entry->x, entry->y, entry->level);
        if (walk_to_target(record[1], record[0], record[2],
                           entry->x, entry->y, entry->level,
                           WALK_RANGE) == 0) {
            continue;
        }
        if (DAT_00075722 == 0 && DAT_00075724 != 0) {
            current_y = record[0];
            current_x = record[1];
            current_z = record[2];
            if (current_entry->in_group) {
                find_path_2x2(entry->y, entry->x, entry->level);
            } else {
                find_path(entry->y, entry->x, entry->level);
            }
            ok = find_neighbour_entry(entry->y, entry->x,
                                      entry->level);
            current_y = current_entry->y;
            current_x = current_entry->x;
            current_z = current_entry->level;
        } else {
            ok = place_entry_on_screen(entry, record[0], record[1],
                                       record[2]);
        }
        if (ok != 0) {
            candidate[count] = i;
            count++;
            if (count == 7) {
                break;
            }
            if (DAT_00075722 == 0 && count == 3) {
                break;
            }
        }
    }
    if (count != 0) {
        best_score = -50;
        for (k = 0; k < count; k++) {
            rec = candidate[k];
            record = &route_records[rec * RECORD_SIZE];
            score = random_upto(20);
            score -= count_sector_entries(record[1], record[0],
                                          record[2]) * 20;
            i = setup_line_and_sum(current_x, current_y,
                                   record[1], record[0]);
            if (i < NEAR) {
                score += NEAR - i;
            }
            i = setup_line_and_sum(record[1], record[0],
                                   entry->x, entry->y);
            if (i < NEAR) {
                score += NEAR - i;
            }
            if (no_counted_unit(rec, who) != 0) {
                score += 40 - current_unit->aggression * 5;
            }
            if (score > best_score) {
                best = rec;
                best_score = score;
            }
        }
    }
    return best;
}
