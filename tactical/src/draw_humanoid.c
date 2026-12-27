#include "game.h"

/*
 * @00046f40: draw a soldier, a sectoid or a muton as layers of sprites, in
 * the order that suits the way it faces (0 to 7). Each layer has a set of
 * eight sprites, one for each way: left arm (from 0), right arm (from 8),
 * legs (from 16) and torso (from 32); a walking step (walk_frame 1 to 7),
 * kneeling and an item in the hands pick other sets. The item comes from
 * the item sprites. y and x are the place on the screen, flags go to every
 * draw call. item_dy moves an item that is only held; step_mode is added to
 * the height of an aimed one, and -2 takes the bob of a step from a table.
 */
void draw_humanoid(struct battle_unit *unit, short y, short x,
                      short walk_frame, short flags, short item_dy,
                      short step_mode)
{
    unsigned short right_arm;
    unsigned char dir;
    int base;
    short x_item;
    short turned;
    short item;
    short item_sprite;
    short y_torso;
    short y_left = 0;        /* the three start values are inferred */
    unsigned short left_arm;
    short y_hand = 0;
    short y_right;
    short y_item;
    struct battle_item_kind *kind;
    unsigned short legs;
    unsigned short *table = NULL;
    unsigned short torso;

    dir = unit->facing;
    base = unit->sprite_base;
    table = unit->sprite_table;
    y_torso = y;
    y_left = y;
    y_right = y;
    left_arm = dir;
    right_arm = 8 + dir;
    legs = 16 + dir;
    torso = 32 + dir;
    if (unit->unit_kind == KIND_XCOM_2 && unit->bit_1) {
        torso += 0xeb;
    }
    if (unit->unit_kind < KIND_XCOM_2 && unit->is_female != 0) {
        torso = 0x10b + dir;
    }
    if (unit->bit_2) {
        legs = 0x113 + dir;
    } else if (walk_frame != 0) {
        legs = 0x37 + dir * 24 + walk_frame;
        left_arm = 0x27 + dir * 24 + walk_frame;
        right_arm = 0x2f + dir * 24 + walk_frame;
        if (step_mode == -2) {
            y_torso += walk_bob_y[walk_frame];
        } else {
            if (walk_frame == 1 || walk_frame == 5) {
                y_torso++;
            }
            if (walk_frame == 3 || walk_frame == 7) {
                y_torso--;
            }
        }
    } else if (unit->is_kneeling) {
        legs = 0x18 + dir;
        y_torso += 4;
        y_left += 4;
        y_right += 4;
    }
    y_item = y_torso;
    x_item = x;
    /* The item in the only full hand, else that of the hand in use. */
    if (unit->right_hand == 0xff || unit->left_hand == 0xff) {
        item = unit->right_hand;
        if (item == 0xff) {
            item = unit->left_hand;
        }
    } else {
        item = unit->bit_5 ? unit->right_hand : unit->left_hand;
    }
    if (item != 0xff) {
        kind = &item_kinds[item];
        y_hand = y_item + item_dy;
        if (kind->is_two_handed != 0) {
            y_left = y_torso;
            y_right = y_torso;
            if (unit->is_raised != 0) {
                turned = dir;
                turned += 2;
                if (turned >= 8) {
                    turned -= 8;
                }
                left_arm = 0xf0 + dir;
                right_arm = 0x100 + dir;
                item_sprite = kind->sprite_group * 8 + turned;
                y_item += raised_item_dy[dir] + step_mode;
                x_item += raised_item_dx[dir];
            } else {
                left_arm = 0xf0 + dir;
                right_arm = 0xf8 + dir;
                item_sprite = kind->sprite_group * 8 + dir;
                y_item = y_hand;
            }
        } else {
            y_right = y_torso;
            right_arm = 0xe8 + dir;
            item_sprite = kind->sprite_group * 8 + dir;
            y_item = y_hand;
        }
    }
    if (unit->bit_0 == 0 && unit->height != 0) {
        y += unit->height;
        y_torso += unit->height;
        y_item += unit->height;
        y_left += unit->height;
        y_right += unit->height;
    }

    switch (dir) {
    case 0:
        draw_indexed_sprite(left_arm, base, table, y_left, x, flags);
        draw_indexed_sprite(legs, base, table, y, x, flags);
        if (item != 0xff) {
            draw_indexed_sprite(item_sprite, handob_pck, handob_tab,
                                y_item, x_item, flags);
        }
        draw_indexed_sprite(torso, base, table, y_torso, x, flags);
        draw_indexed_sprite(right_arm, base, table, y_right, x, flags);
        break;
    case 1:
        draw_indexed_sprite(left_arm, base, table, y_left, x, flags);
        draw_indexed_sprite(legs, base, table, y, x, flags);
        draw_indexed_sprite(torso, base, table, y_torso, x, flags);
        if (item != 0xff) {
            draw_indexed_sprite(item_sprite, handob_pck, handob_tab,
                                y_item, x_item, flags);
        }
        draw_indexed_sprite(right_arm, base, table, y_right, x, flags);
        break;
    case 2:
        draw_indexed_sprite(left_arm, base, table, y_left, x, flags);
        draw_indexed_sprite(legs, base, table, y, x, flags);
        draw_indexed_sprite(torso, base, table, y_torso, x, flags);
        if (item != 0xff) {
            draw_indexed_sprite(item_sprite, handob_pck, handob_tab,
                                y_item, x_item, flags);
        }
        draw_indexed_sprite(right_arm, base, table, y_right, x, flags);
        break;
    case 3:
        draw_indexed_sprite(legs, base, table, y, x, flags);
        draw_indexed_sprite(torso, base, table, y_torso, x, flags);
        draw_indexed_sprite(left_arm, base, table, y_left, x, flags);
        draw_indexed_sprite(right_arm, base, table, y_right, x, flags);
        if (item != 0xff) {
            draw_indexed_sprite(item_sprite, handob_pck, handob_tab,
                                y_item, x_item, flags);
        }
        break;
    case 4:
        draw_indexed_sprite(right_arm, base, table, y_right, x, flags);
        draw_indexed_sprite(legs, base, table, y, x, flags);
        draw_indexed_sprite(torso, base, table, y_torso, x, flags);
        draw_indexed_sprite(left_arm, base, table, y_left, x, flags);
        if (item != 0xff) {
            draw_indexed_sprite(item_sprite, handob_pck, handob_tab,
                                y_item, x_item, flags);
        }
        break;
    case 5:
        draw_indexed_sprite(right_arm, base, table, y_right, x, flags);
        draw_indexed_sprite(legs, base, table, y, x, flags);
        if (item != 0xff) {
            draw_indexed_sprite(item_sprite, handob_pck, handob_tab,
                                y_item, x_item, flags);
        }
        draw_indexed_sprite(torso, base, table, y_torso, x, flags);
        draw_indexed_sprite(left_arm, base, table, y_left, x, flags);
        break;
    case 6:
        draw_indexed_sprite(right_arm, base, table, y_right, x, flags);
        draw_indexed_sprite(legs, base, table, y, x, flags);
        if (item != 0xff) {
            draw_indexed_sprite(item_sprite, handob_pck, handob_tab,
                                y_item, x_item, flags);
        }
        draw_indexed_sprite(torso, base, table, y_torso, x, flags);
        draw_indexed_sprite(left_arm, base, table, y_left, x, flags);
        break;
    case 7:
        if (item != 0xff) {
            draw_indexed_sprite(item_sprite, handob_pck, handob_tab,
                                y_item, x_item, flags);
        }
        draw_indexed_sprite(left_arm, base, table, y_left, x, flags);
        draw_indexed_sprite(right_arm, base, table, y_right, x, flags);
        draw_indexed_sprite(legs, base, table, y, x, flags);
        draw_indexed_sprite(torso, base, table, y_torso, x, flags);
        break;
    }
}
