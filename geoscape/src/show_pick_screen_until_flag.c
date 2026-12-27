#include "game.h"

/*
 * @000281e0: shows the screen of soldier_list_panel through run_list_screen
 * and
 * waits for the flag until picked_button is set. The third argument of the
 * callback is 0 the first time and the value of list_first_row read before
 * each later wait. A pick other than -1 goes to run_soldier_screen with the
 * argument after each wait.
 */
void show_pick_screen_until_flag(short arg)
{
    short first = 0;

    do {
        run_list_screen(soldier_list_panel, arg, first);
        first = list_first_row;
        while (mouse_button != 0)
            ; /* VOID */
        if (picked_item != -1) {
            run_soldier_screen(picked_item, arg);
        }
    } while (picked_button == 0);
}
