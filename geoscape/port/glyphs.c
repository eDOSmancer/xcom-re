/* flags: -4r -oaxet -s */
#include "game.h"
#include "text.h"

/*
 * Letters of the two fonts, drawn straight into a picture 320 bytes wide.
 * A glyph has one byte per pixel; 0 is transparent, any other value is
 * added to the colour (modulo 256) to give the pixel.
 */

#define SCREEN_WIDTH    320
#define SMALL_WIDTH     8
#define SMALL_HEIGHT    9
#define LARGE_SIZE      16


static void draw_glyph_block(unsigned char *glyph, unsigned char *target,
                             int colour, int width, int height)
{
    int row;
    int column;

    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            if (*glyph != 0) {
                *target = (unsigned char)(*glyph + colour);
            }
            glyph++;
            target++;
        }
        target += SCREEN_WIDTH - width;
    }
}


/* @000139f7: a glyph of 8 by 9 pixels */
void draw_small_glyph(void *glyph, void *target, int colour)
{
    draw_glyph_block(glyph, target, colour, SMALL_WIDTH, SMALL_HEIGHT);
}


/* @00013a31: a glyph of 16 by 16 pixels */
void draw_large_glyph(void *glyph, void *target, int colour)
{
    draw_glyph_block(glyph, target, colour, LARGE_SIZE, LARGE_SIZE);
}
