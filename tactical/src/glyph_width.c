#include "game.h"

/*
 * @000365f0: width of the character ch in the font. Also clears
 * max_edge on each call, after the width is read.
 */
unsigned short glyph_width(unsigned char ch)
{
    unsigned char width;

    width = char_width[ch];
    max_edge = 0;
    return width;
}
