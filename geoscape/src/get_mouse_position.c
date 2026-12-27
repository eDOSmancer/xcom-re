#include "game.h"

/* @00010610: store the mouse position in *x and *y. */
void get_mouse_position(int *x, int *y)
{
    *x = mouse_x;
    *y = mouse_y;
}
