/* flags: -4r -oaxet */
#include <string.h>
#include "game.h"
#include "names_sprites.h"

#define SCREEN_MEMORY   ((unsigned char *)0xa0000)
#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   200

/* put value into the range low..high */
static int clamp(int value, int low, int high)
{
    if (value < low) {
        value = low;
    }
    if (value > high) {
        value = high;
    }
    return value;
}

/*
 * @0001300a: copy a rectangle of the shadow screen to the screen. The callers
 * (the map drawing) pass the clip rectangle of the program to show the part
 * of the picture that has been drawn. The rectangle is cut to the screen
 * first; right and bottom are not part of it.
 *
 * Each line is copied in three pieces: bytes up to the next multiple of 4
 * of the column, whole double words, bytes up to the right edge. A line of
 * only a few bytes may be all head.
 * Meant for left <= right: with right < left and a column that is not a
 * multiple of 4 the head count is negative and the routine runs wild.
 */
void copy_rect_to_screen(int left, int top, int right, int bottom)
{
    unsigned char *from;
    unsigned char *to;
    int width;
    int head;
    unsigned long dwords;
    int tail;
    unsigned char rows;
    int offset;

    left = clamp(left, 0, SCREEN_WIDTH);
    top = clamp(top, 0, SCREEN_HEIGHT);
    right = clamp(right, 0, SCREEN_WIDTH);
    bottom = clamp(bottom, 0, SCREEN_HEIGHT);
    width = right - left;
    offset = left + (unsigned short)(top * SCREEN_WIDTH);
    from = SHADOW_SCREEN + offset;
    to = SCREEN_MEMORY + offset;
    head = 0;
    dwords = 0;
    tail = 0;
    if (left % 4 != 0 && width <= 4 - left % 4) {
        head = width;
    } else {
        if (left % 4 != 0) {
            head = 4 - left % 4;
        }
        /* a count of 8 bits */
        dwords = (unsigned char)(right / 4 - left / 4 - (head != 0));
        tail = right % 4;
    }
    if (bottom - top > 0) {
        rows = bottom - top;
        do {
            memcpy(to, from, head);
            memcpy(to + head, from + head, dwords * 4);
            memcpy(to + head + dwords * 4, from + head + dwords * 4, tail);
            from += SCREEN_WIDTH;
            to += SCREEN_WIDTH;
        } while (--rows != 0);
    }
}
