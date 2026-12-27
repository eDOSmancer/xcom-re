#include "game.h"

/*
 * @00034540: shows the picture 1 with palette set 1, then runs the draw
 * callback list_promoted_soldiers through run_list_screen and waits for the
 * flag
 * until picked_button is set. The third argument of the callback is 0 the
 * first time and the value of list_first_row read before each later wait.
 */
void show_picture_until_flag(void)
{
    short arg = 0;

    load_background_picture(1);
    load_palette_set(1);
    set_palette_set(1);
    do {
        run_list_screen(list_promoted_soldiers, 0, arg);
        arg = list_first_row;
        wait_for_flag();
    } while (picked_button == 0);
}
