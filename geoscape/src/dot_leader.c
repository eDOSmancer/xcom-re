#include "game.h"

#define SCREEN_ROW 320  /* bytes from one row of the screen to the next */
#define DOT_CHAR '.'

/*
 * @00028150: fill the rest of the current text row with dots, from the text
 * position up to column width of that row. The dots use the large font when
 * small is zero, the small font otherwise. Each dot moves text_x on.
 */
void dot_leader(unsigned char colour, unsigned short width,
    unsigned char small)
{
    unsigned char *row_start;
    unsigned int offset;

    offset = text_x - shadow_screen;
    row_start = shadow_screen;
    while (offset >= SCREEN_ROW) {
        offset -= SCREEN_ROW;
        row_start += SCREEN_ROW;
    }
    row_start += width;
    while (row_start > text_x) {
        if (small != 0) {
            draw_small_char(DOT_CHAR, colour, text_x);
        } else {
            draw_big_char(DOT_CHAR, colour, text_x);
        }
    }
}
