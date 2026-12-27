#include "game.h"

/*
 * @0002f270: put record n into the first free of four slots at research_queue
 * (0xff is free). Nothing is done when bit 0 of the record's
 * flags_12 is set.
 */
void queue_record(short n)
{
    short slot;

    if ((research_table[n].flags_12 & 1) == 0) {
        for (slot = 0; slot < 4; slot++) {
            if (research_queue[slot] == 0xff) {
                research_queue[slot] = n;
                return;
            }
        }
    }
}
