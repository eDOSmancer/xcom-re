#include "game.h"

#define CELL_SIZE 16      /* steps across a cell */
#define LEVEL_HEIGHT 24   /* steps from one level to the next */
#define VIEW_WIDTH 320
#define VIEW_HEIGHT 144
#define SOUND_VOLUME 0x3f
#define MAX_SMOKE 640     /* more smoke than this stops the line */
#define BITS_PER_BYTE 8

/*
 * @00027280: follow a shot from (start_x, start_y, start_z) towards (point_x,
 * point_y, point_z), a step at a time, until it hits a unit
 * (hit_unit, with the part of the body in hit_zone: 1 the
 * upper fifth, 2 the middle, 3 from six tenths down) or a part of the
 * map (hit_terrain, with its number in cursor_tile_type), or leaves the map.
 * With `shown` set the shot is drawn on its way and the view follows it. The
 * cell it ends in is left in cursor_x, cursor_y and cursor_z. Returns 1 when
 * a line that is not shown gets to its end.
 *
 * z grows downwards, level 0 is the highest one: feet_z is larger than
 * head_z, and a shot past the last level has gone into the ground. If that
 * happened at the very first step, row, col and visible would have no value
 * when the last picture is drawn, in the original too: a hit sound and a box
 * at a chance place. Only a shooter less than five steps tall could start a
 * shot that low.
 */
