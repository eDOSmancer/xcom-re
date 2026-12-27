#include "game.h"

#define LINE_BYTES 0xa00 /* 2560 bytes: eight screen rows of 320 bytes */

/*
 * @00036610: draw the text, a string of characters with newlines, in the
 * colour colour_code, from origin. Each character moves the text position on
 * by its width. A newline moves to the next text line, LINE_BYTES below the
 * line where the text started, back to its left edge.
 */
void draw_text_lines(char *text, unsigned char colour_code, int origin)
{
    int position = origin;
    unsigned int line_start = origin;
    short width;

    while (*text != '\0') {
        if (*text == '\n') {
            line_start += LINE_BYTES;
            position = line_start;
        } else {
            width = draw_small_char(*text, colour_code, (void *)position);
            position += width;
        }
        text++;
    }
}
