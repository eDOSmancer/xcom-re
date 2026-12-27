#include "game.h"

#define FACINGS 8        /* pictures of one group */
#define SECOND_PART_BASE 0x60
#define THIRD_PART_BASE 0x40
#define LAST_QUARTER 3    /* the one with the third part */
#define Y_STEP_UP 4
#define LEG_FRAMES 32

/*
 * @000486e0: draw one quarter (quarter 0 to 3) of a tank. The first
 * part is at quarter * 8 + facing + rank * 32, with y moved by the unit's
 * height unless bit_0 is set. When rank is 1, the second part (quarter
 * != 0) is at 0x60 + quarter * 8 + anim_frame; quarter 3 then steps
 * anim_frame (0 to 7), and the position moves by the tables for the facing;
 * otherwise y moves up by 4. Quarter 3 draws a third part at
 * torso_part * 8 + 0x40 plus turn_offset turned with the unit.
 */
void draw_tank(struct battle_unit *unit, short y, short x, short flags,
        short quarter)
{
    int base = unit->sprite_base;
    short offset;
    unsigned short *table = unit->sprite_table;
    short index;
    unsigned char pose = unit->facing;
    short legs = unit->rank;
    short torso = unit->torso_part;
    short turn = unit->turn_offset;

    index = quarter * FACINGS;
    index += pose;
    index += legs * LEG_FRAMES;
    if (unit->bit_0 == 0 && unit->height != 0) {
        offset = unit->height;
        y += offset;
    }
    draw_indexed_sprite(index, base, table, y, x, flags);
    if (legs == 1) {
        if (quarter != 0) {
            offset = SECOND_PART_BASE + quarter * FACINGS;
            index = unit->anim_frame + offset;
            draw_indexed_sprite(index, base, table, y, x, flags);
            if (quarter == LAST_QUARTER) {
                if (++unit->anim_frame > FACINGS - 1) {
                    unit->anim_frame = 0;
                }
            }
        }
        y += pose_dy[pose];
        x += pose_dx[pose];
    } else {
        y -= Y_STEP_UP;
    }
    if (quarter == LAST_QUARTER) {
        turn = turn + pose;
        if (turn > FACINGS - 1) {
            turn = turn - FACINGS;
        }
        offset = torso * FACINGS + THIRD_PART_BASE;
        index = offset + turn;
        draw_indexed_sprite(index, base, table, y, x, flags);
    }
}