short trace_shot_path(short shown)
{
    short col;
    short moved;
    short in_first_cell;
    short sub_z;
    short old_z;
    short old_y;
    short row;
    short x;
    short dx;
    short byte_no;
    short old_x;
    short feet_z;
    short cell_y;
    struct entry14 *entry;
    short smoke;
    int index;
    struct battle_unit *unit;
    short under_ground;
    short cell_z;
    unsigned short mask;
    short i;
    short sub_x;
    short loft;
    struct overlay_entry *ring;
    unsigned char *cell;
    short y;
    short result;
    short cell_x;
    unsigned short *line;
    short z;
    unsigned char bit;
    short dy;
    short visible;
    short sub_y;
    short going;
    struct cell_mark *mark;
    short head_z;
    unsigned short *shape;

    going = 1;
    result = 0;
    in_first_cell = 1;
    x = start_x;
    under_ground = 0;
    y = start_y;
    smoke = 0;
    z = start_z;
    if (shown != 0) {
        DAT_000922f0 = 0;
        DAT_000922ee = 0;
        for (i = 0; i < 0x69; i++) {
            DAT_000921fc[i] = -1;
        }
        for (i = 0, ring = overlay_ring; i < 0x23; i++, ring++) {
            ring->key_00 = -1;
        }
        DAT_00091ea8 = DAT_000921fc;
        overlay_head = -1;
        trace_active = 1;
        DAT_000922f2 = 0;
        overlay_count = mark_ring_table[mark_set_index * 0x24];
        if (DAT_00073a46 == 0) {
            hide_cursor();
        }
        if (shot_sound != 0) {
            play_sound(shot_sound, SOUND_VOLUME, start_x + 16);
        }
    }
    old_y = y / CELL_SIZE;
    old_x = x / CELL_SIZE;
    old_z = z / LEVEL_HEIGHT;
    marked_index = -1;
    hit_unit = 0;
    hit_terrain = 0;
    setup_line(start_x, start_y, point_x, point_y);
    if (show_unit_marks == 0) {
        setup_ramp(start_x, start_y, start_z, point_x, point_y, point_z);
    }
    line_points = 0;
    while (going != 0 && hit_terrain == 0 && hit_unit == 0) {
        if (show_unit_marks != 0) {
            advance_ramp(&z);
        } else {
            ramp_countdown -= ramp_count_min;
            if (ramp_countdown > 0) {
                z += ramp_direction;
                DAT_000723d0 = 1;
            } else {
                ramp_countdown += ramp_count_max;
                z += level_direction;
                DAT_000723d0 = 0;
            }
        }
        cell_z = z / LEVEL_HEIGHT;
        sub_z = z % LEVEL_HEIGHT;
        if (cell_z != old_z) {
            DAT_00073a1c = 1;
        }
        if (DAT_000723d0 == 0 || major_is_longer != 0) {
            step_line(&x, &y);
        }
        cell_y = y / CELL_SIZE;
        cell_x = x / CELL_SIZE;
        sub_y = y & 0xf;
        sub_x = x & 0xf;
        moved = 0;
        if (cell_y != old_y || cell_x != old_x || cell_z != old_z) {
            moved = 1;
            in_first_cell = 0;
            if (testing_line != 0) {
                smoke = 0;
                index = cell_z * level_cells + cell_y * grid_width + cell_x;
                byte_no = index / BITS_PER_BYTE;
                bit = 1;
                bit <<= index % BITS_PER_BYTE;
                if (smoke_bitmap[byte_no] & bit) {
                    mark = find_cell_mark(cell_x, cell_y, cell_z);
                    if (mark != NULL && mark->blast_kind == 2) {
                        smoke = mark->count_03 / 3 * 2;
                    }
                }
            }
        }
        old_y = cell_y;
        old_x = cell_x;
        old_z = cell_z;
        if (testing_line != 0) {
            line_points += smoke;
            if (line_points > MAX_SMOKE) {
                result = 0;
                break;
            }
        }
        if (cell_z >= grid_levels) {
            under_ground = 1;
            cell_z = grid_levels - 1;
            break;
        }
        if (y < 0 || cell_y >= grid_height || x < 0 || cell_x >= grid_width
                || z < 0) {
            break;
        }
        if (shown != 0) {
            dy = cell_y - view_y;
            dx = cell_x - view_x;
            row = -32 + (dy + dx) * 8;
            col = 288 - dy * 16 + dx * 16;
            row += sub_z + (sub_x + sub_y) / 2;
            col += 16 + sub_x - sub_y;
            if (DAT_00073a56 != 0) {
                if (col < 0) {
                    DAT_00073a1c = 1;
                    view_y += 10;
                    view_x -= 10;
                }
                if (col >= VIEW_WIDTH) {
                    DAT_00073a1c = 1;
                    view_y -= 10;
                    view_x += 10;
                }
                if (row < 0) {
                    DAT_00073a1c = 1;
                    view_y -= 9;
                    view_x -= 9;
                }
                if (row >= VIEW_HEIGHT) {
                    DAT_00073a1c = 1;
                    view_y += 9;
                    view_x += 9;
                }
            }
            visible = 0;
            if (row >= 0 && row < VIEW_HEIGHT && col >= 0
                    && col < VIEW_WIDTH) {
                visible = 1;
            }
        }
        if (in_first_cell == 0) {
            if (moved != 0) {
                marked_index = -1;
                for (i = 0, entry = entries; i < 80; i++, entry++) {
                    if (entry->is_active != 0 && entry->x == cell_x
                            && entry->y == cell_y) {
                        unit = entry->source;
                        if (entry->level == cell_z
                                || (entry->level - 1 == cell_z
                                    && unit->height < 0)
                                || (entry->level + 1 == cell_z
                                    && unit->height > 0)) {
                            marked_index = i;
                            cursor_entry = entry;
                        }
                    }
                }
            }
            if (marked_index != -1) {
                feet_z = unit->height;
                feet_z += LEVEL_HEIGHT - 1 - unit->base_height;
                feet_z += cursor_entry->level * LEVEL_HEIGHT;
                if (feet_z >= z) {
                    if (unit->is_kneeling != 0) {
                        head_z = unit->kneel_height;
                        head_z = feet_z - head_z;
                    } else {
                        head_z = unit->stand_height;
                        head_z = feet_z - head_z;
                    }
                    if (head_z <= z) {
                        line = (unsigned short *)loftemp_records
                                + unit->loft_index * 16;
                        line += sub_y;
                        mask = 0x8000;
                        mask >>= sub_x;
                        if (mask & *line) {
                            hit_unit = 1;
                            hit_zone = (z - head_z) * 10
                                    / (feet_z - head_z);
                            if (hit_zone >= 6) {
                                hit_zone = 3;
                            } else if (hit_zone >= 2) {
                                hit_zone = 2;
                            } else {
                                hit_zone = 1;
                            }
                        }
                    }
                }
            }
        }
        cell = cell_address(cell_x, cell_y, cell_z);
        for (i = 0; i < 4; i++, cell++) {
            if (*cell != 0) {
                loft = mcd_records[*cell].loft[(LEVEL_HEIGHT - 1 - sub_z)
                        / 2];
                if (loft != 0) {
                    shape = (unsigned short *)loftemp_records;
                    shape += loft * 16;
                    shape += sub_y;
                    mask = 0x8000;
                    mask >>= sub_x;
                    if (*shape & mask) {
                        hit_terrain = 1;
                        hit_unit = 0;
                        cursor_tile_type = i;
                        break;
                    }
                }
            }
        }
        if (shown == 0 && x == point_x && y == point_y && z == point_z) {
            result = 1;
            break;
        }
        if (shown != 0 && visible != 0) {
            view_z = cell_z;
            if (show_unit_marks != 0
                    && current_unit->unit_kind != KIND_CELATID) {
                draw_flying_shot(sub_x, sub_y, sub_z, cell_z, cell_y, cell_x);
            } else {
                add_overlay_entry(sub_x, sub_y, sub_z, cell_z, cell_y,
                                  cell_x);
            }
        }
        if (hit_terrain != 0 || hit_unit != 0) {
            break;
        }
        if (DAT_00073a34 != 0 && x == point_x && y == point_y
                && z == point_z) {
            break;
        }
    }
    if (show_unit_marks != 0) {
        if (cell_x < 0) {
            cell_x = 0;
        }
        if (cell_x >= grid_width) {
            cell_x = grid_width - 1;
        }
        if (cell_y < 0) {
            cell_y = 0;
        }
        if (cell_y >= grid_height) {
            cell_y = grid_height - 1;
        }
        if (cell_z < 0) {
            cell_z = 0;
        }
        if (cell_z >= grid_levels) {
            cell_z = grid_levels - 1;
        }
    }
    cursor_x = cell_x;
    cursor_y = cell_y;
    cursor_z = cell_z;
    if (shown != 0) {
        if (show_unit_marks == 0 && (under_ground != 0 || hit_terrain != 0
                || hit_unit != 0) && visible != 0) {
            if (impact_sound != 0) {
                play_sound(impact_sound, SOUND_VOLUME, col);
            }
            trace_active = 0;
            shot_countdown = 1;
            add_overlay_entry(sub_x, sub_y, sub_z, cell_z, cell_y, cell_x);
            draw_focus_box(row, col, cell_y, cell_x, cell_z);
            copy_to_screen(1);
        }
        if (hit_unit != 0) {
            set_facing_code(sub_x, sub_y);
        }
    }
    if (shown != 0 && DAT_00073a46 == 0) {
        redraw_mouse_cursor();
    }
    trace_active = 0;
    return result;
}
