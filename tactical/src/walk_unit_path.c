#include "game.h"

#define VIEW_BYTES 0xb400   /* 144 lines of 320 pixels */
#define PATH_BLOCKED 5

/*
 * @00016810: move the current unit along the prepared path path_steps
 * until it stands on (y, x, z) or something stops it. find_neighbour_entry
 * gives another goal when there is no way to this one. walk_result says
 * why it stopped: 1 not enough time units, 3 the roll in a watched sector
 * failed, 4 something was seen or a door led onto an entry, 5 blocked, 6 the
 * unit is dead or gone, or the code in step_result.
 *
 * The test of the time units uses the direction of the step, not its cost, and
 * stands twice in the original (jl, then jge on the same comparison), and
 * the entry tests below look at current_z + 1 for three of the four parts.
 * Inferred: the reset of 'up' at the top of the loop, which leaves no code
 * but keeps the compiler from turning the loop round.
 */
void walk_unit_path(short y, short x, short z)
{
    short blocked = 0;
    struct path_step *step = NULL;
    short mode = 0;
    struct mcd_rec *terrain;
    short found = 0;
    unsigned char *cell;
    short far_step = 0;
    short up;
    short seen;
    short target_z;
    short line;
    short dir;

    if (y != current_y || x != current_x || z != current_z) {
        walk_result = 0;
        if (current_entry->in_group != 0) {
            found = find_path_2x2(y, x, z);
        } else {
            found = find_path(y, x, z);
        }
        if (found == 0 && find_neighbour_entry(y, x, z) != 0) {
            y = neighbour_cells[0];
            x = neighbour_cells[1];
            if (current_entry->in_group != 0) {
                found = find_path_2x2(y, x, z);
            } else {
                found = find_path(y, x, z);
            }
        }
        if (found != 0) {
            set_origin(current_y, current_x, current_z);
            draw_view_window();
            if (DAT_000726f2 == 0) {
                copy_screen_range(1, screen, screen + VIEW_BYTES);
            }
            DAT_000723de = 1;
            step = path_steps;
            turn_unit_toward(current_entry, step->direction);
            DAT_000723de = 0;
            DAT_00075726 = 0;
            DAT_00075728 = 0;
            DAT_00075720 = 0;
            if (DAT_000723c8 != 0) {
                walk_result = 4;
            }
            current_unit->bit_0 = 1;
            draw_view_window();
            for (;;) {
                up = 0;
                if (walk_result != 0 || (current_y == y && current_x == x
                        && current_z == z)) {
                    break;
                }
                if (DAT_000726f2 != DAT_00073a54) {
                    if (DAT_00073a54 != 0) {
                        draw_title_panel();
                        copy_screen_range(1, screen, screen + VIEW_BYTES);
                    } else {
                        set_origin(current_y, current_x, current_z);
                        draw_view_window();
                        copy_screen_range(1, screen, screen + VIEW_BYTES);
                        call_with_low_word(0x19);
                    }
                    DAT_000726f2 = DAT_00073a54;
                }
                if (DAT_000726f2 == 0
                        && is_in_scan_band(current_y, current_x) == 0) {
                    set_origin(current_y, current_x, current_z);
                    draw_view_window();
                    copy_screen_range(1, screen, screen + VIEW_BYTES);
                }
                next_step_y = step->y;
                next_step_x = step->x;
                target_z = step->level;
                if (next_step_y - current_y > 1) {
                    far_step = 1;
                }
                if (current_y - next_step_y > 1) {
                    far_step = 1;
                }
                if (next_step_x - current_x > 1) {
                    far_step = 1;
                }
                if (current_x - next_step_x > 1) {
                    far_step = 1;
                }
                if (far_step != 0) {
                    walk_result = PATH_BLOCKED;
                    break;
                }
                if (reserve_time_units == 0) {
                    line = count_sector_entries(next_step_x, next_step_y,
                            target_z);
                    if (line != 0) {
                        if (roll_action(line, smallest_line_sum) == 0) {
                            walk_result = 3;
                            break;
                        }
                    }
                }
                if (current_unit->time_units
                        < step->direction + time_reserve
                        || current_unit->time_units
                        < step->direction + time_reserve) {
                    walk_result = 1;
                    break;
                }
                if ((current_unit->bit_1 == 0 || current_unit->height >= 16)
                        && current_z + 1 < grid_levels) {
                    cell = cell_address(next_step_x,
                            next_step_y, current_z);
                    terrain = &mcd_records[*cell];
                    up = 1;
                    while (terrain->no_floor != 0) {
                        if (entry_occupies(next_step_y, next_step_x,
                                current_z + 1, current_entry) != 0) {
                            blocked = 1;
                            break;
                        }
                        if (current_entry->in_group != 0) {
                            if (entry_occupies(next_step_y, next_step_x + 1,
                                    current_z + 1, current_entry + 1) != 0) {
                                blocked = 1;
                            }
                            if (entry_occupies(next_step_y + 1, next_step_x,
                                    current_z + 1, current_entry + 2) != 0) {
                                blocked = 1;
                            }
                            if (entry_occupies(next_step_y + 1,
                                    next_step_x + 1, current_z + 1,
                                    current_entry + 3) != 0) {
                                blocked = 1;
                            }
                            if (blocked != 0) {
                                break;
                            }
                        }
                        up++;
                        cell = cell_address(next_step_x,
                                next_step_y, current_z + up);
                        terrain = &mcd_records[*cell];
                    }
                    if (blocked != 0) {
                        walk_result = PATH_BLOCKED;
                        break;
                    }
                }
                if (current_unit->height <= -16) {
                    cell = cell_address(next_step_x,
                            next_step_y, current_z - 1);
                    if (*cell == 0 || cell[3] == 0) {
                        terrain = &mcd_records[*cell];
                    } else {
                        terrain = &mcd_records[cell[3]];
                    }
                    if (terrain->no_floor == 0) {
                        if (entry_occupies(next_step_y, next_step_x,
                                current_z - 1, current_entry) != 0) {
                            walk_result = PATH_BLOCKED;
                            break;
                        }
                        if (current_entry->in_group != 0) {
                            if (entry_occupies(next_step_y, next_step_x + 1,
                                    current_z + 1, current_entry + 1) != 0) {
                                walk_result = PATH_BLOCKED;
                                break;
                            }
                            if (entry_occupies(next_step_y + 1, next_step_x,
                                    current_z + 1, current_entry + 2) != 0) {
                                walk_result = PATH_BLOCKED;
                                break;
                            }
                            if (entry_occupies(next_step_y + 1,
                                    next_step_x + 1, current_z + 1,
                                    current_entry + 3) != 0) {
                                walk_result = PATH_BLOCKED;
                                break;
                            }
                        }
                    }
                }
                if (mode != 0) {
                    walk_result = 4;
                    if (entry_occupies(next_step_y, next_step_x, target_z,
                            current_entry) != 0) {
                        break;
                    }
                    if (current_entry->in_group != 0) {
                        if (entry_occupies(next_step_y, next_step_x + 1,
                                target_z, current_entry + 1) != 0) {
                            break;
                        }
                        if (entry_occupies(next_step_y + 1, next_step_x,
                                target_z, current_entry + 2) != 0) {
                            break;
                        }
                        if (entry_occupies(next_step_y + 1, next_step_x + 1,
                                target_z, current_entry + 3) != 0) {
                            break;
                        }
                    }
                    walk_result = 0;
                }
                if (next_step_y != current_y || next_step_x != current_x) {
                    pay_step_cost(step->cost, current_unit);
                } else if (current_unit->time_units < 8) {
                    step_result = 1;
                }
                if (step_result != 0) {
                    walk_result = step_result;
                    break;
                }
                if (mode == 2) {
                    dir = offset_direction(current_y, current_x, next_step_y,
                            next_step_x);
                    check_step_walls(current_y, current_x, current_z,
                                     next_step_y, next_step_x, dir,
                                     current_unit->move_mode);
                }
                DAT_000726bc = step->action;
                if (DAT_000726bc != 0) {
                    mode = DAT_000726bc;
                    open_door(DAT_000726bc);
                    walk_result = 4;
                    if (entry_occupies(next_step_y, next_step_x, target_z,
                            current_entry) != 0) {
                        break;
                    }
                    if (current_entry->in_group != 0) {
                        if (entry_occupies(next_step_y, next_step_x + 1,
                                target_z, current_entry + 1) != 0) {
                            break;
                        }
                        if (entry_occupies(next_step_y + 1, next_step_x,
                                target_z, current_entry + 2) != 0) {
                            break;
                        }
                        if (entry_occupies(next_step_y + 1, next_step_x + 1,
                                target_z, current_entry + 3) != 0) {
                            break;
                        }
                    }
                    walk_result = 0;
                }
                step_unit_at(next_step_y, next_step_x);
                check_level_step(next_step_y, next_step_x, current_z,
                        current_unit->height);
                current_unit->facing = step->direction;
                if (current_unit->unit_kind == KIND_SILACOID) {
                    attack_damage = current_unit->load_limit;
                    attack_table_kind = 6;
                    ignite_cell(current_y, current_x, current_z, 1);
                    cursor_y = current_y;
                    cursor_x = current_x;
                    cursor_z = current_z;
                    cursor_tile_type = 0;
                    damage_cursor_cell();
                }
                if (target_z != current_z && next_step_y == current_y
                        && next_step_x == current_x) {
                    DAT_0008d53e = 0;
                    DAT_00073a1c = 1;
                    if (target_z < current_z) {
                        try_unit_step();
                    } else {
                        move_unit_up_one_level();
                    }
                } else {
                    walk_unit_to_cell();
                }
                current_unit->walk_phase += current_unit->walk_step;
                consume_pending_hits(current_y, current_x, current_z);
                step_unit_up();
                collect_sector_entries(current_x, current_y, current_z,
                        current_unit->facing, 20);
                if (DAT_000723c8 != 0) {
                    walk_result = 4;
                    break;
                }
                DAT_00073a54 = 1;
                if (DAT_00071c4c != 0) {
                    DAT_00073a54 = 0;
                }
                seen = reselect_current_entry();
                if (current_unit->health == 0
                        || current_entry->is_active == 0) {
                    walk_result = 6;
                    break;
                }
                if (DAT_00073a54 != 0) {
                    current_entry->taken_over = 0;
                }
                if (seen != 0) {
                    walk_result = 4;
                    current_unit->bit_0 = 1;
                    set_origin(current_y, current_x, current_z);
                    draw_view_window();
                    if (DAT_000726f2 == 0) {
                        copy_screen_range(1, screen, screen + VIEW_BYTES);
                    }
                }
                if (walking == 0 && scan_entries_for_sight() != 0) {
                    walk_result = 4;
                }
                step++;
            }
            current_unit->bit_0 = 0;
            if (DAT_000726f2 == 0) {
                draw_view_window();
            }
            DAT_00073a54 = 1;
            if (DAT_00071c4c != 0) {
                DAT_00073a54 = 0;
            }
            reselect_current_entry();
            if (DAT_00073a54 != 0) {
                current_entry->taken_over = 0;
            }
            if (current_unit->health == 0 || current_entry->is_active == 0) {
                walk_result = 6;
            }
        } else {
            walk_result = PATH_BLOCKED;
        }
    }
}
