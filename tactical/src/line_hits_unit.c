#include "game.h"

#define LEVEL_TOP 23     /* 0x17: lines are counted down from here */

/*
 * @00023840: tells whether a line of the level hits the body of the unit of
 * entries[index]. The body begins at base_height - height and is stand_height
 * high, or kneel_height when the unit kneels. For a hit hit_zone becomes
 * 3 in the lowest four tenths of the body, 2 up to eight tenths and 1 above.
 * Returns 1 for a hit.
 */
short line_hits_unit(short line, short index)
{
    struct entry14 *entry;
    struct battle_unit *unit;
    short start;
    short end;
    short found;

    found = 0;
    line = LEVEL_TOP - line;
    entry = &entries[index];
    unit = entry->source;
    start = unit->base_height - unit->height;
    if (unit->is_kneeling != 0) {
        end = start + unit->kneel_height;
    } else {
        end = start + unit->stand_height;
    }
    if (line >= start && line <= end) {
        found = 1;
    }
    if (found != 0) {
        hit_zone = (line - start) * 10 / (end - start);  /* tenths */
        if (hit_zone <= 4) {
            hit_zone = 3;
        } else if (hit_zone <= 8) {
            hit_zone = 2;
        } else {
            hit_zone = 1;
        }
    }
    return found;
}
