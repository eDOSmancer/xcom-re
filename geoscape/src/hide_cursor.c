#include "game.h"

/*
 * @000102a0: hide the cursor when mouse_off and cursor_hidden are both 0.
 * Sets cursor_ack and the saved position last_mouse_x/df4 to -1, then
 * waits until cursor_ack is 0 again (it is counted down elsewhere), marks
 * the cursor as hidden (cursor_hidden = -1) and erases it.
 */
void hide_cursor(void)
{
    if (mouse_off == 0 && cursor_hidden == 0) {
        cursor_ack = -1;
        last_mouse_x = -1;
        last_mouse_y = -1;
        while (cursor_ack != 0)
            ; /* VOID */
        cursor_hidden = -1;
        erase_cursor();
    }
}
