#include "game.h"

/* Colour index of the frame drawn round the selected cell. */
#define FRAME_COLOUR 0x40
/* Bytes from one pixel line to the next, 320 pixels wide. */
#define LINE_BYTES 320
/* A cell is 16 by 16 pixels. */
#define CELL_SIZE 16
/* Cells drawn in one row. */
#define CELLS_IN_ROW 8

/*
 * @00018630: draw the row of eight cells that starts at line y, pixel x,
 * one cell after another with draw_base_thumbnail, then frame cell sel.
 */
void draw_cell_row(short y, short x, short sel)
{
    unsigned char *cell;
    unsigned char *frame;
    unsigned char *p;
    short i;

    cell = shadow_screen + y * LINE_BYTES + x;
    for (i = 0; i < CELLS_IN_ROW; i++) {
        draw_base_thumbnail(i, cell);
        cell += CELL_SIZE;
    }

    frame = shadow_screen + y * LINE_BYTES + x + sel * CELL_SIZE;
    p = frame;
    for (i = 0; i < 16; i++) {
        p[0] = FRAME_COLOUR;
        p[15 * LINE_BYTES] = FRAME_COLOUR;
        p++;
    }
    p += LINE_BYTES - CELL_SIZE;
    for (i = 0; i < 14; i++) {
        p[0] = FRAME_COLOUR;
        p[15] = FRAME_COLOUR;
        p += LINE_BYTES;
    }
}
