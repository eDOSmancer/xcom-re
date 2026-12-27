#include "game.h"

#define SCREEN_STRIDE 320
#define DARKER 8         /* bottom and right edge, against the top and left */
#define LEVEL_BASE 9     /* a pixel becomes 2 * colour + 9 - pixel */

/*
 * @00037750: draw a row of numbered boxes, one for each value of an option,
 * and mark the chosen one by mirroring its colours. data holds the number of
 * boxes, the chosen one, and for each box top, height, left and width; top
 * and left are counted from y and x. A click on a box stores its number as the
 * chosen one; the picture shows it at the next call.
 */
void draw_option_box(short *data, short y, short x, short colour)
{
    short *p;
    short count;
    short chosen;
    short i;
    short top;
    short height;
    short left;
    short width;
    unsigned char *pixel;
    unsigned char light;      /* top and left edge of a ring, the inside */
    unsigned char dark;       /* bottom and right edge */
    short h;                  /* rows of the current ring, less one */
    short w;                  /* its columns, less one */
    short ring_stop;          /* w after the second and last ring */
    short rows;
    short cols;
    short k;
    short row;
    short text_y;
    short middle_x;
    char *text;
    short old;

    p = data;
    count = *p++;
    chosen = *p++;
    for (i = 0; i < count; i++) {
        top = *p + y;
        p++;
        height = *p;
        p++;
        left = *p + x;
        p++;
        width = *p;
        p++;
        pixel = screen + top * SCREEN_STRIDE + left;
        light = dark = colour;
        dark += DARKER;

        h = -1 + height;
        w = -1 + width;
        ring_stop = width - 5;
        do {
            cols = w;
            rows = h;
            for (k = 0; k < cols; k++) {
                *pixel++ = light;
            }
            for (k = 0; k < rows; k++) {
                *pixel = dark;
                pixel += SCREEN_STRIDE;
            }
            for (k = 0; k < cols; k++) {
                *pixel-- = dark;
            }
            for (k = 0; k < rows; k++) {
                *pixel = light;
                pixel -= SCREEN_STRIDE;
            }
            pixel += SCREEN_STRIDE + 1;
            light += 2;
            dark -= 2;
            h -= 2;
            w -= 2;
        } while (w != ring_stop);
        rows = height - 4;
        cols = width - 4;
        for (row = 0; row < rows; row++) {
            for (k = 0; k < cols; k++) {
                *pixel++ = light;
            }
            pixel += SCREEN_STRIDE - cols;
        }
        middle_x = left + width / 2;
        text_y = top + height / 2 - 4;
        text_centre_x = middle_x;
        text = format_decimal(i + 1);
        draw_text(text, colour, text_y, 0, 1);

        if (left_clicks_taken != 0 && saved_click_y >= top
            && saved_click_y < top + height
            && saved_click_x >= left
            && saved_click_x < left + width) {
            data[1] = i;
        }
        if (i == chosen) {
            pixel = screen;
            pixel += top * SCREEN_STRIDE + left;
            for (row = top; row < top + height; row++) {
                for (k = left; k < left + width; k++) {
                    old = *pixel;
                    *pixel = colour + colour + LEVEL_BASE - old;
                    pixel++;
                }
                pixel += SCREEN_STRIDE - width;
            }
        }
    }
}
