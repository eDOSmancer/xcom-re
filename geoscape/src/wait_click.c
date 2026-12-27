#include <conio.h>
#include "game.h"

#define LEFT_BUTTON 1
#define RIGHT_BUTTON 2

/*
 * @00010580: wait for a click of the left (1) or right (2) button, or for a
 * key press. A click that was read stores its place in *x and *y (either may
 * be NULL) and clears its counter: returns 1. If a key comes first the key
 * is left in the buffer and the function returns 0. Any other button
 * returns 1 at once.
 */
short wait_click(short button, int *x, int *y)
{
    if (button == LEFT_BUTTON) {
        while (left_clicks == 0 && kbhit() == 0)
            ; /* VOID */
        if (left_clicks != 0) {
            if (x != NULL) {
                *x = click_x;
            }
            if (y != NULL) {
                *y = click_y;
            }
            left_clicks = 0;
            return 1;
        }
        return 0;
    } else if (button == RIGHT_BUTTON) {
        while (right_clicks == 0 && kbhit() == 0)
            ; /* VOID */
        if (right_clicks != 0) {
            if (x != NULL) {
                *x = click_x;
            }
            if (y != NULL) {
                *y = click_y;
            }
            right_clicks = 0;
            return 1;
        }
        return 0;
    }
    return 1;
}
