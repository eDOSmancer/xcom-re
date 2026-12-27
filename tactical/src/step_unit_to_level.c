#include "game.h"

/*
 * @0003ac70: move the active unit one level at a time towards the given
 * level (its height). Each step redraws the unit's rectangle on the
 * screen; nothing is drawn when the unit's cell is off the screen.
 */
void step_unit_to_level(short level)
{
    struct entry14 *pos;
    short step;
    short cur;
    short a;
    short b;
    short sx;
    short sy;
    short on_screen;

    pos = current_entry;
    step = 1;
    cur = current_unit->height;
    if (cur != level) {
        if (cur > level) {
            step = -1;
        }
        on_screen = is_in_scan_band(current_entry->y,
                                 current_entry->x);
        if (on_screen != 0) {
            current_unit->bit_0 = 0;
            a = current_entry->y - view_y;
            b = current_entry->x - view_x;
            view_z = current_entry->level;
            sx = (a + b) * 8 - 0x20 + current_unit->height;
            sy = 0x120 - a * 16 + b * 16;
            if (sx + 0x28 >= 0 && sx < 0xa0 && sy + 0x20 >= 0 && sy < 0x140) {
                current_entry = NULL;
                draw_view_window();
                copy_to_screen(1);
                lower_plane_byte(pos->x, pos->y, pos->level);
                build_view_planes(view_y - 5, view_x - 14);
                if (pos->in_group != 0) {
                    clip_left = sy - 16;
                    clip_right = sy + 0x30;
                    clip_top = sx;
                    clip_bottom = clip_top + 0x38;
                } else {
                    clip_left = sy;
                    clip_right = sy + 0x20;
                    clip_top = sx;
                    clip_bottom = clip_top + 0x28;
                }

                if (clip_top < 0) {
                    clip_top = 0;
                }
                if (clip_left < 0) {
                    clip_left = 0;
                }
                if (clip_bottom > 0x90) {
                    clip_bottom = 0x90;
                }
                if (clip_right > 0x140) {
                    clip_right = 0x140;
                }
                while (cur != level) {
                    cur += step;
                    current_unit->height += step;
                    sx += step;
                    clip_top += step;
                    clip_bottom += step;
                    if (clip_top < 0) {
                        clip_top = 2;
                    }
                    if (clip_bottom < 0) {
                        clip_bottom = 0;
                    }
                    if (clip_top > 0x90) {
                        clip_top = 0x90;
                    }
                    if (clip_bottom > 0x90) {
                        clip_bottom = 0x8c;
                    }
                    draw_view_cells(0, 0);
                    if (move_speed != 0) {
                        call_with_low_word(move_speed);
                    }
                    copy_rect_to_screen(clip_left, clip_top,
                                 clip_right, clip_bottom);
                }
                current_entry = pos;
            }
        }
    }
}
