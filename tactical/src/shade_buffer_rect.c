#include "game.h"

#define SCREEN_WIDTH 320
#define LEVEL_BASE 9     /* a pixel becomes 2 * shade + 9 - pixel */

/*
 * @00037690: mirror the colours of one rectangle of the screen buffer,
 * taken from the table by index: each pixel becomes 2 * shade + LEVEL_BASE
 * minus its old value. A second call restores the picture. The twin of
 * shade_screen_rect.
 */
void shade_buffer_rect(short index)
{
    short left;
    short col;
    short skip;
    short top;
    short old;
    short row;
    unsigned char shade;
    short bottom;
    unsigned char *pixel;
    short right;

    top = click_boxes[index].top;
    left = click_boxes[index].left;
    bottom = click_boxes[index].bottom;
    right = click_boxes[index].right;
    shade = click_boxes[index].shade;
    skip = SCREEN_WIDTH - right + left;
    pixel = screen;
    pixel += top * SCREEN_WIDTH + left;
    for (row = top; row < bottom; row++) {
        for (col = left; col < right; col++) {
            old = *pixel;
            *pixel = shade * 2 + LEVEL_BASE - old;
            pixel++;
        }
        pixel += skip;
    }
}
