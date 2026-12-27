#include <conio.h>
#include <stdlib.h>
#include "game.h"

/* Bytes per row of the screen buffer. */
#define SCREEN_STRIDE 320

/* With more boxes than this the program stops. */
#define BOX_LIMIT 19

/* Index in game_text of the message shown before the program stops. */
#define TEXT_TOO_MANY_BOXES 264

/*
 * @00037270: draws a button: rings around a frame, one side of each light
 * and the other dark, the inside filled with the middle shade, then the
 * text centred in it. The box is stored in click_boxes at index box_count.
 * When the table is full, a message is shown and the program exits.
 */
void draw_button(short top, short left, short height, short width,
                 unsigned char shade, char *text)
{
    short h;              /* rows of the current ring, less one */
    short text_y;
    unsigned char *p;
    unsigned char light;  /* top and left edge of the current ring */
    short row;
    int t;                /* way to the next row; later the middle row */
    short ring_stop;      /* w when the last ring is drawn */
    short k;
    short n;
    short rows;
    unsigned char dark;   /* bottom and right edge of the current ring */
    short mid_x;
    short cols;
    short w;              /* columns of the current ring, less one */

    p = screen + top * SCREEN_STRIDE + left;
    light = dark = shade;
    dark += 8;
    if (box_count > BOX_LIMIT) {
        draw_text(game_text[TEXT_TOO_MANY_BOXES], 16, 0, 0, 2);
        copy_to_screen(1);
        getch();
        exit(0);
    }
    h = -1 + height;
    w = -1 + width;
    ring_stop = width - 5;
    do {
        rows = h;
        cols = w;
        for (k = 0; k < cols; k++) {
            *p++ = light;
        }
        for (k = 0; k < rows; k++) {
            *p = dark;
            p += SCREEN_STRIDE;
        }
        for (k = 0; k < cols; k++) {
            *p-- = dark;
        }
        for (k = 0; k < rows; k++) {
            *p = light;
            p -= SCREEN_STRIDE;
        }
        p += SCREEN_STRIDE + 1;
        w -= 2;
        light += 2;
        dark -= 2;
        h -= 2;
    } while (w != ring_stop);
    rows = height - 4;
    cols = width - 4;
    for (row = 0; row < rows; row++) {
        for (n = 0; n < cols; n++) {
            *p++ = light;
        }
        t = SCREEN_STRIDE;
        t -= cols;
        p += t;
    }
    mid_x = left + width / 2;
    t =  height / 2 + top ;
    text_y = t - 4;
    text_centre_x = mid_x;
    draw_text(text, shade, text_y, 0, 1);
    click_boxes[box_count].top = top;
    click_boxes[box_count].left = left;
    click_boxes[box_count].bottom = top + height;
    click_boxes[box_count].right = left + width;
    click_boxes[box_count].shade = shade;
    box_count++;
}
