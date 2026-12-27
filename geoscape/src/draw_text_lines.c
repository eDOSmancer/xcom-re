#include "game.h"

#define SCREEN_WIDTH 320
#define LINE_BYTES 0xa00 /* 2560 bytes: eight screen rows of 320 bytes */

/*
 * @00039c60: draw the text, a string of characters with newlines, in the
 * colour colour_code, from origin. Each character moves the text position on
 * by its width. A newline moves to the next text line, LINE_BYTES below the
 * line where the text started, back to its left edge.
 */
void draw_text_lines(char *text, unsigned char colour_code, int origin)
{
    int position = origin;

    while (*text != '\0') {
        if (*text == '\n') {
            origin += LINE_BYTES;
            position = origin;
        } else {
            position += draw_small_char(*text, colour_code, (void *)position);
        }
        text++;
    }
}


/*
 * @00039cb0: draw a text on the shadow screen: row is the scan line from the
 * top, col the pixel from the left (only its low 16 bits count).
 */
void draw_text_at(char *text, unsigned char colour, unsigned char row, int col)
{
    draw_text_lines(text, colour,
                    (int)(shadow_screen + row * SCREEN_WIDTH
                          + (col & 0xffff)));
}
