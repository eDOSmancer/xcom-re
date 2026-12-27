#include "game.h"

#define VGA_MEMORY      0xa0000
#define SCREEN_DWORDS   16000   /* 320 x 200 bytes, 4 at a time */

/*
 * @000109bc: clear the whole 320x200 mode 13h screen to colour 0.
 */
void BlackScreen(void)
{
    unsigned short i;
    unsigned long *sc;

    sc = (unsigned long *)VGA_MEMORY;
    for (i = 0; i < SCREEN_DWORDS; i++) {
        *sc++ = 0;
    }
}
