#include "game.h"

#define FIRST_PALETTE_COLOUR 0xe0   /* 224 */
#define PALETTE_COLOURS 0x10        /* 16 colours */

/*
 * @00045a90: load palette set `set` (1-based) into colours 224 to 239.
 * Nothing is done if that set is already loaded.
 */
void load_palette_set(short set)
{
    short index;

    if (set != palette_set) {
        palette_set = set;
        set -= 1;
        index = set;
        set_palette_range(palette_sets[index].rgb, FIRST_PALETTE_COLOUR,
            PALETTE_COLOURS);
    }
}
