#include "game.h"

#define SCREEN_WIDTH 320
#define PICTURE_END (-1) /* a code byte of -1 ends the picture */
#define PICTURE_SKIP (-2) /* a code byte of -2 skips the next byte's pixels */

/*
 * @0003f280: draw a picture of rows of codes onto the screen at dst. The
 * first byte of src is the number of rows to leave out. Each row is width
 * pixels: a code byte is a pixel, PICTURE_SKIP followed by n leaves out n
 * pixels (wrapping into the rows below), and PICTURE_END ends the data.
 */
void unpack_rle_rows(unsigned char *dst, signed char *src, short width)
{
    short x;
    short run;
    short rest;

    x = 0;
    dst += *src * SCREEN_WIDTH;
    src++;
    for (;;) {
        if (*src == PICTURE_END) {
            return;
        }
        if (*src == PICTURE_SKIP) {
            run = *++src;
            src++;
            rest = run % width;
            dst += run / width * SCREEN_WIDTH;
            dst += run % width;
            x += rest;
            if (x < width) {
                continue;
            }
            x -= width;
            dst += SCREEN_WIDTH - width;
        } else {
            *dst = *src;
            dst++;
            src++;
            x++;
            if (x == width) {
                x = 0;
                dst += SCREEN_WIDTH - width;
            }
        }
    }
}
