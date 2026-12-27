#include "game.h"

#define SCREEN_WIDTH 320
#define LEN_LIMIT 101

/*
 * @0001f4b0: draw two horizontal rules of len pixels, two rows apart,
 * starting at p. len is limited to LEN_LIMIT. When the length is below the
 * limit, the rules end in a vertical cap of three pixels (rows 0 to 2).
 */
void draw_rule_pair(unsigned char *p, unsigned char len,
    unsigned char colour)
{
    unsigned char count;
    unsigned char k;

    count = len;
    if (count > LEN_LIMIT) {
        count = LEN_LIMIT;
    }
    for (k = 0; k < count; k++) {
        *p = colour;
        p[2 * SCREEN_WIDTH] = colour;
        p++;
    }
    if (count < LEN_LIMIT) {
        *p = colour;
        p[SCREEN_WIDTH] = colour;
        p[2 * SCREEN_WIDTH] = colour;
    }
}
