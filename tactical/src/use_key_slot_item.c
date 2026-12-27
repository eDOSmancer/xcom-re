#include "game.h"

/*
 * @00019e90: apply the key slot with the given index to the active unit:
 * redraw the panel with the slot's item kind, free the unit's item field
 * 0x35 or 0x36 that the slot stood for, charge a quarter of max_time_units
 * from the unit's time_units, and put the cursor on the slot's cell. The
 * origin (view_y .. view_z) is restored at the end.
 */
void use_key_slot_item(short index)
{
    struct key_slot *slot;
    short y;
    short x;
    short z;

    show_unit_marks = 1;
    set_screen_position(current_entry);
    unit_load_limit = current_unit->load_limit;
    slot = &key_slots[index];
    ramp_rate = item_kinds[slot->kind].weight;
    unpack_picture(icons_picture, screen);
    DAT_00091fe0 = 0;
    DAT_00091fdc = 0;
    y = view_y;
    fire_speed = 3;
    shot_countdown = 3;
    x = view_x;
    z = view_z;
    floorob_picture = floorob_pictures + (unsigned short)floorob_table[
        (short)item_kinds[slot->kind].floorob_index];
    ramp_step = 0;
    if (slot->hand == 1) {
        current_unit->left_hand = 255;
    }
    if (slot->hand == 0) {
        current_unit->right_hand = 255;
    }
    mouse_on_map = 0;
    draw_view_window();
    unpack_picture(icons_picture, screen);
    shot_accuracy = 100;
    DAT_00073a1c = 1;
    trace_shot_path(1);
    view_z = z;
    current_unit->time_units -= current_unit->max_time_units / 4;
    view_y = y;
    view_x = x;
    slot->entry_index = -1;
    if (cursor_tile_type == 1 || cursor_tile_type == 2) {
        step_cursor_towards_last();
    }
    slot->cell[0] = cursor_y;
    slot->cell[1] = cursor_x;
    slot->cell[2] = cursor_z;
    update_column_level(cursor_y, cursor_x, cursor_z);
    draw_view_window();
    copy_screen_range(1, screen, screen + 0xb400);
    show_unit_marks = 0;
}
