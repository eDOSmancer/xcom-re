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
 * @0003a010: draws a button: rings around a frame, one side of each light
 * and the other dark, the inside filled with the middle shade, then the
 * text centred in it. The box is stored in button_boxes at index box_count.
 * When the table is full, a message is shown and the program exits.
 */
void draw_button(short top, short left, short height, short width,
                 unsigned char shade, char *text)
{
    short k;
    short w;              /* columns of the current ring, less one */
    unsigned char dark;   /* bottom and right edge of the current ring */
    int text_y;
    short rows;
    short ring_stop;      /* w when the last ring is drawn */
    short mid_x;
    short h;              /* rows of the current ring, less one */
    unsigned char *p;
    short n;
    short cols;
    unsigned char light;  /* top and left edge of the current ring */

    p = (unsigned char *)(top * SCREEN_STRIDE + (int)shadow_screen + left);
    light = shade;
    dark = light + 4;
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
        cols = w;
        rows = h;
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
        light++;
        w -= 2;
        h -= 2;
        dark--;
    } while (w != ring_stop);
    rows = height;
    rows -= 4;
    cols = width;
    cols -= 4;
    for (k = 0; k < rows; k++) {
        for (n = 0; n < cols; n++) {
            *p++ = light;
        }
        p += SCREEN_STRIDE - cols;
    }
    mid_x = left + width / 2;
    text_y = height / 2 + top - 4;
    text_centre_x = mid_x;
    draw_text(text, shade, text_y, 0, 1);
    button_boxes[box_count].top = top;
    button_boxes[box_count].left = left;
    button_boxes[box_count].bottom = top + height;
    button_boxes[box_count].right = left + width;
    button_boxes[box_count].shade = shade;
    box_count++;
}
