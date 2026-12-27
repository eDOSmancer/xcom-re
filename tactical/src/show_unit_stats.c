#include "game.h"

#define ENTRY_COUNT 80
#define SLOT_COUNT 170
#define STAT_COUNT 6 /* stats shown, one click box each */
#define BOX_COUNT 9
#define COST_ACTION 10 /* time units of one use of a button */
#define NO_SLOT (-1)

/*
 * @000202c0: the screen of the stats of the chosen unit, opened on the
 * target cell target_cell_y/6. The unit is looked up by its cell (entries
 * first, then the key slots); then the picture and the six stats are drawn,
 * and a click on a stat chooses it (box 0 to 5) or uses one of the three
 * buttons (box 6 to 8), which costs time units of the active unit.
 */
void show_unit_stats(void)
{
    unsigned char restore;
    struct entry14 *entry = entries;
    short i;
    short link;
    short found_slot = 0;
    struct battle_unit *unit;
    struct key_slot *slot = key_slots;
    short slot_index;

    if (entry_just_opened != 0) {
        mouse_check_due = 0;
        redraw_view = 0;
        entry_just_opened = 0;
        selected_wound = 0;
    }
    get_facing_neighbour();
    if (facing_on_map != 0) {
        i = 0;
        do {
            if (entry->is_active && !entry->in_group
                && entry->y == target_cell_y
                && entry->x == target_cell_x
                && entry->level == current_entry->level) {
                break;
            }
            i++;
            entry++;
        } while (i < ENTRY_COUNT);
        if (i == ENTRY_COUNT) {
            i = 0;
            do {
                if (slot->kind != NO_SLOT && slot->bit_3
                    && slot->cell[0] == current_entry->y
                    && slot->cell[1] == current_entry->x
                    && slot->cell[2] == current_entry->level) {
                    found_slot = 1;
                    slot_index = i;
                    link = slot->rounds_or_fuse;
                    entry = &entries[link];
                    break;
                }
                i++;
                slot++;
            } while (i < SLOT_COUNT);
            if (i == SLOT_COUNT) {
                redraw_view = 1;
                step_result = 9;
                screen_mode = 1;
                return;
            }
        }
    }
    if (step_result != 0) {
        return;
    }
    unit = entry->source;
    clear_screen(1);
    unpack_picture(medibord_picture, screen);
    for (i = 0; i < STAT_COUNT; i++) {
        copy_grid_to_screen(i, unit->wounds[i]);
    }
    if (language == 0) {
        draw_text(game_text[stat_text_index[selected_wound]], 32, 120, 93, 1);
    } else {
        draw_text(game_text[stat_text_index[selected_wound]], 32, 120, 81, 1);
    }
    print_number_at(unit->wounds[selected_wound], 32, 120, 145, 1);
    text_centre_x = 222;
    draw_text(game_text[21], 1, 37, 190, 1);
    text_centre_x = 222;
    draw_text(game_text[22], 1, 73, 200, 1);
    text_centre_x = 222;
    draw_text(game_text[23], 1, 109, 210, 1);
    print_number_at(current_key_slot->rounds_or_fuse, 16, 52, 224, 0);
    print_number_at(current_key_slot->field_09[0], 16, 88, 224,
                    0);
    print_number_at(current_key_slot->field_09[1], 16, 124, 224,
                    0);
    if (left_clicks_taken != 0) {
        for (i = 0; i < BOX_COUNT; i++) {
            if (stat_click_boxes[i].left <= saved_click_y
                && saved_click_y <= stat_click_boxes[i].right
                && stat_click_boxes[i].top <= saved_click_x
                && saved_click_x <= stat_click_boxes[i].bottom) {
                break;
            }
        }
        if (i < STAT_COUNT) {
            selected_wound = i;
        }
        if (i > 5 && i < BOX_COUNT) {
            if (current_unit->time_units >= COST_ACTION) {
                if (i == 6 && current_key_slot->rounds_or_fuse != 0) {
                    restore = unit->max_health - unit->health;
                    if (restore > unit->pain_relief) {
                        unit->morale += restore - unit->pain_relief;
                        unit->pain_relief += restore - unit->pain_relief;
                        if (unit->morale > 100) {
                            unit->morale = 100;
                        }
                    }
                    current_key_slot->rounds_or_fuse--;
                    current_unit->time_units -= COST_ACTION;
                }
                if (i == 7 && current_key_slot->field_09[0] != 0) {
                    unit->energy += 10;
                    if (unit->energy > unit->max_energy) {
                        unit->energy = unit->max_energy;
                    }
                    if (unit->stun < 4) {
                        unit->stun = 0;
                    } else {
                        unit->stun -= 4;
                    }
                    current_key_slot->field_09[0]--;
                    current_unit->time_units -= COST_ACTION;
                }
                if (i == 8 && current_key_slot->field_09[1] != 0) {
                    if (unit->wounds[selected_wound] != 0) {
                        unit->wounds[selected_wound]--;
                        unit->health += 3;
                        if (unit->health > unit->max_health) {
                            unit->health = unit->max_health;
                        }
                    }
                    current_key_slot->field_09[1]--;
                    current_unit->time_units -= COST_ACTION;
                }
            } else {
                step_result = 1;
                right_clicks_taken = 1;
            }
        }
    }
    if (right_clicks_taken != 0) {
        redraw_view = 1;
        screen_mode = 1;
        if (found_slot != 0 && unit->stun < unit->health) {
            place_entry_on_slot_cell(slot_index, entry, unit);
        }
    }
    shade_phase = 2 - shade_phase;
}
