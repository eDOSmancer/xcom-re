#include "game.h"

/*
 * @00037a70: wait until the flag mouse_button is cleared. The flag is
 * volatile: it changes outside this function.
 */
void wait_for_flag(void)
{
    while (mouse_button != 0) {
        ; /* VOID */
    }
}
