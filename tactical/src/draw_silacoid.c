#include "game.h"

#define LAST_FRAME 5

/*
 * @000477f0: draw a silacoid: advance the frame counter of the unit (0 to
 * 5, then back to 0) and draw that frame. It has no facings. Unless bit_0
 * of the unit is set, y is moved by its height.
 */
void draw_silacoid(struct battle_unit *unit, short y, short x)
{
    int base;
    unsigned short *table;
    short frame;

    base = unit->sprite_base;
    table = unit->sprite_table;
    if (unit->bit_0 == 0) {
        y += unit->height;
    }
    frame = unit->anim_frame;
    frame++;
    if (frame > LAST_FRAME) {
        frame = 0;
    }
    unit->anim_frame = frame;
    draw_indexed_sprite(frame, base, table, y, x, 0);
}
