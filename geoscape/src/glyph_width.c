#include "game.h"

/*
 * @00039c40: width of the character ch in the font. Also clears
 * max_char_gap on each call, after the width is read.
 */
unsigned short glyph_width(unsigned char ch)
{
    unsigned char width;

    width = char_width[ch];
    max_char_gap = 0;
    return width;
}
