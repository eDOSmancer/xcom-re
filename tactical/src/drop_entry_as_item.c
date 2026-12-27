#include "game.h"

#define GROUP_LEN       4       /* entries handled together */
#define KEY_SLOTS       170     /* slots of key_slots */
#define NO_ITEM         255
#define TEXT_COLOUR     16

/*
 * @000248b0: lay the unit of the entry at index down. Its entries go out of
 * use and each of its cells gets a key slot that stands for it, whose kind
 * counts up from unk_26[0] of the unit; a cell for which no slot is free is
 * left as it is. The key slots that the unit held are put on its cell. If no
 * slot at all is free, the unit only gets stun one below its health.
 * For a unit of side 0 without bit_6 a message with its name waits for a
 * click.
 */
void drop_entry_as_item(short index)
{
    short k;
    short colour;
    struct entry14 *part;
    short y;
    short base;
    short n;
    short i;
    struct entry14 *e;
    struct key_slot *slot;
    short x;
    short j;
    struct battle_unit *unit;
    short mark;
    short clicked;

    e = &entries[index];
    mark = e->taken_over;
    unit = e->source;
    no_op(20);
    i = find_free_key_slot();
    if (e->in_group != 0) {
        n = GROUP_LEN;
        e -= e->part;
    } else {
        n = 1;
    }
    if (i != -1) {
        if (unit->unk_47[0] != 0) {
            DAT_000922ee = 1;
        }
        slot = key_slots;
        for (j = 0; j < KEY_SLOTS; j++, slot++) {
            if (slot->kind != -1 && slot->entry_index == index) {
                slot->entry_index = -1;
                slot->cell[0] = e->y;
                slot->cell[1] = e->x;
                slot->cell[2] = e->level;
                slot->field_09[2] = cell_ground_level(slot->cell[0],
                                                      slot->cell[1],
                                                      slot->cell[2]);
            }
        }
        unit->left_hand = NO_ITEM;
        unit->right_hand = NO_ITEM;
        /*
         * turn_entry_into_slots changes the side here. This else belongs to
         * the inner if: a group goes to side 0, a single entry ends on side
         * 1, and the last if is never true.
         */
        if (e->bit_6 != 0 && e->side != 0) {
            e->side = 0;
            if (e->in_group != 0) {
                e[1].side = 0;
                e[2].side = 0;
                e[3].side = 0;
            } else {
                e->side = 1;
                if (e->in_group != 0) {
                    e[1].side = 1;
                    e[2].side = 1;
                    e[3].side = 1;
                }
            }
        }
        part = e;
        y = e->y;
        x = e->x;
        base = unit->unk_26[0];
        /* a large unit: the first row, then the second from its left end */
        for (k = 0; k < n; k++) {
            if (i != -1) {
                slot = &key_slots[i];
                slot->kind = base;
                slot->cell[0] = y;
                slot->cell[1] = x;
                slot->cell[2] = e->level;
                slot->is_marked = mark;
                slot->is_flagged = mark;
                slot->entry_index = -1;
                if (sounds_off == 0) {
                    if (active_side == 0) {
                        slot->is_marked = 1;
                    } else {
                        slot->is_flagged = 1;
                    }
                }
                slot->rounds_or_fuse = index;
                slot->key = -1;
                slot->is_shown = 0;
                slot->field_09[0] = unit->unit_kind;
                slot->field_09[1] = unit->rank;
                slot->bit_3 = 1;
                update_column_level(slot->cell[0], slot->cell[1],
                                    slot->cell[2]);
                slot->field_09[2] = cell_ground_level(slot->cell[0],
                                                      slot->cell[1],
                                                      slot->cell[2]);
                unit->time_units = 0;
                unit->energy = 0;
                part->is_active = 0;
                if (k == 1) {
                    x--;
                    y++;
                } else {
                    x++;
                }
                base++;
                part++;
            }
            i = find_free_key_slot();
        }
        if (e->side == 0 && e->bit_6 == 0) {
            clicked = 0;
            colour = TEXT_COLOUR;
            draw_nested_frame(48, 50, 88, 220, 1);
            text_centre_x = 160;
            draw_text(unit->name + 1, colour, 64, 80, 0);
            text_centre_x = 160;
            draw_text(game_text[108], colour, 80, 80, 0);
            draw_button(112, 100, 18, 120, colour,
                        game_text[77]);
            copy_to_screen(1);
            wait_for_flag();
            if (DAT_00073a46 != 0) {
                redraw_mouse_cursor();
            }
            while (clicked == 0) {
                clicked = click_box_under_mouse();
            }
            if (DAT_00073a46 != 0) {
                hide_cursor();
            }
        }
    } else {
        unit->stun = unit->health - 1;
    }
    no_op(21);
}
