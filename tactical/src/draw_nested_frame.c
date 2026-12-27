#include "game.h"

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 200
#define FRAME_RINGS 8
#define FILL_INSET 15

/*
 * @00036b60: draw a frame of FRAME_RINGS concentric one-pixel rectangles
 * from (x, y), each one pixel smaller than the last, then fill the inside.
 * Height and width are clipped to the screen. Ring k takes colour k of the
 * style; the fill takes colour FRAME_RINGS. Each style has 9 colours.
 */
void draw_nested_frame(short y, short x, short h, short w,
    unsigned char style)
{
    unsigned char *p;
    unsigned char colour;
    unsigned char fill;
    short rw;
    short k;
    short rh;
    short i;
    short fill_rows;
    short fill_cols;

    p = screen + y * SCREEN_WIDTH + x;
    if (y + h >= SCREEN_HEIGHT) {
        h = SCREEN_HEIGHT - 1 - y;
    }
    if (x + w >= SCREEN_WIDTH) {
        w = SCREEN_WIDTH - 1 - x;
    }
    for (k = 0; k < FRAME_RINGS; k++) {
        colour = frame_styles[style][k];
        fill = frame_styles[style][FRAME_RINGS];
        rw = w - 2 * k;
        rh = h - 2 * k;
        for (i = 0; i < rw; i++) {
            *p++ = colour;
        }
        for (i = 0; i < rh; i++) {
            *p = colour;
            p += SCREEN_WIDTH;
        }
        for (i = 0; i < rw; i++) {
            *p-- = colour;
        }
        for (i = 0; i < rh; i++) {
            *p = colour;
            p -= SCREEN_WIDTH;
        }
        p += SCREEN_WIDTH + 1;
    }
    fill_rows = h - FILL_INSET;
    fill_cols = w - FILL_INSET;
    for (k = 0; k < fill_rows; k++) {
        for (i = 0; i < fill_cols; i++) {
            *p++ = fill;
        }
        p += SCREEN_WIDTH - fill_cols;
    }
}
