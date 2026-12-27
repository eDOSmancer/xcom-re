#include "game.h"

#define ENTRY_COUNT 116
#define PICK_FLAG 2 /* set in flags when an entry has been picked */

/*
 * @0002f4c0: among the entries of the kind given, the ones with value below
 * 100 that are not picked yet are collected; one of them is chosen at
 * random, marked as picked, and monthly_research_points of the current row
 * goes up by 50. For show == 2 the chosen entry is passed to show_info_entry.
 */
void pick_random_entry(short kind, short show)
{
    struct info_entry *rec;
    short found[20];
    short count;
    short i;
    short chosen;

    count = 0;
    rec = up_table;
    for (i = 0; i < ENTRY_COUNT; i++) {
        if (rec->group == kind && rec->value < 100
            && (rec->flags & PICK_FLAG) == 0) {
            found[count] = i;
            count++;
        }
        rec++;
    }
    if (count != 0) {
        monthly_research_points[game_month] += 50;
        count--;
        chosen = found[random_upto(count)];
        up_table[chosen].flags |= PICK_FLAG;
        if (show == 2) {
            show_info_entry(chosen);
        }
    }
}
