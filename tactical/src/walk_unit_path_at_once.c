#include <stdlib.h>

#include "game.h"

#define VIEW_BYTES 0xb400   /* 144 lines of 320 pixels */
#define MAX_STEPS 20
#define PANEL_NUMBER 0xbc68

/*
 * @000392b0: move the current unit along the path to (x, y, z), at most
 * MAX_STEPS steps, without drawing the steps. The place and the facing after
 * each step are recorded in walk_steps and path_headings; when the walk is
 * over the view is redrawn once and the map seen from every recorded place is
 * uncovered. The same walk as walk_unit_path, which draws each step.
 *
 * As in walk_unit_path, the entry test above the unit uses current_z for the
 * first part of a large unit and target_z for the three others.
 */
void walk_unit_path_at_once(short x, short y, short z)
{
    short dir;
    short blocked = 0;
    short up;
    struct mcd_rec *terrain;
    short target_z;
    short i;
    unsigned char *cell;
    short *pos;
    unsigned short *headings;
    short door = 0;
    short found;
    short moved = 0;
    unsigned char *below;

    walk_start_y = current_y;
    walk_start_x = current_x;
    DAT_0008d53e = 0;
    mouse_on_map = 0;
    if (DAT_00073a46 == 0) {
        hide_cursor();
    }
    DAT_00073a1c = 1;
    for (path_index = 0; path_index < 60; path_index++) {
        walk_steps[path_index] = -1;
    }
    path_index = 0;
    pos = walk_steps;
    headings = path_headings;
    same_level_target = (z == current_z);
    if (current_entry->in_group != 0) {
        found = find_path_2x2(x, y, z);
    } else {
        found = find_path(x, y, z);
    }
    if (found != 0) {
        DAT_0008d534 = (unsigned char *)path_steps;
        while (path_index < MAX_STEPS
                && (current_y != x || current_x != y
                || (current_z != z && same_level_target == 0))) {
            next_step_y = *DAT_0008d534;
            DAT_0008d534++;
            next_step_x = *DAT_0008d534;
            DAT_0008d534++;
            target_z = *DAT_0008d534;
            DAT_0008d534++;
            step_heading = *DAT_0008d534;
            DAT_0008d534++;
            if (abs(next_step_y - current_y) > 1
                    || abs(next_step_x - current_x) > 1) {
                break;
            }
            if (current_unit->is_kneeling != 0) {
                if (current_unit->time_units >= 8) {
                    current_unit->is_kneeling = 0;
                    current_unit->time_units -= 8;
                } else {
                    step_result = 1;
                    break;
                }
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
                                target_z + 1, current_entry + 1) != 0) {
                            blocked = 1;
                        }
                        if (entry_occupies(next_step_y + 1, next_step_x,
                                target_z + 1, current_entry + 2) != 0) {
                            blocked = 1;
                        }
                        if (entry_occupies(next_step_y + 1, next_step_x + 1,
                                target_z + 1, current_entry + 3) != 0) {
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
                    moved = 1;
                }
                if (blocked != 0) {
                    break;
                }
            }
            if (moved != 0) {
                if (entry_occupies(next_step_y, next_step_x, current_z,
                        current_entry) != 0) {
                    break;
                }
                if (check_step_walls(current_y, current_x, current_z,
                        next_step_y, next_step_x, step_heading,
                        current_unit->move_mode) != 0) {
                    break;
                }
                if (current_entry->in_group != 0) {
                    if (entry_occupies(next_step_y, next_step_x + 1,
                            current_z, current_entry + 1) != 0) {
                        break;
                    }
                    if (check_step_walls(current_y, current_x + 1, current_z,
                            next_step_y, next_step_x + 1, step_heading,
                            current_unit->move_mode) != 0) {
                        break;
                    }
                    if (entry_occupies(next_step_y + 1, next_step_x,
                            current_z, current_entry + 2) != 0) {
                        break;
                    }
                    if (check_step_walls(current_y + 1, current_x, current_z,
                            next_step_y + 1, next_step_x, step_heading,
                            current_unit->move_mode) != 0) {
                        break;
                    }
                    if (entry_occupies(next_step_y + 1, next_step_x + 1,
                            current_z, current_entry + 3) != 0) {
                        break;
                    }
                    if (check_step_walls(current_y + 1, current_x + 1,
                            current_z, next_step_y + 1, next_step_x + 1,
                            step_heading, current_unit->move_mode) != 0) {
                        break;
                    }
                }
            }
            step_cost = *DAT_0008d534;
            DAT_0008d534++;
            DAT_000726bc = *DAT_0008d534;
            DAT_0008d534++;
            if (current_unit->height <= -16) {
                below = cell_address(next_step_x,
                        next_step_y, current_z - 1);
                if (*below == 0 || below[3] == 0) {
                    terrain = &mcd_records[*below];
                } else {
                    terrain = &mcd_records[below[3]];
                }
                if (terrain->no_floor == 0) {
                    if (entry_occupies(next_step_y, next_step_x,
                            current_z - 1, current_entry) != 0) {
                        break;
                    }
                    if (current_entry->in_group != 0) {
                        if (entry_occupies(next_step_y, next_step_x + 1,
                                current_z - 1, current_entry + 1) != 0) {
                            break;
                        }
                        if (entry_occupies(next_step_y + 1, next_step_x,
                                current_z - 1, current_entry + 2) != 0) {
                            break;
                        }
                        if (entry_occupies(next_step_y + 1, next_step_x + 1,
                                current_z - 1, current_entry + 3) != 0) {
                            break;
                        }
                    }
                    moved = 1;
                }
            }
            if (next_step_y != current_y || next_step_x != current_x) {
                pay_step_cost(step_cost, current_unit);
            } else if (current_unit->time_units < 8) {
                step_result = 1;
            }
            if (step_result != 0) {
                break;
            }
            if (path_index == 0) {
                DAT_000723de = 1;
                turn_unit_toward(current_entry, step_heading);
                DAT_000723de = 0;
                if (DAT_000723c8 != 0) {
                    break;
                }
            }
            if (door != 0) {
                dir = offset_direction(current_y, current_x, next_step_y,
                        next_step_x);
                check_step_walls(current_y, current_x, current_z, next_step_y,
                        next_step_x, dir, current_unit->move_mode);
            }
            if (DAT_000726bc != 0) {
                if (DAT_000726bc == 2) {
                    door = 1;
                }
                open_door(DAT_000726bc);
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
                moved = 1;
            }
            step_unit_at(next_step_y, next_step_x);
            check_level_step(next_step_y, next_step_x, current_z,
                    current_unit->height);
            if (target_z != current_z && next_step_y == current_y
                    && next_step_x == current_x) {
                DAT_0008d53e = 0;
                DAT_00073a1c = 1;
                *headings = current_unit->facing;
                headings++;
                path_index++;
                if (same_level_target != 0) {
                    same_level_target = 0;
                }
                if (target_z < current_z) {
                    try_unit_step();
                } else {
                    move_unit_up_one_level();
                }
            } else {
                current_unit->facing = step_heading;
                *headings = step_heading;
                headings++;
                path_index++;
                walk_unit_to_cell();
            }
            current_unit->walk_phase += current_unit->walk_step;
            consume_pending_hits(current_y, current_x, current_z);
            *pos = current_entry->y;
            pos++;
            *pos = current_entry->x;
            pos++;
            *pos = current_entry->level;
            pos++;
            step_unit_up();
            collect_sector_entries(current_x, current_y, current_z,
                    current_unit->facing, 20);
            if (DAT_000723c8 != 0) {
                break;
            }
            if (reselect_current_entry() != 0) {
                break;
            }
            origin_search_done = 0;
            origin_search_fwd_done = 0;
        }
        current_unit->bit_0 = 0;
        clip_left = 0;
        clip_right = 320;
        clip_top = 0;
        clip_bottom = 144;
        draw_view_window();
        unpack_picture(icons_picture, screen);
        pos = walk_steps;
        draw_small_number(layer_view_mode, 15, screen + PANEL_NUMBER);
        darken_mode_block();
        headings = path_headings;
        copy_screen_range(1, screen, screen + VIEW_BYTES);
        for (i = 0; i < path_index; i++) {
            if (DAT_00073a46 == 0) {
                mark_cell_and_spread(pos[1], pos[0], pos[2], *headings, 20);
            }
            pos += 3;
            headings++;
        }
        if (current_entry->is_active != 0) {
            refresh_unit_view();
        }
        DAT_0008d53e = 0;
        reset_plane_and_mark_entries();
        clip_left = 0;
        clip_right = 320;
        clip_top = 0;
        clip_bottom = 144;
        draw_view_window();
        unpack_picture(icons_picture, screen);
        draw_small_number(layer_view_mode, 15, screen + PANEL_NUMBER);
        darken_mode_block();
        if (current_entry->is_active != 0) {
            draw_number_boxes();
            if (path_shown != 0) {
                copy_tile_transparent(screen + 0xb20, 0);
            }
            draw_unit_item_panels();
        }
        copy_screen_range(1, screen, screen + VIEW_BYTES);
    }
    if (DAT_00073a46 == 0) {
        redraw_mouse_cursor();
    }
}
