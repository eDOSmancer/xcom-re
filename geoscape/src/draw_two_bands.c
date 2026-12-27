#include "game.h"

/* Bytes from one screen line to the next, 320 pixels wide. */
#define LINE_BYTES 320
/* The bands occupy these screen lines: row 1 to row 5. */
#define BAND_FIRST_LINE 1
/* Palette steps by which the second band is darker than the first. */
#define SHADE_STEP 4

/*
 * @00028fc0: draw two bands of five lines each, from line 1 of dst down.
 * The first band is width1 pixels wide in colour; the second follows it
 * for width2 pixels in colour - SHADE_STEP.
 */
void draw_two_bands(unsigned char *dst, unsigned char width1,
                    unsigned char width2, unsigned char colour)
{
    unsigned char *top;
    unsigned char i;

    top = dst + BAND_FIRST_LINE * LINE_BYTES;
    i = 0;
    if (width1 > 0) {
        do {
            *top++ = colour;
            top[1 * LINE_BYTES - 1] = colour;
            top[2 * LINE_BYTES - 1] = colour;
            top[3 * LINE_BYTES - 1] = colour;
            i++;
            top[4 * LINE_BYTES - 1] = colour;
        } while (i < width1);
    }

    colour -= SHADE_STEP;
    i = 0;
    if (width2 > 0) {
        do {
            *top++ = colour;
            top[1 * LINE_BYTES - 1] = colour;
            top[2 * LINE_BYTES - 1] = colour;
            top[3 * LINE_BYTES - 1] = colour;
            i++;
            top[4 * LINE_BYTES - 1] = colour;
        } while (i < width2);
    }
}
