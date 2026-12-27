#include "game.h"

#define VGA_MEMORY      0xa0000
#define SCREEN_DWORDS   16000   /* 320 x 200 bytes, 4 at a time */

/*
 * @00010a0a: copy one whole screen of 320x200 bytes from ii to the VGA
 * memory. Lines is not used.
 */
void CopyScreen(unsigned long *ii, int Lines)
{
    unsigned short i;
    unsigned long *sc;

    sc = (unsigned long *)VGA_MEMORY;
    for (i = 0; i < SCREEN_DWORDS; i++) {
        *sc++ = *ii++;
    }
}
