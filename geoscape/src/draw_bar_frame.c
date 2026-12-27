#include "game.h"

/* Bytes from one screen line to the next, 320 pixels wide. */
#define LINE_BYTES 320
/* Frame height: top edge, bottom edge and the lines between. */
#define FRAME_ROWS 7

/*
 * @00028f80: draw a frame FRAME_ROWS lines high at dst. Its top and bottom
 * edges are width pixels long, and a closing line of FRAME_ROWS pixels
 * stands just right of them, at column width.
 */
void draw_bar_frame(unsigned char *dst, unsigned char width,
                    unsigned char colour)
{
    unsigned char i;

    i = 0;
    if (width > 0) {
        do {
            *dst++ = colour;
            dst[(FRAME_ROWS - 1) * LINE_BYTES - 1] = colour;
            i++;
        } while (i < width);
    }
    dst[0] = colour;
    dst[1 * LINE_BYTES] = colour;
    dst[2 * LINE_BYTES] = colour;
    dst[3 * LINE_BYTES] = colour;
    dst[4 * LINE_BYTES] = colour;
    dst[5 * LINE_BYTES] = colour;
    dst[6 * LINE_BYTES] = colour;
}
