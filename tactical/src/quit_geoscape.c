#include <stdlib.h>
#include "game.h"

/*
 * @000452f0: leave the geoscape: stop the timer and the mouse cursor, call
 * wait_retrace with 1, go back to text mode and exit with code 0.
 */
void quit_geoscape(void)
{
    stop_timer_and_cursor();
    wait_retrace(1);
    set_text_mode();
    exit(0);
}
