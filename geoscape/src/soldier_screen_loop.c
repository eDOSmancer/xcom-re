#include "game.h"

/*
 * @00040be0: shows the soldier's screen through run_list_screen with the
 * soldier as the callback's second argument, then waits for the flag. A
 * pick other than -1 opens the armour screen for that pick. The loop runs
 * until picked_button is set. The third argument of the callback is 0 the
 * first time and the value of list_first_row read before each later wait.
 */
void soldier_screen_loop(short soldier)
{
    short arg = 0;

    do {
        run_list_screen(draw_armour_list, soldier, arg);
        arg = list_first_row;
        wait_for_flag();
        if (picked_item != -1) {
            choose_soldier_armour(picked_item);
        }
    } while (picked_button == 0);
}
