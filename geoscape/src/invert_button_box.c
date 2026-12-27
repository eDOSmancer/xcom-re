#include "game.h"

/*
 * @0003a370: invert the pixels of one screen region from table entry
 * `entry`. Each pixel becomes 2 * shade + 4 minus its old value. Empty
 * regions (top >= bottom or left >= right) change nothing. The screen is
 * 320 bytes per row.
 */
void invert_button_box(short entry)
{
    short top;
    short left;
    short bottom;
    short right;
    short y;
    short x;
    short skip;
    unsigned char shade;
    unsigned char *pix;
    short old;

    top = button_boxes[entry].top;
    left = button_boxes[entry].left;
    bottom = button_boxes[entry].bottom;
    right = button_boxes[entry].right;
    shade = button_boxes[entry].shade;
    skip = 320 - right + left;
    pix = &vga_mem[top * 320 + left];
    for (y = top; y < bottom; y++) {
        for (x = left; x < right; x++) {
            old = *pix;
            *pix = shade * 2 + 4 - old;
            pix++;
        }
        pix += skip;
    }
}
