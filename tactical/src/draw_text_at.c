#include "game.h"

#define SCREEN_WIDTH 320

/*
 * @00036660: draw a text at a screen position: row is the scan line from
 * the top of the screen (320 pixels a line), col the pixel from the left.
 */
void draw_text_at(char *text, unsigned char colour, unsigned char row,
                  unsigned short col)
{
    int origin;

    origin = (int)(screen + row * SCREEN_WIDTH + col);
    draw_text_lines(text, colour, origin);
}
