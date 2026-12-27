/* flags: -4r -oaxet */
#include "game.h"

#define SCREEN_WIDTH    320
#define SPRITE_SKIP     0xfe    /* then a count: pixels to leave alone */
#define SPRITE_END      0xff    /* end of the sprite */

/*
 * @0001321b: draw a sprite with its top left corner at target (a picture
 * with 320 bytes per line), width pixels wide.
 *
 * The first byte of the sprite is the number of lines to skip. Then come
 * pairs of bytes, two pixels each, in which SPRITE_SKIP and a count leave
 * pixels alone (the count may be more than a line), and SPRITE_END ends the
 * sprite. After a skip to an odd column the pixels go one at a time until the
 * stream is in step with pairs again: a lone pixel is followed by a skip or
 * the end, a pair in the stream is not a pair in the picture.
 *
 * original bug: a width of more than 255 is cut to its low 8 bits for the
 * division of the skip count, and 0 or 256 stops with a divide error; an odd
 * width never wraps after a pair of pixels at its last column.
 */
void draw_sprite(void *target, void *sprite, int width)
{
    unsigned char *code;
    unsigned char *pixel;
    unsigned char first;
    unsigned char second;
    unsigned char skip;
    unsigned short column;
    unsigned short lines;

    code = sprite;
    pixel = (unsigned char *)target + (unsigned short)(*code++ * SCREEN_WIDTH);
    column = 0;
    for (;;) {
        first = *code++;
        second = *code++;
        if (first == SPRITE_END) {
            return;
        }
        if (first == SPRITE_SKIP) {
            skip = second;
        } else if (second < SPRITE_SKIP) {
            *pixel++ = first;
            *pixel++ = second;
            column += 2;
            if (column == (unsigned short)width) {
                column = 0;
                pixel += SCREEN_WIDTH - width;
            }
            continue;
        } else {
            *pixel++ = first;
            column++;
            if (column == (unsigned short)width) {
                column = 0;
                pixel += SCREEN_WIDTH - width;
            }
            if (second == SPRITE_END) {
                return;
            }
            skip = *code++;
        }
        for (;;) {
            /* leave skip pixels alone: whole lines, then the rest */
            for (lines = skip / (unsigned char)width; lines != 0; lines--) {
                pixel += SCREEN_WIDTH;
            }
            skip %= (unsigned char)width;
            pixel += skip;
            column += skip;
            if (column >= (unsigned short)width) {
                column -= width;
                pixel += SCREEN_WIDTH - width;
            }
            if ((column & 1) == 0) {
                break;
            }
            first = *code++;
            if (first == SPRITE_END) {
                return;
            }
            if (first != SPRITE_SKIP) {
                *pixel++ = first;
                column++;
                if (column == (unsigned short)width) {
                    column = 0;
                    pixel += SCREEN_WIDTH - width;
                }
                break;
            }
            skip = *code++;
        }
    }
}
