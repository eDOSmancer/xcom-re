#include "game.h"

/*
 * @00026ca0: draw map entry `index` (entries) when it lies in the
 * view. The unit's sprite column is drawn in plane steps, then its
 * sprite rows; the unit bytes +0d and +0e are saved and put back.
 */
void draw_map_entry(short index)
{
    short y;
    short k;
    short row;
    short limit;
    short sprite;
    struct entry14 *entry;
    short steps;
    struct battle_unit *unit;
    short dx_rel;
    unsigned short plane;
    short saved_e;
    short saved_d;
    short x;
    short level;
    short ay_rel;

    entry = &entries[index];
    unit = entry->source;
    if (entry->taken_over != 0 || entry->side == active_side) {
        dx_rel = entry->y - view_y;
        ay_rel = entry->x - view_x;
        y = -32 + 8 * (dx_rel + ay_rel);
        x = 288 - 16 * dx_rel + 16 * ay_rel;
        y += unit->height;
        if (y + 40 >= 0 && y < 160 && x + 32 >= 0 && x < 320) {
            saved_d = unit->health;
            unit->health = 1;
            unit->bit_0 = 0;
            saved_e = unit->stun;
            unit->stun = 0;
            level = entry->level;
            if (level != view_z) {
                view_z = level;
                draw_view_window();
                copy_to_screen(1);
            }
            if (entry->in_group) {
                clip_left = x - 16;
                clip_right = x + 48;
                clip_top = y;
                clip_bottom = y + 56;
            } else {
                clip_left = x;
                clip_right = x + 32;
                clip_top = y;
                clip_bottom = y + 40;
            }
            if (clip_top < 0) {
                clip_top = 0;
            }
            if (clip_left < 0) {
                clip_left = 0;
            }
            if (clip_bottom > 144) {
                clip_bottom = 144;
            }
            if (clip_right > 320) {
                clip_right = 320;
            }
            plane = lower_plane_byte(entry->x, entry->y,
                                     entry->level);
            steps = 3 - unit->facing;
            if (steps < 0) {
                steps += 8;
            }
            for (k = 0; k < steps; k++) {
                unit->facing++;
                if (unit->facing == 8) {
                    unit->facing = 0;
                }
                draw_view_cells(0, 0);
                call_with_low_word(2);
                copy_rect_to_screen(clip_left, clip_top, clip_right,
                             clip_bottom);
            }
            sprite = unit_kind_sprite[unit->unit_kind];
            if (sprite != 0 && DAT_00071c48 == 0) {
                unit->bit_0 = 1;
                if (unit->unit_kind == KIND_ZOMBIE) {
                    limit = 18;
                } else {
                    limit = 3;
                }
                build_view_planes(view_y - 5, view_x - 14);
                draw_view_cells(0, 0);
                for (row = 0; row < limit; row++) {
                    save_block_from_screen(clip_top, clip_left,
                                           clip_bottom, clip_right);
                    draw_indexed_sprite(sprite, unit->sprite_base,
                                        unit->sprite_table, y, x, plane);
                    draw_cell_list(DAT_00074150, 9, entry->y,
                                 entry->x, entry->level);
                    if (limit == 18) {
                        call_with_low_word(8);
                    } else {
                        call_with_low_word(DAT_00071fa8[row]);
                    }
                    copy_rect_to_screen(clip_left, clip_top, clip_right,
                                 clip_bottom);
                    copy_block_to_screen();
                    sprite++;
                }
            }
            unit->health = saved_d;
            unit->stun = saved_e;
        }
    }
}
