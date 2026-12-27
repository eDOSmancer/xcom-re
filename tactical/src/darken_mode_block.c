#include "game.h"

/*
 * @00028720: darken a block of 28 x 11 pixels in the screen buffer. Each
 * pixel becomes level - pixel, where level is 0x8c for display mode 0 and
 * 0x4a for the other modes. The block's position depends on the mode; the
 * offsets are the original's and their meaning is not known.
 */
void darken_mode_block(void)
{
    signed char *p;
    short row;
    short col;
    short level;
    int shade;
    short value;
    short mode;

    mode = reserve_mode;
    p = (signed char *)screen;
    if (mode == 0) {
        p += 0xdd71;
    } else if (mode == 1) {
        p += 0xdd8e;
    } else if (mode == 2) {
        p += 0xec8e;
    } else {
        p += 0xec71;
    }
    if (reserve_mode == 0) {
        shade = 'C';
    } else {
        shade = '"';
    }
    level = shade + shade;
    level = level + 6;
    for (row = 0; row < 11; row++) {
        for (col = 0; col < 28; col++) {
            value = level - *p;
            *p = value;
            p++;
        }
        p += 320 - 28;
    }
}
