#include "game.h"

#define BIG_GLYPH_BYTES 256 /* one character of the large font */
#define EDGES_PER_GLYPH 8   /* four left and four right edges */

/*
 * @00036490: draw one character of the large font at target, in the colour
 * colour_code - 1, then move the text position on by the character's width.
 * The width is the largest difference between the right edges of the
 * previous character (prev_char_edges) and the left edges of this one
 * (glyph_edges); this character's right edges are kept for the next call.
 * A space is not drawn, only advanced. Returns the width.
 */
short draw_big_char(unsigned char ch, unsigned char colour_code,
    void *target)
{
    unsigned char *edge;
    unsigned char *prev;
    short i;
    short width = 0;
    unsigned char *glyph;

    edge = glyph_edges + EDGES_PER_GLYPH * (ch - ' ');
    prev = prev_char_edges;
    glyph = (unsigned char *)big_glyphs + BIG_GLYPH_BYTES * (ch - '!');
    for (i = 0; i < 4; i++) {
        if (*prev - *edge > width) {
            width = *prev - *edge;
        }
        edge++;
        prev++;
    }
    prev = prev_char_edges;
    *prev++ = *edge++;
    *prev++ = *edge++;
    *prev++ = *edge++;
    *prev = *edge;
    target = (char *)target + width;
    if (ch != ' ') {
        colour_code--;
        draw_large_glyph(glyph, target, (short)colour_code);
    }
    text_x += width;
    return width;
}
