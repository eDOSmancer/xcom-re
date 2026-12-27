#include "game.h"

/*
 * @00010973: scale a palette of 256 colours (768 bytes) from 8 to 6 bits
 * per gun, in place.
 */
void ShiftPal(unsigned char *pal)
{
    short i;

    for (i = 0; i < 0x300; i++) {
        *pal >>= 2;
        pal++;
    }
}
