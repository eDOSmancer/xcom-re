#include "game.h"

#define SLOT_COUNT 50         /* slot records of location */
#define KIND_CRAFT 2          /* slot kind of a craft in the air */
#define UNIT_KIND_ZERO 0      /* these two unit kinds use speed / 100 */
#define UNIT_KIND_THREE 3
#define TARGET_KIND 7         /* slot kind that is cleared */
#define DIALOG_SIZE 90        /* size of the dialogs */
#define DIALOG_PICTURE 12
#define DIALOG_PALETTE 5
#define HALF_TURN (LON_UNITS / 2)
#define QUARTER_TURN (LON_UNITS / 4)
#define BUTTON_SECOND 2

/*
 * @0002b800: each craft in the air (slot kind 2) that has a unit loses part
 * of its fuel. When less than half of the value fuel_capacity of its kind is
 * left, the time to its base slot (from the distance and the max_speed
 * of the kind) is compared with the time that the fuel lasts. If the fuel
 * lasts no longer than the way, the craft is detached: a box tells the
 * player, and the second button sets time_scale and time_steps_left.
 */
void check_craft_fuel(void)
{
    short k;
    int left;
    struct unit_rec *unit;
    short kind;
    short cosine;
    int fuel_time;
    struct slot_entry *slot;
    short dx;
    short idx;
    int limit;
    short middle;
    int way_time;
    struct slot_entry *base;
    short dy;
    short amount;
    short button;

    way_time = 0;
    slot = location;
    for (k = 0; k < SLOT_COUNT; k++, slot++) {
        if (slot->kind != KIND_CRAFT) {
            continue;
        }
        unit = &craftlist[(short)slot->unit];
        if (unit->altitude == 0 || unit->is_at_base) {
            continue;
        }

        if (unit->kind == UNIT_KIND_ZERO || unit->kind == UNIT_KIND_THREE) {
            amount = unit->speed / 100;
        } else {
            amount = 1;
        }
        if (amount >= unit->fuel) {
            continue;
        }
        unit->fuel -= amount;
        if (unit->is_detached) {
            continue;
        }

        kind = unit->kind;
        limit = unit_kind_table[kind].fuel_capacity / 2;
        left = unit->fuel - amount;
        if (left >= limit) {
            continue;
        }
        fuel_time = left / (unit_kind_table[kind].max_speed / 100);

        idx = unit->base_slot;
        if (idx == -1) {
            continue;
        }
        base = location + idx;
        dx = slot->longitude - base->longitude;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx > HALF_TURN) {
            dx = LON_UNITS - dx;
        }
        dy = slot->latitude - location[idx].latitude;
        if (dy < 0) {
            dy = -dy;
        }
        middle = (slot->latitude + location[idx].latitude) / 2;
        if (middle >= 0) {
            cosine = cos_table[middle];
        } else {
            cosine = sine_table[middle + QUARTER_TURN];
        }
        way_time = (cosine >> 8) * dx;
        way_time += 4 * dy;
        way_time = way_time * 3 * 4 / unit_kind_table[kind].max_speed + 1;
        if (way_time < fuel_time) {
            continue;
        }

        if (unit->active == 1) {
            idx = unit->slot;
            if (location[idx].kind == TARGET_KIND) {
                location[idx].kind = 0;
            }
        }
        detach_slot(k);
        unit->is_detached = 1;
        if (unit->link != -1) {
            interdata[unit->link].flag = 1;
            unit->link = -1;
        }

        load_background_picture(DIALOG_PICTURE);
        load_palette_set(DIALOG_PALETTE);
        animate_box(DIALOG_SIZE, 144, 20, 32, 40, 16, 120, 224, 20, 134);
        text_centre_x = 128;
        build_slot_label(k);
        text_centre_x = 128;
        draw_text(slot_label, 0x8b, 60, 0, 0);
        text_centre_x = 128;
        draw_text(game_text[803], 0x8b, DIALOG_SIZE, 0, 1);
        draw_button(120, 30, 18, DIALOG_SIZE, 0x86, game_text[77]);
        draw_button(120, 136, 18, DIALOG_SIZE, 0x86, game_text[181]);
        copy_to_screen(1);
        wait_for_flag();
        do {
            button = poll_button_click();
        } while (button == 0);
        if (button == BUTTON_SECOND) {
            time_scale = 1;
            time_steps_left = 1;
        }
    }
}
