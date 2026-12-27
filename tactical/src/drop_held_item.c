#include "game.h"

#define NO_ITEM (-1)
#define CELL_UNIT 16      /* pixels of one cell of the item grid */
#define SIDES 2           /* the grid of the ground, then the unit's */
#define LIST_END 0xff
#define TWO_BY_THREE_A 2  /* kinds of place that are 2 cells by 3 */
#define TWO_BY_THREE_B 3
#define SLOTS 170
#define LOAD_TIME 15      /* time units for loading a weapon */

/*
 * @00030560: put the held item (held_item_right) down where the player
 * clicked. list, then cells, are the places of the two grids: 4 bytes each
 * with the row in units of 8 pixels, the column in units of 16 and the kind
 * of place. On the place under the item: if it fits there, the unit pays
 * the time units and the item goes into the current slot (kinds 2 and 3 are
 * the hands). If not, and the item is ammunition of the weapon that lies
 * there and the weapon is empty, it is loaded. step_result says why
 * nothing was done: 1 too few time units, 5 wrong item, 6 already loaded.
 */
void drop_held_item(short mode, unsigned char *cells, unsigned char *list)
{
    unsigned char *p;
    struct battle_item_kind *item;
    struct key_slot *slot;
    struct key_slot *other;
    short is_free;
    short n;
    short x;
    unsigned char *grid;
    short y;
    short kind;
    short y_size;
    short top;
    short left;
    short i;
    short side;
    short cost;
    short x_size;
    struct battle_item_kind *wanted;

    if (left_clicks_taken & (held_item_right != NO_ITEM)
        & (item_in_hand == 0)) {
        item = &item_kinds[held_item_right];
        p = list;
        grid = p;
        top = saved_click_y - item->span_y * CELL_UNIT / 2 + 7;
        left = saved_click_x - item->span_x * CELL_UNIT / 2 + 7;
        n = 0;
        for (side = 0; side < SIDES; side++) {
            for (;;) {
                if (*p == LIST_END) {
                    break;
                }
                y = *p * 8;
                x = p[1] * 16;
                kind = p[2];
                if (kind == TWO_BY_THREE_A || kind == TWO_BY_THREE_B) {
                    y_size = 3 * CELL_UNIT;
                    x_size = 2 * CELL_UNIT;
                } else {
                    x_size = y_size = CELL_UNIT;
                }
                if ((y < top) & (top < y + y_size)
                        && (left > x) & (left < x + x_size)) {
                    if (grid_covered(held_item_right, n, grid) != 0) {
                        slot = &key_slots[held_slot];
                        if (is_cell_free_for_kind(held_item_right, n, grid,
                                side)
                                != 0) {
                            cost = drop_cost_table[held_hand][kind];
                            if (cost != -1) {
                                if (cost <= shown_unit->time_units) {
                                    play_sound(30, 63, saved_click_x);
                                    shown_unit->time_units -= cost;
                                    if (kind == TWO_BY_THREE_B) {
                                        shown_unit->left_hand
                                                = held_item_right;
                                    }
                                    if (kind == TWO_BY_THREE_A) {
                                        shown_unit->right_hand
                                                = held_item_right;
                                    }
                                    slot->kind = held_item_right;
                                    held_item_right = -1;
                                    held_item_left = -1;
                                    held_item_rounds = -1;
                                    slot->hand = n;
                                    if (side != 0) {
                                        slot->entry_index = moved_entry;
                                    } else {
                                        slot->entry_index = -1;
                                        if (active_side == 0) {
                                            slot->is_marked = 1;
                                        } else {
                                            slot->is_flagged = 1;
                                        }
                                        if (mode != 0) {
                                            slot->cell[0]
                                                    = shown_entry[0];
                                            slot->cell[1]
                                                    = shown_entry[1];
                                            slot->cell[2]
                                                    = shown_entry[2];
                                        }
                                        update_column_level(slot->cell[0],
                                                slot->cell[1],
                                                slot->cell[2]);
                                        slot->field_09[2] = cell_ground_level(
                                                slot->cell[0],
                                                slot->cell[1],
                                                slot->cell[2]);
                                    }
                                    item_in_hand = 1;
                                } else {
                                    step_result = 1;
                                }
                            }
                        } else {
                            wanted = &item_kinds[slot_kind];
                            if (wanted->ammo_1 == held_item_right
                                    || wanted->ammo_2 == held_item_right
                                    || wanted->ammo_3 == held_item_right) {
                                is_free = 1;
                                for (i = 0, other = key_slots; i < SLOTS;
                                i++, other++) {
                                    if (other->kind != -1
                                            && other->key == blocking_slot) {
                                        is_free = 0;
                                        break;
                                    }
                                }
                                if (is_free != 0) {
                                    if (shown_unit->time_units
                                            > LOAD_TIME - 1) {
                                        play_sound(29, 63, saved_click_x);
                                        shown_unit->time_units -= LOAD_TIME;
                                        slot->kind = held_item_right;
                                        held_item_right = -1;
                                        held_item_left = -1;
                                        held_item_rounds = -1;
                                        slot->key = blocking_slot;
                                        slot->hand = n;
                                        slot->is_shown = 0;
                                        if (side != 0) {
                                            slot->entry_index = moved_entry;
                                        } else {
                                            slot->entry_index = -1;
                                        }
                                        item_in_hand = 1;
                                    } else {
                                        step_result = 1;
                                    }
                                } else {
                                    step_result = 6;
                                }
                            } else {
                                step_result = 5;
                            }
                        }
                    }
                    break;
                }
                p += 4;
                n++;
            }
            p = cells;
            grid = p;
            n = 0;
        }
    }
}
