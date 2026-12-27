#include "game.h"

#define ENTRIES 80
#define PITCH 320           /* bytes in a screen line */
#define TILE 8              /* half a cell of an item picture */
#define PANEL_LEFT 272      /* place of the picture of item held_item_left */
#define PANEL_TOP 88

/* the entry whose things are shown */
#define SHOWN ((struct entry14 *)shown_entry)

/*
 * @00031590: the inventory screen as a loop of its own, for all units of
 * side 0 in turn, before the battle: the player leaves it with the button at
 * the top or with the other mouse button, when nothing is picked, and
 * also when there is no unit to show. Time units are filled up again in
 * every round. The arrows and the other parts work as in show_entry_items.
 */
void run_inventory_screen(void)
{
    int x;
    struct entry14 *holder;
    short item;
    struct battle_item_kind *kind;
    short torso;
    short forward = 1;
    unsigned char *cells;
    int y;
    short back = 0;
    int line;
    short load = 0;
    short wrapped;
    short wrapped_back;
    short leave = 0;

    moved_entry = -1;
    left_clicks_taken = 0;
    right_clicks_taken = 0;
    file_name_digit = 0xff;
    slot_search_start = 0;
    while (!leave || held_item_right != -1) {
        if (forward != 0) {
            wrapped = 0;
            do {
                moved_entry++;
                if (moved_entry == ENTRIES) {
                    moved_entry = 0;
                    if (wrapped != 0) {
                        right_clicks_taken = 1;
                        break;
                    }
                    wrapped = 1;
                }
                shown_entry = (unsigned char *)&entries[moved_entry];
            } while (!SHOWN->is_active || SHOWN->side != 0
                     || SHOWN->in_group);
            forward = 0;
            if (right_clicks_taken != 0) {
                break;
            }
            load = 1;
        }
        if (back != 0) {
            wrapped_back = 0;
            do {
                if (moved_entry == 0) {
                    moved_entry = ENTRIES - 1;
                    if (wrapped_back != 0) {
                        right_clicks_taken = 1;
                        break;
                    }
                    wrapped_back = 1;
                } else {
                    moved_entry--;
                }
                shown_entry = (unsigned char *)&entries[moved_entry];
            } while (!SHOWN->is_active || SHOWN->side != 0
                     || SHOWN->in_group);
            load = 1;
            back = 0;
        }
        if (load != 0) {
            shown_entry = (unsigned char *)&entries[moved_entry];
            shown_unit = SHOWN->source;
            current_unit = shown_unit;
            slot_search_start = 0;
            file_name_digit = current_unit->armour_worn;
            place_entry_items(0, moved_entry, shown_entry);
            loaded_mode = 0;
            load = 0;
            load_mode_files(6);
        }
        clear_screen(1);
        unpack_picture(load_buffer, screen);
        saved_click_y = click_y;
        saved_click_x = click_x;
        left_clicks_taken = take_counter(1);
        right_clicks_taken = take_counter(2);
        if (left_clicks_taken != 0) {
            if (held_item_right == -1 && saved_click_y < 22) {
                if (saved_click_x >= 273 && saved_click_x <= 296) {
                    back = 1;
                }
                if (saved_click_x >= 297 && saved_click_x <= 320) {
                    forward = 1;
                }
                if (saved_click_x >= 236 && saved_click_x <= 272) {
                    leave = 1;
                }
            }
            if (saved_click_x > 287 && saved_click_y > 136
                    && saved_click_y < 152) {
                if (first_unshown_slot != -1) {
                    slot_search_start = first_unshown_slot;
                } else {
                    slot_search_start = 0;
                }
                place_entry_items(0, moved_entry, shown_entry);
            }
        }
        if (right_clicks_taken != 0 && held_item_right == -1) {
            leave = 1;
        }
        torso = shown_unit->torso_part;
        cells = slot_rows[torso];
        draw_panel(torso);
        draw_text(shown_unit->name + 1, 0x40, 0, 0, 0);
        pick_up_item_at_click(cells, panel_entries);
        drop_held_item(0, cells, panel_entries);
        pick_pair_drop();
        if (mouse_button == 0) {
            item_in_hand = 0;
        }
        if (held_item_left != -1) {
            mark_tile_edges(11, 17, 4);
            item = held_item_left;
            kind = &item_kinds[item];
            y = PANEL_TOP;
            y += (3 - kind->span_y) * TILE;
            line = (int)screen + y * PITCH;
            x = 2 - kind->span_x;
            x = line + PANEL_LEFT + x * TILE;
            DAT_0008ca7c = x;
            draw_sprite((void *)DAT_0008ca7c,
                        bigobs_pictures
                        + ((unsigned short *)bigobs_table)[kind->bigob_index],
                        32);
        }
        if (held_item_right != -1) {
            draw_item_at_mouse(held_item_right);
            if (key_slots[held_slot].bit_3) {
                holder = &entries[key_slots[held_slot].rounds_or_fuse];
                draw_text(holder->source->name + 1, 0x30, 20, 0, 1);
            } else {
                draw_text(game_text[item_name_text[held_item_right]],
                          0x30, 20, 0, 1);
            }
        }
        if (held_item_rounds != -1) {
            if (language == 0) {
                draw_text(label_ammo, 0x40, 64, 272, 1);
            } else {
                draw_text(label_ammo, 0x40, 64, 252, 1);
            }
            draw_number(held_item_rounds, 0x10, text_x, 1);
        }
        shown_unit->time_units = shown_unit->max_time_units;
        copy_to_screen(1);
    }
    tactical_screen_loaded = 0;
    load_mode_files(1);
    item_in_hand = 1;
    redraw_view = 1;
    step_result = 0;
    mouse_check_due = 1;
    clear_screen(1);
    copy_to_screen(1);
    wait_and_set_counters();
}
