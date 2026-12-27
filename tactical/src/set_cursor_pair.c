#include "game.h"

/* @00010470: set the pair cursor_hotspot_x and cursor_hotspot_y. */
void set_cursor_pair(int first, int second)
{
    cursor_hotspot_x = first;
    cursor_hotspot_y = second;
}
