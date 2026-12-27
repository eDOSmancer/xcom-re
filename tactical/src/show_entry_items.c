#include "game.h"

#define ENTRIES 80
#define PITCH 320           /* bytes in a screen line */
#define TILE 8              /* half a cell of an item picture */
#define PANEL_LEFT 272      /* place of the picture of item held_item_left */
#define PANEL_TOP 88

/* the entry whose things are shown */
#define SHOWN ((struct entry14 *)shown_entry)

/*
 * @0002fae0: the inventory screen, for the unit of entry `index`. When it was
 * just opened (entry_just_opened) the entry is made the shown one and its
 * things are placed. At every call the panel, the picked item, its name and
 * its rounds are drawn. A click with nothing picked on the arrows at the top
 * goes to the next or previous entry that counts, is not on another side and
 * is not part of a group; the arrow at the right border shows the next things
 * of the floor; the third button, or the other mouse button, leaves the
 * screen. Inferred: `forward` takes over `found` before the last test (the
 * second search is not joined with the test, as it is when `found` itself is
 * tested).
 */
void show_entry_items(short index)
{
    unsigned char *cells;
    int x;
    int row;
    int y;
    int picture;
    struct entry14 *holder;
    struct battle_item_kind *kind;
    short leave = 0;
    short back = 0;
    short forward = 0;
    short found;
    short wrapped;

    if (entry_just_opened != 0) {
        shown_entry = (unsigned char *)&entries[index];
        shown_unit = SHOWN->source;
        moved_entry = index;
        slot_search_start = 0;
        file_name_digit = shown_unit->armour_worn;
        place_entry_items(1, index, shown_entry);
        load_mode_files(6);
        entry_just_opened = 0;
    }
    clear_screen(1);
    unpack_picture(load_buffer, screen);
    found = shown_unit->torso_part;
    cells = slot_rows[found];
    draw_panel(found);
    draw_text(shown_unit->name + 1, 0x40, 0, 0, 0);
    draw_text(label_tus, 0x40, 24, 250, 1);
    draw_number(shown_unit->time_units, 0x10, text_x, 1);
    pick_up_item_at_click(cells, panel_entries);
    drop_held_item(1, cells, panel_entries);
    pick_pair_drop();
    if (mouse_button == 0) {
        item_in_hand = 0;
    }
    if (held_item_left != -1) {
        mark_tile_edges(11, 17, 4);
        found = held_item_left;
        kind = item_kinds;
        kind += found;
        y = PANEL_TOP;
        y += (3 - kind->span_y) * TILE;
        row = PITCH * y + (int)screen + PANEL_LEFT;
        x = (2 - kind->span_x) * TILE + row;
        DAT_0008ca7c = x;
        picture = ((unsigned short *)bigobs_table)[kind->bigob_index];
        draw_sprite((void *)DAT_0008ca7c, bigobs_pictures + picture, 32);
    }
    if (held_item_right != -1) {
        draw_item_at_mouse(held_item_right);
        if (key_slots[held_slot].bit_3) {
            holder = &entries[key_slots[held_slot].rounds_or_fuse];
            draw_text(holder->source->name + 1, 0x30, 20, 0, 1);
        } else if (held_item_right >= 0x22 && held_item_right <= 0x31
                   && mission_state.item_known[held_item_right - 0x22] == 0) {
            draw_text(label_alien_artefact, 0x30, 20, 0, 1);
        } else {
            draw_text(game_text[item_name_text[held_item_right]], 0x30, 20, 0,
                    1);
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
            shown_entry = (unsigned char *)&entries[index];
            moved_entry = index;
            place_entry_items(1, index, shown_entry);
        }
    }
    if (back != 0 || forward != 0) {
        found = 1;
        if (forward != 0) {
            wrapped = 0;
            do {
                index++;
                if (index == ENTRIES) {
                    index = 0;
                    if (wrapped != 0) {
                        found = 0;
                        break;
                    }
                    wrapped = 1;
                }
                shown_entry = (unsigned char *)&entries[index];
            } while (!SHOWN->is_active || SHOWN->side != 0 || SHOWN->in_group);
        }
        if (back != 0) {
            wrapped = 0;
            do {
                if (index == 0) {
                    index = ENTRIES - 1;
                    if (wrapped != 0) {
                        found = 0;
                        break;
                    }
                    wrapped = 1;
                } else {
                    index--;
                }
                shown_entry = (unsigned char *)&entries[index];
            } while (!SHOWN->is_active || SHOWN->side != 0 || SHOWN->in_group);
        }
        forward = found;
        if (forward != 0) {
            clear_entry_bit7();
            set_current_entry(index);
            set_origin(current_y, current_x, current_z);
            refresh_unit_view();
            shown_entry = (unsigned char *)&entries[index];
            moved_entry = index;
            slot_search_start = 0;
            shown_unit = SHOWN->source;
            file_name_digit = shown_unit->armour_worn;
            place_entry_items(1, index, shown_entry);
            loaded_mode = 0;
            load_mode_files(6);
        }
    }
    if (leave != 0 || (right_clicks_taken != 0 && held_item_right == -1)) {
        screen_mode = 1;
        tactical_screen_loaded = 0;
        calc_unit_modifiers();
        item_in_hand = 1;
        redraw_view = 1;
        wait_and_set_counters();
    }
}
