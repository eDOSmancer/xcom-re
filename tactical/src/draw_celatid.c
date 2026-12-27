#include "game.h"

#define LAST_FRAME 5

/*
 * @000477a0: draw a celatid: advance the frame counter of the unit (0 to
 * LAST_FRAME, then back to 0) and draw that frame. It has no facings. Unless
 * bit_0 of the unit is set, y is moved by its height.
 */
void draw_celatid(struct battle_unit *unit, short y, short x, short flags)
{
    short frame;
    unsigned short *table;
    int base;

    if (unit->bit_0 == 0) {
        y += unit->height;
    }
    frame = unit->anim_frame;
    base = unit->sprite_base;
    table = (unsigned short *)unit->sprite_table;
    frame++;
    if (frame > LAST_FRAME) {
        frame = 0;
    }
    unit->anim_frame = frame;
    draw_indexed_sprite(frame, base, table, y, x, flags);
}
