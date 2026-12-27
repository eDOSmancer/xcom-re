#include "game.h"

#define SCREEN_DWORDS 16000     /* 320 x 200 bytes */

/*
 * @000280f0: copy one 320 x 200 picture (16000 dwords, 64000 bytes) from
 * picture into the screen buffer at shadow_screen.
 */
void copy_picture_to_buffer(unsigned long *picture)
{
    unsigned long *dst;
    short i;

    dst = (unsigned long *)shadow_screen;
    for (i = 0; i < SCREEN_DWORDS; i++) {
        *dst++ = *picture++;
    }
}
