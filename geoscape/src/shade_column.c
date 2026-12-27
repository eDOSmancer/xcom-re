#include "game.h"

#define SCREEN_STRIDE 320   /* bytes per row of the screen buffer */
#define SHADE_LO 0x70       /* shade range: 0x70 to 0x7f */
#define SHADE_HI 0x80
#define SHADE_BIAS 0x10
#define SHADE_FLOOR 0x6b

/*
 * @00031800: walks up a column of the screen buffer from cell, count / 8
 * times, and remaps each shade byte by t, the same rule as the 3 x 6
 * block of shade_block. cycle_phase is compared as a signed short.
 */
void shade_column(unsigned char *cell, short count, short t)
{
    unsigned char c;
    short i;

    for (i = 0; i < count / 8; i++) {
        c = *cell;
        if (c >= SHADE_LO && c < SHADE_HI) {
            if (c < cycle_phase) {
                c -= t;
                if (c < SHADE_LO) {
                    c += SHADE_BIAS;
                    if (c < cycle_phase) {
                        c = SHADE_LO - ((unsigned char)cycle_phase - c);
                        if (c < SHADE_FLOOR)
                            c = SHADE_FLOOR;
                    }
                }
            } else {
                c -= t;
                if (c < cycle_phase) {
                    c = SHADE_LO - ((unsigned char)cycle_phase - c);
                    if (c < SHADE_FLOOR)
                        c = SHADE_FLOOR;
                }
            }
        }
        *cell = c;
        cell -= SCREEN_STRIDE;
    }
}
