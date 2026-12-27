/* flags: -4r -oaxet */
#include <string.h>
#include "game.h"

/*
 * Copies between the screen (VGA memory, 320 bytes per line) and the shadow
 * screen of the program, which is the same picture in ordinary memory.
 */

#define SCREEN_MEMORY   ((unsigned char *)0xa0000)
#define SCREEN_WIDTH    320

/*
 * @00012f7c: copy the part of a picture from start to end. With to_screen
 * (only its low 16 bits count) the picture goes from the shadow screen to
 * the screen, otherwise back; start points into the source picture, and the
 * same offset is used in the other one.
 *
 * The callers always pass a range of whole lines (start + n * 320). The code
 * does: lines = length / 320 and width = length % 320 (0 counts as 320), then
 * copies "lines" lines of "width" bytes, rounded down to an even number.
 * original bug: with a length that is not a multiple of 320 it copies the
 * remainder as the width of every line. A length of less than 320 gives 0
 * lines, which the loop takes as 2^32 lines. Only the low 16 bits of the
 * length are used.
 */
void copy_screen_range(int to_screen, unsigned char *start, unsigned char *end)
{
    unsigned char *from;
    unsigned char *to;
    unsigned short length;
    unsigned long lines;
    unsigned short width;

    if ((short)to_screen != 0) {
        to = SCREEN_MEMORY + (start - screen);
    } else {
        to = screen + (start - SCREEN_MEMORY);
    }
    from = start;
    length = end - start;
    lines = length / SCREEN_WIDTH;
    width = length % SCREEN_WIDTH;
    if (width == 0) {
        width = SCREEN_WIDTH;
    }
    do {
        memcpy(to, from, width & ~1);
        from += SCREEN_WIDTH;
        to += SCREEN_WIDTH;
    } while (--lines != 0);
}
