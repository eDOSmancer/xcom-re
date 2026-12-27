#include "game.h"

/*
 * @00048e40: draw one quarter (quarter 0 to 3) of a cyberdisc. Quarter 3
 * advances the frame counter anim_frame (wrapping to 0 at 8). The first
 * call uses the index facing + quarter * 8; if quarter is not zero a second
 * call uses an index taken from the frame counter (+0x28 for quarter 1,
 * +0x20 for quarter 2, +0x30 for quarter 3). y moves by height unless bit_0
 * is set.
 */
void draw_cyberdisc(struct battle_unit *unit, short y, short x, short quarter)
{
    unsigned char pose;
    unsigned short *table;
    short first_index;
    short frame;
    short second_index;
    int base;

    pose = unit->facing;
    base = unit->sprite_base;
    table = unit->sprite_table;
    if (unit->bit_0 == 0) {
        y += unit->height;
    }
    frame = unit->anim_frame;
    if (quarter == 3) {
        frame = frame + 1;
        if (frame >= 8) {
            frame = 0;
        }
        unit->anim_frame = frame;
    }
    if (quarter == 2) {
        second_index = frame + 0x20;
    }
    if (quarter == 1) {
        second_index = frame + 0x28;
    }
    if (quarter == 3) {
        second_index = frame + 0x30;
    }
    first_index = pose + quarter * 8;
    draw_indexed_sprite(first_index, base, table, y, x, 0);
    if (quarter != 0) {
        draw_indexed_sprite(second_index, base, table, y, x, 0);
    }
}
