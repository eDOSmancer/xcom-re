#include "game.h"

#define VIEW_WIDTH 320
#define VIEW_ROWS 0x90       /* rows of the map view */
#define STEP_VOLUME 0x3f
#define FLOOR_STEP 0         /* the kind of floor chooses the sound */

/* walked_floor_kind is two bytes long and is written as a short here. It is
 * declared as int for SoundFilter, which reads it that way. */
#define FLOOR_WALKED_ON (*(short *)&walked_floor_kind)

/*
 * @0003da20: slides the unit of the current entry from its cell to the
 * next one (next_step_y, next_step_x) in 8 or 16 frames, half as many when
 * it covers four cells. Every frame saves the block of the screen under the
 * unit, draws it, shows the block and puts it back. The step sound of the
 * unit kind is played once at the start, that of the floor every third
 * frame. Nothing is drawn when either cell is out of view. At the end the
 * entry takes the new cell.
 */
void walk_unit_to_cell(void)
{
    int scale;
    short level;
    short step_wait;
    short column;
    short row;
    short steps;
    short dx;
    short lift;
    short frame;
    short x;
    unsigned char *cell;
    short sound;
    short i;
    short dy;
    short y;
    short frames;
    short shown;

    sound = unit_step_sound[current_unit->unit_kind][0];
    frame = 1;
    if (sound == FLOOR_STEP) {
        cell = cell_address(current_x, current_y,
                current_z);
        FLOOR_WALKED_ON = mcd_records[cell[0]].footstep;
        if (cell[3] != 0) {
            FLOOR_WALKED_ON = mcd_records[cell[3]].footstep;
        }
    }
    if (current_unit->unit_kind == KIND_TANK && current_unit->rank != 0) {
        sound = 10;
    }
    if (current_unit->unit_kind == KIND_XCOM_2 && current_unit->bit_2 != 0) {
        sound = 4;
    }
    if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
        shown = is_in_scan_band(current_entry->y, current_entry->x);
        if (DAT_00073a46 != 0 && shown == 0) {
            set_origin(current_y, current_x, current_z);
            shown = 1;
        }
        if (shown != 0
                && is_in_scan_band(next_step_y, next_step_x) != 0) {
            current_unit->bit_0 = 1;
            if (DAT_0008d53e == 0) {
                DAT_0008d53e = 1;
                view_z = current_entry->level;
                clip_left = 0;
                clip_right = VIEW_WIDTH;
                clip_top = 0;
                clip_bottom = VIEW_ROWS;
                draw_view_window();
            }
            level = lower_plane_byte(current_entry->x, current_entry->y,
                    current_entry->level);
            row = current_y - view_y;
            column = current_x - view_x;
            y = (row + column) * 8 - 0x20;
            x = 0x120 - row * 16 + column * 16;
            lift = current_unit->height;
            y += lift;
            if (current_unit->facing % 2 != 0) {
                steps = 16;
            } else {
                steps = 8;
            }
            dx = walk_dx_facing[current_unit->facing];
            dy = walk_dy_facing[current_unit->facing];
            frames = 9;
            step_lift = 0;
            scale = 1;
            if (current_entry->in_group != 0
                    && current_unit->unit_kind != KIND_TANK) {
                steps /= 2;
                scale = 2;
                frames = 5;
            }
            step_wait = 1;
            if (sound != FLOOR_STEP) {
                play_sound(sound, STEP_VOLUME, x + 16);
            }
            for (i = 0; i < steps; i++) {
                if (current_entry->in_group != 0) {
                    clip_bottom = y + 56;
                    clip_left = x - 16;
                    clip_top = y;
                    clip_right = x + 48;
                } else {
                    clip_bottom = y + 40;
                    clip_top = y;
                    clip_left = x;
                    clip_right = x + 32;
                }
                if (clip_top < 0) {
                    clip_top = 0;
                }
                if (clip_left < 0) {
                    clip_left = 0;
                }
                if (clip_bottom > VIEW_ROWS) {
                    clip_bottom = VIEW_ROWS;
                }
                if (clip_right > VIEW_WIDTH) {
                    clip_right = VIEW_WIDTH;
                }
                save_block_from_screen(clip_top, clip_left, clip_bottom,
                        clip_right);
                if (current_entry->in_group != 0) {
                    draw_unit_by_kind(current_unit, y, x, frame, level, 0);
                    draw_unit_by_kind(current_unit, y + 8, x + 16, frame,
                            level, 1);
                    draw_unit_by_kind(current_unit, y + 8, x - 16, frame,
                            level, 2);
                    draw_unit_by_kind(current_unit, y + 16, x, frame, level,
                            3);
                } else {
                    draw_unit_by_kind(current_unit, y, x, frame, level, 0);
                }
                redraw_cells_in_front();
                if (move_speed != 0) {
                    call_with_low_word(move_speed);
                }
                if (DAT_00073a1c != 0) {
                    copy_rect_to_screen(0, 0, VIEW_WIDTH, VIEW_ROWS);
                    DAT_00073a1c = 0;
                } else {
                    copy_rect_to_screen(clip_left, clip_top, clip_right,
                            clip_bottom);
                }
                copy_block_to_screen();
                step_lift = step_up * (i + 1) / steps
                        - step_up * i / steps;
                lift += step_lift;
                frame++;
                if (frame == frames) {
                    frame = 1;
                    step_up = 0;
                }
                y += step_lift;
                y += dx * scale;
                x += dy * scale;
                if (sound == FLOOR_STEP && --step_wait == 0) {
                    play_sound(sound, STEP_VOLUME, x + 16);
                    step_wait = 3;
                }
            }
        }
    }
    current_entry->y = next_step_y;
    current_entry->x = next_step_x;
    if (current_entry->in_group != 0) {
        current_entry[1].y = next_step_y;
        current_entry[1].x = next_step_x + 1;
        current_entry[2].y = next_step_y + 1;
        current_entry[2].x = next_step_x;
        current_entry[3].y = next_step_y + 1;
        current_entry[3].x = next_step_x + 1;
    }
    current_y = next_step_y;
    current_x = next_step_x;
    current_unit->height = tile_level;
    StopFx(sound);
}
