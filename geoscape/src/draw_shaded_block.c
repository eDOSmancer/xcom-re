#include "game.h"

#define BLOCK_ROWS 14
#define BLOCK_COLS 13
#define SCREEN_STRIDE 320 /* bytes per row of the screen buffer */

/*
 * @0001ca50: draw a block of 13 x 14 pixels with its top left corner at
 * (column, row) of the screen buffer. A source byte is a shade from 0 to 4
 * that is added to `shade`; with `invert` the light and dark shades change
 * places. Leaves shadow_cursor at the row below the block.
 */
void draw_shaded_block(unsigned char *src, unsigned char shade, short row,
                       short column, short invert)
{
    short x;
    short y;

    shadow_cursor = shadow_screen + row * SCREEN_STRIDE + column;
    for (y = 0; y < BLOCK_ROWS; y++) {
        for (x = 0; x < BLOCK_COLS; x++) {
            if (invert != 0) {
                *shadow_cursor = shade + 4 - *src;
            } else {
                *shadow_cursor = shade + *src;
            }
            src++;
            shadow_cursor++;
        }
        shadow_cursor += SCREEN_STRIDE - BLOCK_COLS;
    }
}
