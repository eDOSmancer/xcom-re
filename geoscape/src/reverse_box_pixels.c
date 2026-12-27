#include "game.h"

/* Bytes per line of the screen (mode 13h). */
#define SCREEN_WIDTH 320

/*
 * @0003a430: reverse the pixels of the box button_boxes[index] on the
 * screen. The box runs from row top up to row bottom and from column left
 * up to column right, both ends excluded. Each pixel becomes 2 * level + 4
 * minus its value, level being the low byte of the last word of the record.
 */
void reverse_box_pixels(short index)
{
    unsigned char level;
    short left;
    short colour;
    short right;
    short row;
    unsigned char *pixel;
    short top;
    short col;
    short bottom;
    short skip;

    top = button_boxes[index].top;
    left = button_boxes[index].left;
    bottom = button_boxes[index].bottom;
    right = button_boxes[index].right;
    level = button_boxes[index].shade;
    skip = SCREEN_WIDTH - right + left;
    pixel = shadow_screen;
    pixel += top * SCREEN_WIDTH + left;
    for (row = top; row < bottom; row++) {
        for (col = left; col < right; pixel++, col++) {
            colour = *pixel;
            *pixel = level * 2 + 4 - colour;
        }
        pixel += skip;
    }
}
