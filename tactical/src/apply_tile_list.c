#include "game.h"

#define LIST_END 0xff

/*
 * @00030160: call mark_tile_edges for each entry of a list, up to LIST_END. An
 * entry has 4 bytes: x, y, one that is not used here, and the kind.
 */
void apply_tile_list(unsigned char *entry)
{
    unsigned char x;
    unsigned char y;
    unsigned char kind;

    while (*entry != LIST_END) {
        x = *entry++;
        y = *entry;
        entry += 2;
        kind = *entry++;
        mark_tile_edges(x, y, kind);
    }
}
