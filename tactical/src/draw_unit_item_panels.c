#include "game.h"

#define NO_ITEM 0xff    /* the field value when nothing is held */

/*
 * @00045480: draws the item panels of the current unit (current_unit).
 * The item in left_hand (an item kind, see item_kinds) is drawn in the
 * first grid cell, with its sprite; then the value in attack_index is drawn
 * with a frame chosen by the values 0 to 7 of attack_index, or with right_hand
 * when attack_index is 0xff. Each panel keeps the last sprite it loaded in one
 * of two buffers (kind_sprite_buf, frame_sprite_buf). The number in shots_left
 * is shown after the second panel. Two sprites are drawn with
 * draw_small_number and find_slot_for_kind, as in the original.
 */
void draw_unit_item_panels(void)
{
    short item;
    short kind;
    short frame;
    short value;
    unsigned char slot_b;
    unsigned char *cell;
    unsigned char *dst;

    item = current_unit->left_hand;
    if (item != NO_ITEM) {
        cell = item_grid_address(0x94, 8, item);
        kind = item_kinds[item].bigob_index;
        if (kind == cached_item_kind) {
            draw_sprite(cell, kind_sprite_buf, 32);
        } else if (kind == cached_item_frame) {
            draw_sprite(cell, frame_sprite_buf, 32);
        } else {
            load_bigob_file(kind_sprite_buf, kind);
            cached_item_kind = kind;
            draw_sprite(cell, kind_sprite_buf, 32);
        }
        value = find_slot_for_kind(item, 0);
        dst = screen;
        dst += 0xb908;
        if (value != -1) {
            draw_small_number(value, 1, dst);
        }
    }

    slot_b = current_unit->attack_index;
    frame = current_unit->right_hand;
    if (slot_b != NO_ITEM) {
        if (slot_b == 0) {
            frame = 0x28;
        } else if (slot_b == 1) {
            frame = 0x2a;
        } else if (slot_b == 2) {
            frame = 0x36;
        } else if (slot_b == 3) {
            frame = 0x2b;
        } else if (slot_b == 4) {
            frame = 0x2b;
        } else if (slot_b == 5) {
            frame = 0x26;
        } else if (slot_b == 6) {
            frame = 0x22;
        } else if (slot_b == 7) {
            frame = 0x22;
        }
        dst = screen + 0xba18;
        if (frame == cached_item_kind) {
            draw_sprite(dst, kind_sprite_buf, 32);
        } else if (frame == cached_item_frame) {
            draw_sprite(dst, frame_sprite_buf, 32);
        } else {
            load_bigob_file(frame_sprite_buf, frame);
            cached_item_frame = frame;
            draw_sprite(dst, frame_sprite_buf, 32);
        }
        value = current_unit->shots_left;
        if (value != 0) {
            draw_small_number(value, 1, dst);
        }
    } else if (frame != NO_ITEM) {
        cell = item_grid_address(0x94, 0x118, frame);
        kind = item_kinds[frame].bigob_index;
        if (kind == cached_item_kind) {
            draw_sprite(cell, kind_sprite_buf, 32);
        } else if (kind == cached_item_frame) {
            draw_sprite(cell, frame_sprite_buf, 32);
        } else {
            load_bigob_file(frame_sprite_buf, kind);
            cached_item_frame = kind;
            draw_sprite(cell, frame_sprite_buf, 32);
        }
        value = find_slot_for_kind(frame, 1);
        dst = screen + 0xba18;
        if (value != -1) {
            draw_small_number(value, 1, dst);
        }
    }
}
