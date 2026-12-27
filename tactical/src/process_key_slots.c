#include "game.h"

/*
 * @00035ca0: go through the 170 key slots. A slot with a key that
 * counts (kind 1 or 3, see item_kinds) is handled with play_effect
 * and then its key is cleared; the map is marked and redrawn after.
 */
void process_key_slots(void)
{
    struct battle_unit *unit;
    struct battle_item_kind *kind;
    struct entry14 *entry;
    unsigned char *table;
    short count;
    short flag;

    current_key_slot = key_slots;
    for (count = 0; count < 170; count++) {
        if (current_key_slot->kind != -1
                && current_key_slot->rounds_or_fuse != 0) {
            kind = &item_kinds[current_key_slot->kind];
            if (kind->trigger_mode == 1 || kind->trigger_mode == 3) {
                if (current_key_slot->rounds_or_fuse <= turn_count
                    && current_key_slot->entry_index == -1) {
                    /* dead code in the original: entry_index is -1 here */
                    if (current_key_slot->entry_index != -1) {
                        entry = &entries[current_key_slot->entry_index];
                        current_key_slot->cell[0] = entry->y;
                        current_key_slot->cell[1] = entry->x;
                        current_key_slot->cell[2] = entry->level;
                    }
                    if (kind->trigger_mode == 1) {
                        flag = 0;
                    }
                    if (kind->trigger_mode == 3) {
                        flag = 1;
                    }
                    current_entry = &entries[
                        current_key_slot->field_09[0]];
                    current_unit = current_entry->source;
                    play_effect(current_key_slot->cell[1],
                                 current_key_slot->cell[0],
                                 current_key_slot->cell[2],
                                 kind->damage, 2, 5, flag);
                    current_key_slot->kind = -1;
                    if (current_key_slot->entry_index != -1) {
                        entry = &entries[current_key_slot->entry_index];
                        unit = entry->source;
                        table = slot_rows[(short)unit->torso_part];
                        if (table[current_key_slot->hand * 4
                                  + 2] == 3) {
                            unit->left_hand = 0xff;
                        }
                        if (table[current_key_slot->hand * 4
                                  + 2] == 2) {
                            unit->right_hand = 0xff;
                        }
                    }
                    mark_slots_on_flagged_cells();
                    mark_cells_with_bit2();
                    draw_view_window();
                    copy_screen_range(1, screen, screen + 0xb400);
                    call_with_low_word(0x14);
                }
            }
        }
        current_key_slot++;
    }
}
