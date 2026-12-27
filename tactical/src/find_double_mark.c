#include "game.h"

#define ENTRIES 80
#define PARTS 4          /* entries that belong to one large object */

/*
 * @0002c1a0: 1 if one of the grouped active entries has parts at both
 * places (first_0, first_1) and (second_0, second_1) of the level. A group
 * that was looked at is skipped as a whole. The last group can read past
 * the end of the table.
 */
short find_double_mark(short first_0, short first_1, short second_0,
    short second_1, short level)
{
    short found = 0;
    struct entry14 *mark;
    short part;
    short matches;
    short i;

    mark = entries;
    for (i = 0; i < ENTRIES; i++, mark++) {
        if (mark->is_active != 0 && mark->in_group != 0) {
            matches = 0;
            for (part = 0; part < PARTS; part++) {
                if (mark[part].level == level) {
                    if (mark[part].x == first_1
                        && mark[part].y == first_0) {
                        matches++;
                    }
                    if (mark[part].x == second_1
                        && mark[part].y == second_0) {
                        matches++;
                    }
                }
            }
            mark += PARTS - 1;
            i += PARTS - 1;
            if (matches >= 2) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
