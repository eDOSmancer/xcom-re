#include "game.h"

#define FACINGS 8        /* sprites of one group, one for each facing */
/* walk_frame 1 starts at this sprite plus the facing */
#define FIRST_GROUP 7

/*
 * @00048860: draw a civilian or a zombie, which have one picture for each
 * facing. A moving one (walk_frame 1 to 8) takes facing * 8 + 7 +
 * walk_frame instead. The unit is drawn lower by its height unless bit_0 is
 * set.
 */
void draw_civilian(struct battle_unit *unit, short y, short x,
                      short walk_frame, short flags)
{
    unsigned char facing;
    int base;
    unsigned short *table;
    short index;

    facing = unit->facing;
    base = unit->sprite_base;
    table = unit->sprite_table;
    if (unit->bit_0 == 0) {
        y += unit->height;
    }
    index = walk_frame;
    if (index != 0) {
        draw_indexed_sprite(index += facing * FACINGS + FIRST_GROUP, base,
                            table, y, x, flags);
    } else {
        /* index is 0 here; the original converts the sum, not the byte */
        draw_indexed_sprite(index + facing, base, table, y, x, flags);
    }
}
