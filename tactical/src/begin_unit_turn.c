#include "game.h"

#define KEY_SLOT_COUNT 170
#define MAX_PASSES 3

/*
 * @00015b10: begin the turn of the current unit. The panel is drawn, the
 * time-unit reserve time_reserve is set from max_time_units (a share that
 * depends on aggression), the counters of the situation are filled in and the
 * unit's plan (plan: 0 move, 1 turn, 2 and 3 other plans) is chosen.
 * Then up to three passes run the plan until it is finished.
 */
void begin_unit_turn(void)
{
    int id;
    short index;
    struct key_slot *slot;
    short finished;
    short pass;
    short rated;
    struct entry14 *entry;

    finished = 0;
    DAT_000726f2 = 1;
    DAT_00073a54 = 1;
    draw_title_panel();
    pass = 0;
    if (DAT_00071c4c != 0) {
        current_entry->taken_over = 1;
        DAT_000726f2 = 0;
        DAT_00073a54 = 0;
        set_origin(current_y, current_x, current_z);
        draw_view_window();
    }
    unpack_picture(icons_picture, screen);
    copy_to_screen(1);
    if (current_unit->aggression == 0) {
        time_reserve = current_unit->max_time_units / 2;
    } else if (current_unit->aggression == 1) {
        time_reserve = current_unit->max_time_units * 2 / 5;
    } else {
        time_reserve = current_unit->max_time_units / 3;
    }
    DAT_00075726 = 0;
    DAT_00075728 = 0;
    DAT_00075720 = 0;
    walk_result = 0;
    reserve_time_units = 0;
    sector_entries = count_sector_entries(current_x, current_y, current_z);
    visible_entry_count = count_visible_entries();
    visible_count = find_nearest_visible_entry();
    if (sector_entries != 0) {
        find_nearest_free_cell();
    }
    DAT_00075724 = 0;
    DAT_00075722 = 0;
    rated = rate_key_slots();
    if (rated != -1) {
        slot = &key_slots[rated];
        id = slot->kind;
        if (item_kinds[id].is_gun != 0) {
            DAT_00075722 = 1;
        }
        load_attack_data(current_index);
    }
    if (DAT_00075722 == 0) {
        time_reserve = current_unit->max_time_units / 4;
    }
    has_field33_slot = find_key_slot_with_field_33() != -1;
    has_current_slot = find_current_key_slot() != -1;
    rated = store_scaled_field();
    DAT_00075738 = rated;
    if ((current_unit->unit_kind >= KIND_SILACOID
            && current_unit->unit_kind <= KIND_REAPER)
            || current_unit->unit_kind == KIND_ZOMBIE) {
        DAT_00075724 = 1;
        DAT_00075722 = 0;
    }
    if (current_unit->attack_index != 255) {
        DAT_00075722 = 1;
    }
    /* Choose the plan of the unit. */
    if (current_unit->plan == 3) {
        if ((sector_entries == 0 || visible_entry_count == 0)
                && active_side == 1) {
            current_unit->plan = roll_unit_action_outcome();
        }
    } else if (current_unit->plan == 0) {
        if (sector_entries != 0 || visible_count != 0) {
            current_unit->plan = roll_unit_action_outcome();
        } else if (visible_entry_count != 0 && random_upto(100) < 10) {
            current_unit->plan = roll_unit_action_outcome();
        }
    } else if (current_unit->plan == 2 && !late_battle) {
        index = current_unit->route_index;
        entry = &entries[index];
        if (sector_entries > 2
                || current_unit->max_health * 2 / 3 > current_unit->health
                || !entry->is_active
                || entry->turns_counted > current_unit->memory_turns) {
            current_unit->plan = roll_unit_action_outcome();
        }
    } else if (current_unit->plan == 1 && DAT_00075722 == 0) {
        current_unit->plan = roll_unit_action_outcome();
    }
    if (late_battle != 0 && current_unit->plan != 2) {
        current_unit->plan = roll_unit_action_outcome();
    }
    while (finished == 0 && pass < MAX_PASSES) {
        if (current_unit->plan == 0) {
            step_unit_move();
        } else if (current_unit->plan == 1) {
            advance_unit_turn();
        } else if (current_unit->plan == 2) {
            pursue_target_entry();
        } else if (current_unit->plan == 3) {
            walk_to_linked_record();
        } else {
            current_unit->plan = roll_unit_action_outcome();
        }
        if (walk_result == 1 || walk_result == 2 || walk_result == 6) {
            current_unit->move_done = 1;
        }
        if (current_unit->move_done != 0 || walk_result == 3
                || walk_result == 4 || walk_result == 5) {
            finished = 1;
        }
        if (current_unit->health == 0 || current_entry->is_active == 0) {
            finished = 1;
        }
        pass++;
    }
    if ((current_unit->move_done != 0 || side_index == 1)
            && current_entry->is_active) {
        face_nearest_enemy();
    }
    step_result = 0;
}
