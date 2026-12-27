#include "game.h"

/*
 * @00037a40: start the counters of kinds 1 and 2, then clear the two
 * words right_clicks_taken and left_clicks_taken that follow them.
 */
void init_counters(void)
{
    take_counter(1);
    take_counter(2);
    left_clicks_taken = 0;
    right_clicks_taken = 0;
}
