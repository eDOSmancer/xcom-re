#include "game.h"

#define SCREEN_WIDTH 320
#define TILE_SIDE 4
#define TILE_BYTES 16

/*
 * @00042e50: copy one 4x4 tile from the tile table to the screen at dst.
 * Pixel 0 is transparent: the screen keeps what is under it. The rows of
 * the tile are SCREEN_WIDTH bytes apart on the screen.
 */
void draw_tile(char *dst, unsigned short tile)
{
    char *src = scang_tiles + tile * TILE_BYTES;
    short row;
    short col;

    for (row = 0; row < TILE_SIDE; row++) {
        for (col = 0; col < TILE_SIDE; dst++, src++, col++) {
            if (*src != 0) {
                *dst = *src;
            }
        }
        dst += SCREEN_WIDTH - TILE_SIDE;
    }
}
