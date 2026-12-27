#include "game.h"

#define SCREEN_WIDTH 320
#define TILE_SIZE 16
#define TILE_BYTES (TILE_SIZE * TILE_SIZE)

/*
 * @00020260: draw one 16x16 tile from the tile table into the screen
 * buffer at dst, 320 bytes a row. Colour 0 is transparent: those pixels
 * keep what is already on the screen.
 */
void draw_tile_masked(char *dst, short tile)
{
    char *src;
    short row;
    short col;

    src = detblob_tiles + tile * TILE_BYTES;
    for (row = 0; row < TILE_SIZE; row++) {
        for (col = 0; col < TILE_SIZE; col++) {
            if (*src != 0) {
                *dst = *src;
            }
            dst++;
            src++;
        }
        dst += SCREEN_WIDTH - TILE_SIZE;
    }
}
