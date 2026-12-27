#include "game.h"

/* Screen geometry, in pixels: the screen is 320 bytes a line. */
#define SCREEN_PITCH 320
#define PAGE_ROWS 40
#define PANEL_ROW 160
#define PANEL_COL 24
/* the rings: outermost width and height, eight rings in all */
#define RINGS 8
#define RING_W 271
#define RING_H 39
/* the strip inside the rings */
#define FILL_W 256
#define FILL_ROWS 24

/*
 * @00035740: draws eight rectangle rings, each two pixels smaller than the
 * last, in the colours of ring_shades, and fills the strip inside them.
 * Page 0 has its outer corner at PANEL_ROW, PANEL_COL; each further page is
 * PAGE_ROWS rows higher up.
 */
void draw_ring_panel(unsigned char page, unsigned char fill)
{
    unsigned char *p;
    unsigned char colour;
    short w;
    short ring;
    short h;
    short cols;     /* w and h of the ring that is being drawn */
    short rows;
    short i;
    short row;
    short col;

    p = screen + PANEL_ROW * SCREEN_PITCH + PANEL_COL
        - page * PAGE_ROWS * SCREEN_PITCH;
    ring = 0;
    h = RING_H;
    w = RING_W;
    for (; ring < RINGS; ring++) {
        colour = ring_shades[ring];
        cols = w;
        rows = h;
        for (i = 0; i < cols; i++) {
            *p++ = colour;
        }
        for (i = 0; i < rows; i++) {
            *p = colour;
            p += SCREEN_PITCH;
        }
        for (i = 0; i < cols; i++) {
            *p-- = colour;
        }
        for (i = 0; i < rows; i++) {
            *p = colour;
            p -= SCREEN_PITCH;
        }
        p += SCREEN_PITCH + 1;
        h -= 2;
        w -= 2;
    }
    for (row = 0; row < FILL_ROWS; row++) {
        for (col = 0; col < FILL_W; col++) {
            *p++ = fill;
        }
        p += SCREEN_PITCH - FILL_W;
    }
}
