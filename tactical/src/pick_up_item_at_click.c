#include "game.h"

/*
 * @00030340: when nothing is picked (held_item_right is -1, item_in_hand is 0)
 * and left_clicks_taken is set, find the marked key slot whose item box
 * (position from `cells` or `list`, size from its item kind) holds the point
 * (saved_click_y, saved_click_x), and pick that item up: the slot is emptied,
 * held_item_right / held_item_rounds take its item and flag, and the slot that
 * refers back to it (by key) goes to held_item_left / held_pair_slot.
 */
void pick_up_item_at_click(unsigned char *cells, unsigned char *list)
{
    int can_pick;
    int test;
    short i;
    short j;
    short y;
    short x;
    short z;
    struct key_slot *slot;
    struct battle_item_kind *kind;
    unsigned char *p;

    /* with the three tests in one expression two registers differ */
    can_pick = held_item_right == -1;
    test = left_clicks_taken;
    can_pick &= test;
    test = item_in_hand == 0;
    if (can_pick & test) {
        for (i = 0, slot = key_slots; i < 170; i++, slot++) {
            if (slot->kind != -1 && slot->is_shown) {
                kind = &item_kinds[slot->kind];
                if (slot->entry_index == -1) {
                    p = list;
                } else {
                    p = cells;
                }
                p += slot->hand * 4;
                y = p[1] << 4;
                x = p[0] << 3;
                z = p[2];
                if (z == 2 || z == 3) {
                    x += (3 - kind->span_y) * 8;
                    y += (2 - kind->span_x) * 8;
                }
                if ((x < saved_click_y)
                        & (saved_click_y < x + kind->span_y * 16)
                        && (y < saved_click_x)
                        & (saved_click_x < y + kind->span_x * 16)) {
                    if (z == 3) {
                        shown_unit->left_hand = 255;
                    }
                    if (z == 2) {
                        shown_unit->right_hand = 255;
                    }
                    held_slot = i;
                    held_hand = z;
                    held_item_right = slot->kind;
                    slot->kind = -1;
                    held_item_left = -1;
                    if (kind->is_ammo != 0) {
                        held_item_rounds = slot->rounds_or_fuse;
                    }
                    for (j = 0, slot = key_slots; j < 170; j++, slot++) {
                        if (slot->kind != -1
                                && slot->key == held_slot) {
                            held_pair_slot = j;
                            held_item_left = slot->kind;
                            held_item_rounds = slot->rounds_or_fuse;
                            break;
                        }
                    }
                    item_in_hand = 1;
                    return;
                }
            }
        }
    }
}
