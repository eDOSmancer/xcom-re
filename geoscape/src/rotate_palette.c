#include "game.h"

/* Colours of the cycle: 16 colours of 3 bytes (red, green, blue). */
#define CYCLE_FIRST 0x70
#define CYCLE_COLOURS 16
#define RGB_BYTES 3

/*
 * @00030b50: shift the colours of the cycle one place down, the first one
 * going to the end, and show them. cycle_phase counts the cycle down and
 * starts again at 0x7f when it goes below 0x70.
 */
void rotate_palette(void)
{
    unsigned char *dst;
    unsigned char *src;
    unsigned char green;
    unsigned char blue;
    unsigned char red;
    short i;

    dst = mode_palettes + CYCLE_FIRST * RGB_BYTES;
    src = dst + RGB_BYTES;
    red = dst[0];
    green = dst[1];
    blue = dst[2];
    for (i = 0; i < (CYCLE_COLOURS - 1) * RGB_BYTES; i++) {
        *dst++ = *src++;
    }
    *dst++ = red;
    *dst++ = green;
    *dst = blue;
    set_palette_range(mode_palettes + CYCLE_FIRST * RGB_BYTES, CYCLE_FIRST,
                      CYCLE_COLOURS);
    cycle_phase--;
    if (cycle_phase < CYCLE_FIRST) {
        cycle_phase = 0x7f;
    }
}
