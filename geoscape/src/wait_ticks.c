#include "game.h"

/* @00010630: wait until more than `ticks` timer ticks have gone by. */
void wait_ticks(unsigned int ticks)
{
    unsigned int start;

    start = tick_count;
    ticks += start;
    while (ticks >= tick_count) {
    }
}
