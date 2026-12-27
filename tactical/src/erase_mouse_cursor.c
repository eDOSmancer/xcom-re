#include "game.h"

/* @000102f0: erase the cursor, if there is a mouse (mouse_off is 0). */
void erase_mouse_cursor(void)
{
    if (mouse_off == 0) {
        erase_cursor();
    }
}
