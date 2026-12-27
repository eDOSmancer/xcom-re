#include <conio.h>
#include "game.h"

/*
 * @00010862: fade the palette down to black over the rate given, one
 * step per vertical blank. Reads the current DAC palette into pal, then
 * repeats: each nonzero value moves down by 2 (255 from 1 becomes 0),
 * a frame is waited for, and the palette is set until all values are 0.
 * Finally the saved palette is copied to paltable and the screen blanked.
 */
void FadeOut(unsigned char *pal, short rate)
{
    short i;
    short v;
    short Changed;

    outp(0x3c7, 0);
    for (i = 0; i < 0x300; i++) {
        pal[i] = inp(0x3c9);
    }
    do {
        Changed = 0;
        v = VblCount + rate;
        for (i = 0; i < 0x300; i++) {
            if (pal[i] != 0) {
                Changed = 1;
                pal[i] -= 2;
                if (pal[i] == 0xff) {
                    pal[i] = 0;
                }
            }
        }
        while (VblCount < v) {
            ; /* VOID */
        }
        SetPal(pal);
    } while (Changed != 0);
    for (i = 0; i < 0x300; i++) {
        ((unsigned char *)paltable)[i] = pal[i];
    }
    BlackScreen();
}
