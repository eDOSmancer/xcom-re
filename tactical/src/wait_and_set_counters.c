#include "game.h"

/*
 * @000292d0: wait while the busy flag mouse_button (changed by the interrupt
 * code) is set, then take counter 1 into left_clicks_taken, and counter 2,
 * which is dropped; both words are then cleared.
 */
void wait_and_set_counters(void)
{
    while (mouse_button != 0)
        ; /* VOID */
    left_clicks_taken = take_counter(1);
    take_counter(2);
    left_clicks_taken = 0;
    right_clicks_taken = 0;
}
