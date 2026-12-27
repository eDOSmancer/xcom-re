#include "game.h"

/*
 * @00025f00: add the pair (x, y) to the table mark_pos of up to four
 * entries. A pair that does not fit is dropped.
 */
void add_pair(short x, short y)
{
    int index;

    if (mark_count < 4) {
        index = mark_count;
        mark_pos[index].x = x;
        mark_count = mark_count + 1;
        mark_pos[index].y = y;
    }
}
