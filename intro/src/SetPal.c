#include <conio.h>
#include "game.h"

#define DAC_WRITE_INDEX 0x3c8
#define DAC_DATA        0x3c9

/*
 * @00010680: load all 256 palette entries into the VGA DAC. pal holds
 * three bytes (red, green, blue) per entry.
 */
void SetPal(unsigned char *pal)
{
    short i;

    outp(DAC_WRITE_INDEX, 0);
    for (i = 0; i < 0x100; i++) {
        outp(DAC_DATA, *pal++);
        outp(DAC_DATA, *pal++);
        outp(DAC_DATA, *pal++);
    }
}
