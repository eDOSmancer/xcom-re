#include "game.h"

#define SCREEN_WIDTH 320
#define LEVEL_BASE 9     /* a pixel becomes 2 * shade + 9 minus itself */

/*
 * @000375d0: mirror the colours of one rectangle of the screen, taken from the
 * table by index: each pixel becomes 2 * shade + LEVEL_BASE minus its old
 * value. A second call restores the picture.
 */
void shade_screen_rect(short index)
{
    short top;
    short left;
    short bottom;
    short right;
    short row;
    short col;
    short skip;
    unsigned char shade;
    unsigned char *pixel;
    short old;

    top = click_boxes[index].top;
    left = click_boxes[index].left;
    bottom = click_boxes[index].bottom;
    right = click_boxes[index].right;
    shade = click_boxes[index].shade;
    skip = SCREEN_WIDTH - right + left;
    pixel = &vga_memory[top * SCREEN_WIDTH + left];
    for (row = top; row < bottom; row++) {
        for (col = left; col < right; col++) {
            old = *pixel;
            *pixel = shade * 2 + LEVEL_BASE - old;
            pixel++;
        }
        pixel += skip;
    }
}
