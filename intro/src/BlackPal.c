#include <conio.h>
#include "game.h"

#define VGA_DAC_INDEX 0x3c8 /* palette write index port */
#define VGA_DAC_DATA 0x3c9 /* palette data port: red, green, blue */
#define VGA_DAC_COUNT 256 /* palette entries */

/*
 * @00010616: set the whole VGA palette to black, all 256 entries.
 */
void BlackPal(void)
{
    short i;

    outp(VGA_DAC_INDEX, 0);
    for (i = 0; i < VGA_DAC_COUNT; i++) {
        outp(VGA_DAC_DATA, 0);
        outp(VGA_DAC_DATA, 0);
        outp(VGA_DAC_DATA, 0);
    }
}
