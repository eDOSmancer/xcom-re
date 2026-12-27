#include "game.h"

#define SCREEN_WIDTH 320
#define EDGE_MARK 8

/*
 * @00030fa0: draw the outline of a box of 16-pixel cells on the screen, in
 * colour EDGE_MARK. The box starts 8 lines per tile_x and 16 pixels per
 * tile_y from the start of the screen. Kind says which sides: 0 top and left,
 * 1 top, left and right, 2 top, bottom and left, 3 all four, each 16 pixels
 * wide; 4 is a whole box of 32 by 48. Other kinds draw nothing. The compiler
 * unrolled the loops.
 */
void mark_tile_edges(unsigned char tile_x, unsigned char tile_y,
                     unsigned char kind)
{
    unsigned char *p;
    short i;

    p = screen + tile_x * 8 * SCREEN_WIDTH + tile_y * 16;
    switch (kind) {
    case 0:
        for (i = 0; i < 16; i++) {
            *p = EDGE_MARK;
            p++;
        }
        p += SCREEN_WIDTH - 16;
        for (i = 0; i < 15; i++) {
            *p = EDGE_MARK;
            p += SCREEN_WIDTH;
        }
        break;
    case 1:
        for (i = 0; i < 16; i++) {
            *p = EDGE_MARK;
            p++;
        }
        p += SCREEN_WIDTH - 1;
        for (i = 0; i < 15; i++) {
            *p = EDGE_MARK;
            p[-15] = EDGE_MARK;
            p += SCREEN_WIDTH;
        }
        break;
    case 2:
        for (i = 0; i < 16; i++) {
            *p = EDGE_MARK;
            p[15 * SCREEN_WIDTH] = EDGE_MARK;
            p++;
        }
        p += SCREEN_WIDTH - 16;
        for (i = 0; i < 14; i++) {
            *p = EDGE_MARK;
            p += SCREEN_WIDTH;
        }
        break;
    case 3:
        for (i = 0; i < 16; i++) {
            *p = EDGE_MARK;
            p[15 * SCREEN_WIDTH] = EDGE_MARK;
            p++;
        }
        p += SCREEN_WIDTH - 1;
        for (i = 0; i < 14; i++) {
            *p = EDGE_MARK;
            p[-15] = EDGE_MARK;
            p += SCREEN_WIDTH;
        }
        break;
    case 4:
        for (i = 0; i < 32; i++) {
            *p = EDGE_MARK;
            p[47 * SCREEN_WIDTH] = EDGE_MARK;
            p++;
        }
        p += SCREEN_WIDTH - 1;
        for (i = 0; i < 46; i++) {
            *p = EDGE_MARK;
            p[-31] = EDGE_MARK;
            p += SCREEN_WIDTH;
        }
        break;
    }
}
