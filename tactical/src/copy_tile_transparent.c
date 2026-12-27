#include "game.h"

/*
 * @0003f220: copy one 32 x 24 tile from the tile table into the screen at
 * dst. Each tile is 0x300 bytes; the rows of the tile are contiguous and the
 * screen stride is 320. Zero bytes are transparent and are not copied.
 */
void copy_tile_transparent(char *dst, unsigned char index)
{
    char *src;
    int row;
    int col;

    src = spicon_bitmaps + index * 0x300;
    for (row = 0; row < 24; row++) {
        for (col = 0; col < 32; col++) {
            if (*src != 0) {
                *dst = *src;
            }
            dst++;
            src++;
        }
        dst += 0x120;
    }
}
