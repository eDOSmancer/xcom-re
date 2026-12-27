#include "game.h"

/*
 * @00027db0: add an entry to the overlay ring (overlay_ring). Every
 * countdown step is one entry; when the countdown reaches zero the slots
 * are rebuilt from the ring, merged by key, and the rectangle covering them
 * is redrawn. Arguments: eax, edx, ebx, ecx, then two on the stack.
 * `i` is used once as a flag before it counts (its own name for that flag
 * changes the registers).
 */
void add_overlay_entry(short col, short row, short base, short layer,
                       short x, short y)
{
    short left;
    short bottom;
    short i;
    struct overlay_entry *entry;
    short mid;
    short dx_rel;
    short ay_rel;
    short k;
    struct overlay_slot *slot;

    overlay_head++;
    if (overlay_head == overlay_count) {
        overlay_head = 0;
    }
    entry = &overlay_ring[overlay_head];
    mid = (row + col) / 2;
    left = col + 0x10 - row;
    i = mid < 8;
    entry->key_08 = layer;
    entry->key_00 = i;
    entry->col_02 = left;
    bottom = mid + 0x17;
    entry->row_06 = bottom;
    entry->row_04 = base + mid;
    entry->key_0a = x;
    shot_countdown--;
    entry->key_0c = y;
    if (shot_countdown == 0) {
        shot_countdown = fire_speed;
        for (i = 0, slot = overlay_slots; i < 6; i++, slot++) {
            slot->key_00 = -1;
        }
        for (i = 0, entry = overlay_ring; i < overlay_count; i++, entry++) {
            if (entry->key_00 != -1) {
                for (k = 0, slot = overlay_slots; k < 6; k++, slot++) {
                    if (slot->key_00 == -1) {
                        slot->key_00 = entry->key_0a;
                        slot->key_02 = entry->key_0c;
                        slot->key_04 = entry->key_08;
                        slot->lo_0a = entry->row_04;
                        slot->hi_0c = entry->row_06;
                        slot->lo_06 = entry->col_02;
                        slot->hi_08 = entry->col_02;
                        dx_rel = slot->key_00 - view_y;
                        ay_rel = slot->key_02 - view_x;
                        slot->sx_0e = -32 + 8 * (dx_rel + ay_rel);
                        slot->sy_10 = 288 - 16 * dx_rel + 16 * ay_rel;
                        break;
                    }
                    if (slot->key_00 == entry->key_0a
                            && slot->key_02 == entry->key_0c
                            && slot->key_04 == entry->key_08) {
                        if (entry->row_04 < slot->lo_0a) {
                            slot->lo_0a = entry->row_04;
                        }
                        if (entry->row_06 > slot->hi_0c) {
                            slot->hi_0c = entry->row_06;
                        }
                        if (entry->col_02 < slot->lo_06) {
                            slot->lo_06 = entry->col_02;
                        }
                        if (entry->col_02 > slot->hi_08) {
                            slot->hi_08 = entry->col_02;
                        }
                        break;
                    }
                }
            }
        }
        clip_top = 0x90;
        clip_bottom = 0;
        clip_left = 0x140;
        clip_right = 0;
        for (k = 0, slot = overlay_slots; k < 6; k++, slot++) {
            if (slot->key_00 != -1) {
                if (slot->sx_0e + slot->lo_0a < clip_top) {
                    clip_top = slot->sx_0e + slot->lo_0a;
                }
                if (slot->sx_0e + slot->hi_0c > clip_bottom) {
                    clip_bottom = slot->sx_0e + slot->hi_0c;
                }
                if (slot->sy_10 + slot->lo_06 < clip_left) {
                    clip_left = slot->sy_10 + slot->lo_06;
                }
                if (slot->sy_10 + slot->hi_08 > clip_right) {
                    clip_right = slot->sy_10 + slot->hi_08;
                }
            }
        }
        clip_top -= 2 * fire_speed;
        clip_bottom += 2 * fire_speed;
        clip_left -= 4 * fire_speed;
        clip_right += 4 * fire_speed;
        if (clip_top < 0) {
            clip_top = 0;
        }
        if (clip_bottom > 0x90) {
            clip_bottom = 0x90;
        }
        if (clip_left < 0) {
            clip_left = 0;
        }
        if (clip_right > 0x140) {
            clip_right = 0x140;
        }
        if (DAT_00073a1c != 0) {
            draw_view_window();
            copy_rect_to_screen(0, 0, 0x140, 0x90);
            DAT_00073a1c = 0;
        } else {
            draw_view_cells(0, 0);
            copy_rect_to_screen(clip_left, clip_top, clip_right,
                         clip_bottom);
        }
    }
}
