#include "game.h"

/* Bytes from one screen line to the next, 320 pixels wide. */
#define LINE_BYTES 320
/* Widest bar drawn; a wider request is cut to this. */
#define MAX_WIDTH 150
/* Lines of the bar: the top edge is line 1, the bottom edge line 5. */
#define BAR_TOP_LINE 1
#define BAR_BOTTOM_LINE 5

/*
 * @0001ea90: draw a bar of width pixels from line 1 to line 5 below dst,
 * with its top and bottom edges in colour. The width is cut to MAX_WIDTH.
 * A bar narrower than that is closed by a column of colour at x = width.
 */
void draw_capped_bar(unsigned char *dst, unsigned char width,
                     unsigned char colour)
{
    unsigned char *edge;
    unsigned char i;

    edge = dst + BAR_TOP_LINE * LINE_BYTES;
    if (width > MAX_WIDTH) {
        width = MAX_WIDTH;
    }
    i = 0;
    if (width > 0) {
        do {
            *edge++ = colour;
            i++;
            edge[(BAR_BOTTOM_LINE - BAR_TOP_LINE) * LINE_BYTES - 1] = colour;
        } while (i < width);
    }
    if (width < MAX_WIDTH) {
        edge[0] = colour;
        edge[1 * LINE_BYTES] = colour;
        edge[2 * LINE_BYTES] = colour;
        edge[3 * LINE_BYTES] = colour;
        edge[4 * LINE_BYTES] = colour;
    }
}
