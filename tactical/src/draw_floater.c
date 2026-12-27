#include "game.h"

#define WALK_FRAMES 5        /* frames of the walking animation */
#define WALK_BASE 24         /* first walking frame */
#define STAND_BASE 16        /* first standing frame */
#define NO_ITEM 0xff

/*
 * @00047860: draw a floater: the legs, the torso and the arms, and the item
 * in the hand. The unit faces one of 8 directions (facing); the order in
 * which the parts are drawn depends on it, so that the weapon is behind the
 * body where it should be. A moving unit steps through its walking frames
 * (anim_frame) and is shifted by move_lift_px[moving]. The item is the one
 * in the right hand (right_hand) or left hand (left_hand), 0xff for none;
 * with both, bit_5 of the unit chooses the right one. The weapon's frames
 * follow from its kind and from is_raised of the unit. Inferred: `frame` is
 * one variable for the first frame of a body part and for the vertical
 * shift of the weapon.
 */
void draw_floater(struct battle_unit *unit, short y, short x, short moving,
                  short flags)
{
    short weapon_y;
    short item;
    short dir;
    unsigned short *table;
    short turned;
    short legs;
    short arms;
    signed char weapon_frame;
    unsigned char facing;
    short other;
    short torso;
    int base;
    struct battle_item_kind *kind;
    short weapon_x;
    short frame;

    facing = unit->facing;
    frame = (unsigned short)facing;
    torso = frame + 8;
    arms = frame;
    base = unit->sprite_base;
    table = unit->sprite_table;
    if (moving != 0) {
        dir = unit->anim_frame;
        legs = (unsigned short)facing * WALK_FRAMES + dir + WALK_BASE;
        dir++;
        if (dir >= WALK_FRAMES) {
            dir = 0;
        }
        unit->anim_frame = dir;
        y -= move_lift_px[moving];
    } else {
        frame = STAND_BASE;
        legs = frame + (unsigned short)facing;
        unit->anim_frame = 0;
    }
    weapon_y = y;
    weapon_x = x;
    if (unit->right_hand == NO_ITEM || unit->left_hand == NO_ITEM) {
        item = unit->right_hand;
        if (item == NO_ITEM) {
            item = unit->left_hand;
        }
    } else {
        item = unit->bit_5 ? unit->right_hand : unit->left_hand;
    }
    if (item != NO_ITEM) {
        kind = item_kinds;
        kind += item;
        if (kind->is_two_handed != 0) {
            if (unit->is_raised != 0) {
                turned = 2;
                turned += facing;
                if (turned >= 8) {
                    turned -= 8;
                }
                weapon_frame = (kind->sprite_group << 3) + turned;
                arms = 83 + (unsigned short)facing;
                frame = raised_item_dy[facing];
                other = raised_item_dx[facing];
                weapon_y += frame;
                weapon_x += other;
            } else {
                torso = 67 + (unsigned short)facing;
                arms = 75 + (unsigned short)facing;
                weapon_frame = (kind->sprite_group << 3) + facing;
            }
        } else {
            arms = 91 + (unsigned short)facing;
            weapon_frame = (kind->sprite_group << 3) + facing;
        }
    }
    if (unit->bit_0 == 0 && unit->height != 0) {
        y += unit->height;
        weapon_y += unit->height;
    }
    switch (facing) {
    case 0:
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(torso, base, table, y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        draw_indexed_sprite(arms, base, table, y, x,
                            flags);
        break;
    case 1:
        draw_indexed_sprite(torso, base, table, y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(arms, base, table, y, x,
                            flags);
        break;
    case 2:
        draw_indexed_sprite(torso, base, table, y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(arms, base, table, y, x,
                            flags);
        break;
    case 3:
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        draw_indexed_sprite(torso, base, table, y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(arms, base, table, y, x,
                            flags);
        break;
    case 4:
        draw_indexed_sprite(arms, base, table, y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(torso, base, table, y, x,
                            flags);
        break;
    case 5:
        draw_indexed_sprite(arms, base, table, y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        draw_indexed_sprite(torso, base, table, y, x,
                            flags);
        break;
    case 6:
        draw_indexed_sprite(arms, base, table, y, x,
                            flags);
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        draw_indexed_sprite(torso, base, table, y, x,
                            flags);
        break;
    case 7:
        if (item != NO_ITEM) {
            draw_indexed_sprite(weapon_frame, handob_pck, handob_tab,
                                weapon_y, weapon_x, flags);
        }
        draw_indexed_sprite(torso, base, table, y, x,
                            flags);
        draw_indexed_sprite(arms, base, table, y, x,
                            flags);
        draw_indexed_sprite(legs, base, table, y, x,
                            flags);
        break;
    }
}
