#include "game.h"

#define NO_ITEM 0xff
#define FACINGS 8
/* first frames of the parts, each with one frame for every facing */
#define RIGHT_ARM_BASE 8
#define LEGS_BASE 16
#define TORSO_BASE 24
#define WALK_BASE 31           /* the frames of a walk count from 1 */
#define LEFT_ARM_HOLD_BASE 99
#define RIGHT_ARM_HOLD_BASE 107
#define RIGHT_ARM_AIM_BASE 115
#define RIGHT_ARM_ONE_BASE 123

/*
 * @00047f50: draw a snakeman: two arms, legs, a torso and the item in its
 * hand, like draw_humanoid. The unit faces one of 8 directions (facing);
 * the order of the parts depends on it. A moving unit takes the walking
 * frames of the legs, and the parts above them are shifted by
 * walk_shift_y[moving]; the item moves sideways too (walk_shift_x). The
 * item is the one in the right or left hand, NO_ITEM for none; with both,
 * bit_5 of the unit chooses the right one. weapon_frame is only set, and
 * only used, when there is an item. Which arm is the left one is taken from
 * draw_humanoid, whose sprite sets stand in the same order.
 */
void draw_snakeman(struct battle_unit *unit, short y, short x,
                         short moving, short flags)
{
    unsigned short left_arm;
    short item_dy;
    unsigned short right_arm;
    unsigned short legs;
    unsigned short torso;
    short body_y;
    short body_x;
    short weapon_y;
    short weapon_x;
    short item;
    unsigned char facing;
    int base;
    signed char weapon_frame;
    unsigned short *table;
    short turned;             /* two directions further */
    struct battle_item_kind *kind;

    facing = unit->facing;
    left_arm = facing;
    right_arm = RIGHT_ARM_BASE + facing;
    legs = LEGS_BASE + facing;
    torso = TORSO_BASE + facing;
    base = unit->sprite_base;
    table = unit->sprite_table;
    body_y = y;
    body_x = x;
    if (moving != 0) {
        legs = moving;
        legs += facing * FACINGS + WALK_BASE;
        body_y = y + walk_shift_y[moving];
        if (facing < 3) {
            body_x += walk_shift_x[moving];
        }
        if (facing > 4 && facing < 7) {
            body_x -= walk_shift_x[moving];
        }
    }
    weapon_y = body_y;
    weapon_x = body_x;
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
                turned = facing;
                turned += 2;
                if (turned >= FACINGS) {
                    turned -= FACINGS;
                }
                right_arm = RIGHT_ARM_AIM_BASE + facing;
                weapon_frame = (kind->sprite_group << 3) + turned;
                item_dy = raised_item_dy[facing];
                weapon_y += item_dy;
                weapon_x += raised_item_dx[facing];
            } else {
                left_arm = LEFT_ARM_HOLD_BASE + facing;
                right_arm = RIGHT_ARM_HOLD_BASE + facing;
                weapon_frame = (kind->sprite_group << 3) + facing;
            }
        } else {
            right_arm = RIGHT_ARM_ONE_BASE + facing;
            weapon_frame = (kind->sprite_group << 3) + facing;
        }
    }
    if (unit->bit_0 == 0 && unit->height != 0) {
        y += unit->height;
        body_y += unit->height;
        weapon_y += unit->height;
    }
    switch (facing) {
    case 0:
        draw_indexed_sprite(left_arm, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(torso, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(right_arm, base, table, body_y, x,
                            flags);
        break;
    case 1:
        draw_indexed_sprite(left_arm, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        draw_indexed_sprite(torso, base, table, body_y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(right_arm, base, table, body_y, x,
                            flags);
        break;
    case 2:
        draw_indexed_sprite(left_arm, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        draw_indexed_sprite(torso, base, table, body_y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(right_arm, base, table, body_y, x,
                            flags);
        break;
    case 3:
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        draw_indexed_sprite(torso, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(left_arm, base, table, body_y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(right_arm, base, table, body_y, x,
                            flags);
        break;
    case 4:
        draw_indexed_sprite(right_arm, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        draw_indexed_sprite(torso, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(left_arm, base, table, body_y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        break;
    case 5:
        draw_indexed_sprite(right_arm, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(torso, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(left_arm, base, table, body_y, x,
                            flags);
        break;
    case 6:
        draw_indexed_sprite(right_arm, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(torso, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(left_arm, base, table, body_y, x,
                            flags);
        break;
    case 7:
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        draw_indexed_sprite(torso, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(left_arm, base, table, body_y, x,
                            flags);
        draw_indexed_sprite(right_arm, base, table, body_y, x,
                            flags);
        break;
    }
}
