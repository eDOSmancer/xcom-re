#include "game.h"

/*
 * @00017fa0: shows palette set 2 and waits for the flag. While the pick is
 * not -1 the screen is cleared and pick_screen_pass runs on screen_pick; a
 * new pick replaces screen_pick. Then palette set 1 is shown, the counters
 * are reset and time_steps_left and time_scale are set to 1.
 */
void run_pick_loop(void)
{
    short pick;

    pick = screen_pick;
    set_palette_set(2);
    wait_for_flag();
    while (pick != -1) {
        clear_screen(1);
        pick = pick_screen_pass(screen_pick);
        if (pick != -1) {
            screen_pick = pick;
        }
    }
    set_palette_set(1);
    box_count = 0;
    time_steps_left = 1;
    time_scale = 1;
    init_counters();
}
