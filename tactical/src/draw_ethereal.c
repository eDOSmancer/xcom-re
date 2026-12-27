#include "game.h"

#define FACINGS 8        /* sprites of one group, one for each facing */
#define FIRST_GROUP 7    /* group 1 starts at this sprite plus the facing */
#define NO_ITEM 0xff

/*
 * @000488e0: draw an ethereal: one picture for the unit and one for the
 * item, which is drawn before the unit when it faces 6, 7 or 0, after it
 * when it faces 1 to 5. A two-handed item that is raised (is_raised) is
 * turned two facings on and moved by the offsets of the facing. A group
 * other than 0 selects the unit's set for facing * 8 + 7 + group.
 */
void draw_ethereal(struct battle_unit *unit, short y, short x,
                         short group, short flags)
{
    int direction;
    int base;
    unsigned short *table;
    struct battle_item_kind *kind;
    short item_y;
    short item_x;
    short turned;
    short index;
    short item;
    unsigned char facing;

    facing = unit->facing;
    item_x = x;
    item_y = y;
    base = unit->sprite_base;
    table = unit->sprite_table;
    if (unit->right_hand == NO_ITEM || unit->left_hand == NO_ITEM) {
        item = unit->right_hand;
        if (item == NO_ITEM) {
            item = unit->left_hand;
        }
    } else {
        item = unit->bit_5 ? unit->right_hand : unit->left_hand;
    }
    if (item != NO_ITEM) {
        kind = &item_kinds[item];
        if (kind->is_two_handed != 0) {
            if (unit->is_raised != 0) {
                turned = facing + 2;
                if (turned >= FACINGS) {
                    turned -= FACINGS;
                }
                index = kind->sprite_group * FACINGS + turned;
                item_y += raised_item_dy[facing];
                item_x += raised_item_dx[facing];
            } else {
                direction = facing;
                index = kind->sprite_group * FACINGS + direction;
            }
        } else {
            index = kind->sprite_group * FACINGS + facing;
        }
    }
    if ((facing >= 6 || facing == 0) && item != NO_ITEM) {
        draw_indexed_sprite(index, handob_pck, handob_tab, item_y, item_x,
                            flags);
    }
    if (group != 0) {
        draw_indexed_sprite(facing * FACINGS + FIRST_GROUP + group, base,
                            table, y, x, flags);
    } else {
        draw_indexed_sprite(facing, base, table, y, x, flags);
    }
    if (facing < 6 && facing > 0 && item != NO_ITEM) {
        draw_indexed_sprite(index, handob_pck, handob_tab, item_y, item_x,
                            flags);
    }
}
