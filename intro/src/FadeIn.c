#include "game.h"

#define PAL_BYTES 0x300         /* 256 entries of red, green, blue */

/*
 * @00010702: fade the screen in from black to pal. p2 is the palette on
 * screen, p4 the step each entry moves by (2 at first, 0 once it has
 * arrived). A step is shown each time VblCount has advanced by rate.
 * Ends by setting VblCount to 1000. j, r and tmp are not used.
 */
void FadeIn(unsigned char *pal, short rate)
{
    short i;
    short j;
    unsigned char p2[PAL_BYTES];
    unsigned char p4[PAL_BYTES];
    float tmp;
    short r;
    short v;
    short Changed = 0;

    for (i = 0; i < PAL_BYTES; i++) {
        p2[i] = 0;
        p4[i] = 2;
    }
    BlackPal();
    do {
        Changed = 0;
        v = VblCount + rate;
        for (i = 0; i < PAL_BYTES; i++) {
            if (p2[i] < pal[i]) {
                p2[i] += p4[i];
                Changed = 1;
            }
            if (p2[i] >= pal[i]) {
                p2[i] = pal[i];
                p4[i] = 0;
            }
        }
        while (VblCount < v)
            ; /* VOID */
        SetPal(p2);
    } while (Changed != 0);
    SetPal(pal);
    for (i = 0; i < PAL_BYTES; i++) {
        ((unsigned char *)paltable)[i] = pal[i];
    }
    VblCount = 1000;
}
