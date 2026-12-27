#include "game.h"

#define SCREEN_STRIDE 320   /* bytes per row of the screen buffer */
#define SHADE_LO 0x70       /* shade range: 0x70 to 0x7f */
#define SHADE_HI 0x80
#define SHADE_BIAS 0x10
#define SHADE_FLOOR 0x6b

/*
 * @00030de0: remaps a 3 x 6 block of shade bytes in the screen buffer,
 * the block starting one row up and one column left of centre. Each
 * byte is moved by the offset table row picked by row.
 */
void shade_block(unsigned char *centre, short row)
{
    unsigned char *offs;
    unsigned char c;
    short x;
    short y;

    centre -= SCREEN_STRIDE + 1;
    offs = shade_offsets + row * 0x12;
    for (y = 0; y < 6; y++) {
        for (x = 0; x < 3; x++) {
            c = *centre;
            if (c >= SHADE_LO && c < SHADE_HI) {
                if (c < cycle_phase) {
                    c -= *offs;
                    if (c < SHADE_LO) {
                        c += SHADE_BIAS;
                        if (c < cycle_phase) {
                            c = SHADE_LO - ((unsigned char)cycle_phase - c);
                            if (c < SHADE_FLOOR)
                                c = SHADE_FLOOR;
                        }
                    }
                } else {
                    c -= *offs;
                    if (c < cycle_phase) {
                        c = SHADE_LO - ((unsigned char)cycle_phase - c);
                        if (c < SHADE_FLOOR)
                            c = SHADE_FLOOR;
                    }
                }
            }
            *centre = c;
            centre++;
            offs++;
        }
        centre += SCREEN_STRIDE - 3;
    }
}
