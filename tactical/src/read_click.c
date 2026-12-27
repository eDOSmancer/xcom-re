#include "game.h"

#define LEFT_BUTTON 1
#define RIGHT_BUTTON 2

/*
 * @000104f0: read a click of `button` if there is one: returns 1 and stores
 * where it was. Without a click it returns 0 and stores the present mouse
 * position. x and y may be NULL.
 */
short read_click(short button, int *x, int *y)
{
    if (button == LEFT_BUTTON && left_clicks != 0) {
        if (x != NULL) {
            *x = click_x;
        }
        if (y != NULL) {
            *y = click_y;
        }
        left_clicks = 0;
        return 1;
    }
    if (button == RIGHT_BUTTON && right_clicks != 0) {
        if (x != NULL) {
            *x = click_x;
        }
        if (y != NULL) {
            *y = click_y;
        }
        right_clicks = 0;
        return 1;
    }
    if (x != NULL) {
        *x = mouse_x;
    }
    if (y != NULL) {
        *y = mouse_y;
    }
    return 0;
}
