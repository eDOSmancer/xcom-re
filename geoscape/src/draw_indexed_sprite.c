#include "game.h"

/*
 * @0003c830: draw one 32-pixel-wide sprite at target. The sprite starts at
 * sprite_base plus the word offset offsets[index].
 */
void draw_indexed_sprite(void *target, short index, char *sprite_base,
                         unsigned short *offsets)
{
    offsets += index;
    sprite_base += *offsets;
    draw_sprite(target, sprite_base, 32);
}
