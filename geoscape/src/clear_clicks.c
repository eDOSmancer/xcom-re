#include "game.h"

/* @000104d0: forget the clicks not yet read, of both buttons. */
void clear_clicks(void)
{
    left_clicks = 0;
    right_clicks = 0;
}
