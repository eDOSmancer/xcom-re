#include "game.h"

/*
 * @00036570: widest gap between the right edges of the previous glyph
 * (prev_edge) and the left edges of glyph `ch` (4 rows each). Then
 * remembers the glyph's edges in prev_edge and their maximum in
 * max_edge.
 */
short large_char_gap(unsigned char ch)
{
    short gap;
    short i;
    unsigned char *edge;
    unsigned char *prev;

    edge = glyph_edges + 8 * (ch - ' ');
    prev = prev_char_edges;
    gap = 0;
    for (i = 0; i < 4; i++, prev++) {
        if (*prev - *edge > gap) {
            gap = *prev - *edge;
        }
        edge++;
    }
    prev = prev_char_edges;
    max_edge = 0;
    for (i = 0; i < 4; i++, prev++) {
        *prev = *edge;
        if (*prev > max_edge) {
            max_edge = *prev;
        }
        edge++;
    }
    return gap;
}
