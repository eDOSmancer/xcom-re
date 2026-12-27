/* flags: -4r -oaxet */
#include <string.h>
#include "game.h"
#include "hw_sprites.h"

/*
 * Copies between the screen (VGA memory, 320 bytes per line) and the shadow
 * screen of the program, which is the same picture in ordinary memory.
 */

#define SCREEN_MEMORY   ((unsigned char *)0xa0000)
#define SCREEN_WIDTH    320

/*
 * @00012f7c: an early version of the copy of tactical's copy_screen_range.
 * Nothing calls it (dead). With to_screen (low 16 bits) the picture goes from
 * the shadow screen to the screen, otherwise back; start points into the
 * source picture, and the same offset is used in the other one.
 *
 * original bug: the arithmetic does not do what it was meant to do. It
 * divides the 64 bit number (offset << 32) + 320 by (end - offset), and
 * takes the low 16 bits of the quotient as the number of lines and of the
 * remainder as the width (copied as an even number of bytes). It stops with a
 * divide error if the offset is not smaller than end - offset, and a quotient
 * of 0 in its low 16 bits makes the loop run 2^32 times.
 */
void copy_screen_range(int to_screen, unsigned char *start, unsigned char *end)
{
    unsigned char *from;
    unsigned char *to;
    unsigned long offset;
    unsigned long length;
    unsigned long quotient;
    unsigned long lines;
    unsigned short width;

    if ((short)to_screen != 0) {
        offset = start - shadow_screen;
        to = SCREEN_MEMORY + offset;
    } else {
        offset = start - SCREEN_MEMORY;
        to = shadow_screen + offset;
    }
    from = start;
    length = (unsigned long)end - offset;
    quotient = divide_64(offset, SCREEN_WIDTH, length);
    lines = (unsigned short)quotient;
    width = SCREEN_WIDTH - quotient * length;       /* the remainder */
    do {
        memcpy(to, from, width & ~1);
        from += SCREEN_WIDTH;
        to += SCREEN_WIDTH;
    } while (--lines != 0);
}
