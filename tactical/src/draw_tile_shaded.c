#include "game.h"

#define SCREEN_WIDTH 320
#define TILE_SIDE 4
#define TILE_BYTES 16
#define LOW_NIBBLE 0x0f
#define HIGH_NIBBLE 0xf0
#define DARKEST 0x0f

/*
 * @00042e90: copy one 4x4 tile to the screen at dst, darker by shade.
 * Pixel 0 is transparent. The low nibble of a colour is its place in a
 * ramp: it grows by shade (negative shades count as 0), and a pixel that
 * would leave its ramp becomes DARKEST. Tile 0 is a block of DARKEST.
 */
void draw_tile_shaded(char *dst, unsigned short tile, signed char shade)
{
    char *src;
    unsigned char row;
    unsigned char col;
    unsigned char pixel;
    unsigned char low;
    unsigned char high;

    if (tile != 0) {
        src = (char *)(tile * TILE_BYTES + (int)scang_tiles);
        if (shade < 0) {
            shade = 0;
        }
        for (row = 0; row < TILE_SIDE; row++) {
            for (col = 0; col < TILE_SIDE; col++) {
                if (*src != 0) {
                    pixel = *src;
                    low = pixel & LOW_NIBBLE;
                    low += shade;
                    high = pixel & HIGH_NIBBLE;
                    if ((low & HIGH_NIBBLE) != 0) {
                        *dst = DARKEST;
                    } else {
                        high += low;
                        *dst = high;
                    }
                }
                src++;
                dst++;
            }
            dst += SCREEN_WIDTH - TILE_SIDE;
        }
    } else {
        for (row = 0; row < TILE_SIDE; row++) {
            for (col = 0; col < TILE_SIDE; col++) {
                *dst++ = DARKEST;
            }
            dst += SCREEN_WIDTH - TILE_SIDE;
        }
    }
}
