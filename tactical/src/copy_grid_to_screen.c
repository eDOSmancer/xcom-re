#include "game.h"

#define GRID_ROWS 58
#define GRID_COLS 52
#define GRID_BYTES (GRID_ROWS * GRID_COLS)
#define SCREEN_WIDTH 320
#define GRID_ORIGIN 0x4a1f /* offset of the first cell in the screen */
#define SHADE_BASE 0x20    /* added to the low nibble of a shaded cell */

/*
 * @000207b0: copy grid number map (58 rows of 52 cells) to the screen. Empty
 * cells (0) are skipped. With shade set, a cell gets its low nibble plus
 * SHADE_BASE plus shade_phase instead of its own value.
 */
void copy_grid_to_screen(unsigned char map, unsigned char shade)
{
    char *src;
    unsigned char *dst;
    unsigned char row;
    unsigned char col;

    dst = screen + GRID_ORIGIN;
    src = medibits + GRID_BYTES * map;
    row = 0;
    do {
        for (col = 0; col < GRID_COLS; col++, src++) {
            if (*src != 0) {
                if (shade != 0) {
                    *dst = (*src & 0xf) + SHADE_BASE + shade_phase;
                } else {
                    *dst = *src;
                }
            }
            dst++;
        }
        dst += SCREEN_WIDTH - GRID_COLS;
        row++;
    } while (row < GRID_ROWS);
}
