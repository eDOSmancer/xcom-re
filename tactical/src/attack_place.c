#include "game.h"

#define PANEL_OFFSET 0xb400
#define STATE_DONE 6
#define STATE_BLOCKED 1
#define NO_SLOT 0xff
#define MAX_REACH 16

/*
 * @00017660: the current unit attacks the place (y, x, level). It readies
 * the weapon it needs, turns toward the place and fires for as long as
 * choose_attack_mode finds a way to attack and the target, the entry
 * nearest_entry, is active. With `flag` set the target is the cell itself and
 * the attack goes on while its object belongs to the base. A unit of kind 9
 * reaches no further than MAX_REACH. Mode 1 fires three shots, the others
 * one. Returns 1 when the unit fired, else 0.
 * `value` holds first the direction, then the distance; `reach` is the
 * result of the check of the line of fire, then the distance. The test of
 * `reach` after the turn stands in the original, although it is still 0 there.
 */
short attack_place(short y, short x, short level, short flag)
{
    short saved_y;
    short saved_z;
    short reach;
    short status;
    short slot;
    short owner;
    short saved_x;
    unsigned char *cell;
    short value;
    short done;
    struct key_slot *weapon;

    no_op(4);
    reach = done = 0;
    slot = rate_key_slots();
    owner = -1;
    status = 1;
    if (current_unit->attack_index != NO_SLOT) {
        owner = current_unit->attack_index;
    }
    if (slot == -1 && owner == -1) {
        /* GOTO: the common exit that closes the mode with no_op(5) */
        goto finish;
    }
    if (owner == -1) {
        weapon = &key_slots[slot];
        if (weapon->hand != 0 && weapon->hand != 1) {
            mark_slot_for_current_entry(slot);
        }
        if (slot_is_linked(slot) == 0) {
            status = give_key_slot(slot);
        }
    }
    DAT_00073a54 = 1;
    if (DAT_00071c4c != 0) {
        DAT_00073a54 = 0;
    }
    if (reselect_current_entry() != 0) {
        set_origin(current_y, current_x, current_z);
        draw_view_window();
        if (DAT_000726f2 == 0) {
            copy_screen_range(1, screen,
                         screen + PANEL_OFFSET);
        }
    }
    if (current_unit->health == 0) {
        walk_result = STATE_DONE;
    }
    if (DAT_00073a54 != 0) {
        current_entry->taken_over = 0;
    }
    if (current_entry->taken_over) {
        set_origin(current_y, current_x, current_z);
        DAT_00073a56 = 1;
    } else {
        set_origin(y, x, level);
        DAT_00073a56 = 0;
    }
    if ((flag != 0
            || (nearest_entry->side == 2 && !nearest_entry->taken_over))
            && DAT_000726f2 != 0) {
        view_y = grid_height;
        view_x = grid_width;
        DAT_00073a56 = 0;
    }
    draw_view_window();
    if (DAT_000726f2 == 0) {
        copy_screen_range(1, screen, screen + PANEL_OFFSET);
    }
    if (walk_result == STATE_DONE || status == 0) {
        /* GOTO: the common exit that closes the mode with no_op(5) */
        goto finish;
    }
    value = offset_direction(current_y, current_x, y, x);
    turn_unit_toward(current_entry, value);
    /* inferred: saved_y is still 0 here, the original has a flag of its own */
    if (step_result == 0 || reach != 0) {
        set_screen_position(current_entry);
        if (current_unit->unit_kind == KIND_CELATID) {
            show_unit_marks = 1;
            unit_load_limit = current_unit->load_limit;
            ramp_rate = 10;
            value = setup_line_and_sum(current_x, current_y, x, y);
            if (value > MAX_REACH) {
                reach = 0;
            } else {
                reach = set_second_point_and_run(y, x, level);
            }
            show_unit_marks = 0;
        } else {
            reach = probe_entry_at_cell(y, x, level);
        }
        saved_x = point_x;
        saved_y = point_y;
        saved_z = point_z;
        if (reach != 0) {
            reach = setup_line_and_sum(current_x, current_y, x, y);
            do {
                load_attack_data(current_index);
                status = choose_attack_mode(reach);
                if (status != 0) {
                    set_screen_position(current_entry);
                    if (current_unit->unit_kind == KIND_CELATID) {
                        show_unit_marks = 1;
                        level_direction = next_level_dir;
                        set_ramp_counts(ramp_levels, ramp_distance);
                        ramp_step = 0;
                    }
                    current_unit->time_units -= step_cost;
                    point_x = saved_x;
                    point_y = saved_y;
                    point_z = saved_z;
                    fire_unit_shot();
                    draw_view_window();
                    done = 1;
                    if (DAT_000726f2 == 0) {
                        copy_screen_range(1, screen,
                                     screen + PANEL_OFFSET);
                    }
                    if (status == 1) {
                        if (current_unit->health != 0) {
                            point_x = saved_x;
                            point_y = saved_y;
                            point_z = saved_z;
                            fire_unit_shot();
                            draw_view_window();
                            if (DAT_000726f2 == 0) {
                                copy_screen_range(1, screen,
                                             screen + PANEL_OFFSET);
                            }
                        }
                        if (current_unit->health != 0) {
                            point_x = saved_x;
                            point_y = saved_y;
                            point_z = saved_z;
                            fire_unit_shot();
                            draw_view_window();
                            if (DAT_000726f2 == 0) {
                                copy_screen_range(1, screen,
                                             screen + PANEL_OFFSET);
                            }
                        }
                    }
                }
                DAT_00073a54 = 1;
                if (DAT_00071c4c != 0) {
                    DAT_00073a54 = 0;
                }
                if (current_unit->unit_kind == KIND_CELATID) {
                    show_unit_marks = 0;
                }
                slot = reselect_current_entry();
                if (DAT_00073a54 != 0) {
                    current_entry->taken_over = 0;
                }
                if (slot != 0) {
                    set_origin(current_y, current_x, current_z);
                    draw_view_window();
                    if (DAT_000726f2 == 0) {
                        copy_screen_range(1, screen,
                                     screen + PANEL_OFFSET);
                    }
                }
                if (current_unit->health == 0 || !current_entry->is_active) {
                    walk_result = STATE_DONE;
                    break;
                }
                if (flag != 0) {
                    cell = cell_address(x, y, level);
                }
            } while (status != 0
                    && ((nearest_entry->is_active && flag == 0)
                        || (flag != 0
                            && mcd_records[cell[3]].xcom_base != 0)));
            if (!nearest_entry->is_active) {
                DAT_00075720 = 0;
            }
        } else {
            walk_result = STATE_BLOCKED;
        }
    }
    show_unit_marks = 0;
finish:
    no_op(5);
    return done;
}
