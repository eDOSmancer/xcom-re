#include "game.h"

#define BLOCK_ROWS 14   /* rows of the block */
#define BLOCK_COLS 13   /* bytes in one row of the block */
#define SCREEN_ROW 320  /* bytes from one screen row to the next */

/*
 * @00025f30: fill a BLOCK_COLS x BLOCK_ROWS block at dst on the screen. Each
 * byte is base plus its entry of arrow_up_shades, read in order; when alt is
 * not zero the entries come from arrow_down_shades instead.
 */
void fill_offset_block(unsigned char *dst, unsigned char base,
    unsigned char alt)
{
    unsigned char *offset;
    unsigned char row;
    unsigned char col;

    offset = arrow_up_shades;
    if (alt != 0) {
        offset = arrow_down_shades;
    }
    for (row = 0; row < BLOCK_ROWS; row++) {
        for (col = 0; col < BLOCK_COLS; col++) {
            *dst = base + *offset;
            offset++;
            dst++;
        }
        dst += SCREEN_ROW - BLOCK_COLS;
    }
}
