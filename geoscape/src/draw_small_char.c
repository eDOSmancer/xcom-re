#include "game.h"

#define SMALL_GLYPH_BYTES 72 /* one character of the small font */

/*
 * @000398f0: draw one character of the small font at target, in the colour
 * colour_code - 1, then move the text position on by the character's width.
 * A space is not drawn, only advanced. Returns the width.
 */
short draw_small_char(unsigned char ch, unsigned char colour_code,
    void *target)
{
    unsigned char *glyph;
    short width;

    glyph = small_font + SMALL_GLYPH_BYTES * (ch - '!');
    if (ch != ' ') {
        colour_code--;
        /* the colour reaches the glyph routine through a short */
        draw_small_glyph(glyph, target, (short)colour_code);
    }
    width = char_width[ch];
    text_x += width;
    return width;
}
