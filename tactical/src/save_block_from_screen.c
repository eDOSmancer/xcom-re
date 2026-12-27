#include "game.h"

#define SCREEN_WIDTH 320
#define CLIP_ROWS 0x90      /* rows of the saved area: the map view */

/*
 * @00039ec0: saves the screen rectangle that starts at (top, left) and
 * spans height rows and width columns into block_buffer, row by row.
 */
void save_block_from_screen(short top, short left, short height,
                            short width)
{
    short y;
    short x;
    short flag;
    unsigned char *src;
    unsigned char *dst;

    dst = block_buffer;
    flag = 1;
    src = screen;

    if (top < 0) {
        height += top;
        top = 0;
        if (height <= 0) {
            flag = 0;
        }
    }
    if (left < 0) {
        width += left;
        left = 0;
        if (width <= 0) {
            flag = 0;
        }
    }
    if (height > CLIP_ROWS) {
        height = CLIP_ROWS;
    }
    if (width > SCREEN_WIDTH) {
        width = SCREEN_WIDTH;
    }
    if (top >= CLIP_ROWS || left >= SCREEN_WIDTH) {
        flag = 0;
    }
    if (flag != 0) {
        src += top * SCREEN_WIDTH + left;
        for (y = top; y < height; y++) {
            for (x = left; x < width; x++) {
                *dst = *src;
                dst++;
                src++;
            }
            src += SCREEN_WIDTH + left - width;
        }
        block_x_start = left;
        block_y_start = top;
        block_x_end = width;
        block_y_end = height;
    }
    block_valid = flag;
}
