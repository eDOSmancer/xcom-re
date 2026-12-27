#include "game.h"

/*
 * @00041bb0: clear the first 21 entries of record_index, copy the first
 * byte of each 4-byte record of route_steps into it up to route_last_index,
 * then store route_cost in best_route_cost.
 */
void copy_record_bytes_to_table(void)
{
    short i;
    int value;
    unsigned char *src;

    src = route_steps;
    for (i = 0; i < 0x15; i++) {
        record_index[i] = 0;
    }
    for (i = 0; i <= route_last_index; i++, src += 4) {
        value = *src;
        record_index[i] = value;
    }
    best_route_cost = route_cost;
}
