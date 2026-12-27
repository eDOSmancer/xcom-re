#include "game.h"

/*
 * @00039bc0: widest gap between the right edges of the previous glyph
 * (prev_edge) and the left edges of glyph `ch` (4 rows each). Then
 * remembers the glyph's edges in prev_edge and their maximum in
 * max_char_gap.
 */
short large_char_gap(unsigned char ch)
{
    short gap;
    short i;
    unsigned char *edge;
    unsigned char *prev;

    edge = glyph_edges + 8 * (ch - ' ');
    prev = prev_chars;
    gap = 0;
    for (i = 0; i < 4; i++, prev++) {
        if (*prev - *edge > gap) {
            gap = *prev - *edge;
        }
        edge++;
    }
    prev = prev_chars;
    max_char_gap = 0;
    for (i = 0; i < 4; i++, prev++) {
        *prev = *edge;
        if (*prev > max_char_gap) {
            max_char_gap = *prev;
        }
        edge++;
    }
    return gap;
}
