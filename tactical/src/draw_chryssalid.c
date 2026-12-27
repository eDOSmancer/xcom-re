#include "game.h"

#define FACINGS 8
#define STEP_SPRITES 24
#define STEP_BASE 31 /* sprites 32 on; steps count from 1 */

/*
 * @00048ae0: draw a chryssalid out of four parts, three that walk (arms and
 * legs, inferred) and one that does not (the torso). Standing, the sprites
 * are in groups of eight, one sprite per facing; walking (`step` 1 to 8),
 * there are 24 sprites per facing, eight steps for each of three quarters.
 * The fourth quarter (`part_3`) does not change with the step; instead it
 * moves by one pixel at steps 1, 3, 5 and 7. The facing decides in which
 * order the quarters are drawn, it seems so that the near ones cover the
 * far ones; facings with the same order are written out one by one in the
 * original too.
 */
void draw_chryssalid(struct battle_unit *unit, short y, short x,
        short step, short flags)
{
    short part_3_y;
    unsigned short part_2;
    unsigned short part_0;
    unsigned short part_3;
    unsigned char facing;
    unsigned short part_1;
    unsigned short *table;
    int base;

    base = unit->sprite_base;
    part_3_y = y;
    table = unit->sprite_table;
    part_0 = facing = unit->facing;
    part_1 = FACINGS + part_0;
    part_2 = 2 * FACINGS + part_0;
    part_3 = 3 * FACINGS + part_0;
    if (step != 0) {
        part_2 = STEP_BASE + 16 + facing * STEP_SPRITES + step;
        part_0 = STEP_BASE + facing * STEP_SPRITES + step;
        part_1 = STEP_BASE + 8 + facing * STEP_SPRITES + step;
        if (step == 1 || step == 5) {
            part_3_y++;
        }
        if (step == 3 || step == 7) {
            part_3_y--;
        }
    }
    if (unit->bit_0 == 0 && unit->height != 0) {
        y += unit->height;
        part_3_y += unit->height;
    }
    switch (facing) {
    case 0:
        draw_indexed_sprite(part_0, base, table, y, x, flags);
        draw_indexed_sprite(part_2, base, table, y, x, flags);
        draw_indexed_sprite(part_3, base, table, part_3_y, x, flags);
        draw_indexed_sprite(part_1, base, table, y, x, flags);
        break;
    case 1:
        draw_indexed_sprite(part_0, base, table, y, x, flags);
        draw_indexed_sprite(part_2, base, table, y, x, flags);
        draw_indexed_sprite(part_3, base, table, part_3_y, x, flags);
        draw_indexed_sprite(part_1, base, table, y, x, flags);
        break;
    case 2:
        draw_indexed_sprite(part_0, base, table, y, x, flags);
        draw_indexed_sprite(part_2, base, table, y, x, flags);
        draw_indexed_sprite(part_3, base, table, part_3_y, x, flags);
        draw_indexed_sprite(part_1, base, table, y, x, flags);
        break;
    case 3:
        draw_indexed_sprite(part_2, base, table, y, x, flags);
        draw_indexed_sprite(part_3, base, table, part_3_y, x, flags);
        draw_indexed_sprite(part_0, base, table, y, x, flags);
        draw_indexed_sprite(part_1, base, table, y, x, flags);
        break;
    case 4:
        draw_indexed_sprite(part_1, base, table, y, x, flags);
        draw_indexed_sprite(part_2, base, table, y, x, flags);
        draw_indexed_sprite(part_3, base, table, part_3_y, x, flags);
        draw_indexed_sprite(part_0, base, table, y, x, flags);
        break;
    case 5:
        draw_indexed_sprite(part_1, base, table, y, x, flags);
        draw_indexed_sprite(part_2, base, table, y, x, flags);
        draw_indexed_sprite(part_3, base, table, part_3_y, x, flags);
        draw_indexed_sprite(part_0, base, table, y, x, flags);
        break;
    case 6:
        draw_indexed_sprite(part_1, base, table, y, x, flags);
        draw_indexed_sprite(part_2, base, table, y, x, flags);
        draw_indexed_sprite(part_3, base, table, part_3_y, x, flags);
        draw_indexed_sprite(part_0, base, table, y, x, flags);
        break;
    case 7:
        draw_indexed_sprite(part_0, base, table, y, x, flags);
        draw_indexed_sprite(part_1, base, table, y, x, flags);
        draw_indexed_sprite(part_2, base, table, y, x, flags);
        draw_indexed_sprite(part_3, base, table, part_3_y, x, flags);
        break;
    }
}
