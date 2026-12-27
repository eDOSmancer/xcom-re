#include "game.h"

#define COLOUR_BUTTON 0x86
#define COLOUR_VALUE 0x8b

/*
 * @00043fb0: the information screen of the unit in slot `slot`. Two layouts,
 * chosen by bit 6 of the unit: a short list of five lines or a longer one
 * of nine. When `with_note` is set a second line is printed under the
 * title. Waits for a click; the first button (click 1) also resets the
 * angles of the slot.
 */
void show_craft_info(short slot, short with_note)
{
    short text_x;
    short bearing;
    short level;
    short click;
    short width;
    short colour;
    int number;
    struct entry_1c *kind;
    struct unit_rec *unit;

    colour = COLOUR_BUTTON;
    number = location[slot].unit;
    unit = &craftlist[number];
    kind = unit_kind_table + unit->kind;
    level = unit->speed;
    click = 0;
    if (unit->altitude == 0) {
        level = 0;
    }
    build_slot_label(slot);
    box_count = 0;
    if (!unit->bit_6) {
        text_x = 0x30;
        width = 0x82;
        load_background_picture(0xf);
        load_palette_set(8);
        animate_box(0x5a, 0x70, 0x14, 0x20, 0x30, 0x18, 0x78, 0xd0, 0x14,
            colour);
        draw_text(slot_label, colour, 0x38, 0x30, 0);
        if (with_note != 0) {
            draw_text(game_text[379], colour, 0x48, 0x30, 1);
        }
        draw_text(game_text[380], colour, 0x52, text_x, 1);
        dot_leader(colour, width, 1);
        draw_text(game_text[368 + kind->field_0e], COLOUR_VALUE, 0x52,
            width, 1);
        draw_text(game_text[381], colour, 0x5a, text_x, 1);
        dot_leader(colour, width, 1);
        draw_text(game_text[374 + unit->altitude], COLOUR_VALUE, 0x5a,
            width, 1);
        draw_text(game_text[382], colour, 0x62, text_x, 1);
        bearing = bearing_sector(location[slot].longitude,
            location[slot].latitude, unit->longitude, unit->latitude);
        dot_leader(colour, width, 1);
        draw_text(game_text[358 + bearing], COLOUR_VALUE, 0x62, width, 1);
        draw_text(game_text[383], colour, 0x6a, text_x, 1);
        dot_leader(colour, width, 1);
        print_decimal_at(level, COLOUR_VALUE, 0x6a, width, 1);
        draw_button(0x80, 0x30, 0xc, 0xa0, COLOUR_BUTTON, game_text[384]);
        draw_button(0x90, 0x30, 0xc, 0xa0, COLOUR_BUTTON, game_text[50]);
    } else {
        load_background_picture(0xf);
        load_palette_set(3);
        text_x = 0x1c;
        width = 0x73;
        animate_box(0x5a, 0x70, 0x14, 0x20, 0xa, 0x10, 0xb4, 0xe0, 0x14,
            colour);
        draw_text(slot_label, colour, 0x14, 0x1c, 0);
        if (with_note != 0) {
            draw_text(game_text[379], colour, 0x24, 0x1c, 1);
        }
        text_centre_x = 0x80;
        text_wrap_width = 0xc8;
        draw_text(game_text[722], colour, 0x2c, text_x, 1);
        draw_text(game_text[380], colour, 0x3c, text_x, 1);
        dot_leader(colour, width, 1);
        draw_text(game_text[368 + kind->field_0e], COLOUR_VALUE, 0x3c,
            width, 1);
        draw_text(game_text[381], colour, 0x44, text_x, 1);
        dot_leader(colour, width, 1);
        draw_text(game_text[374 + unit->altitude], COLOUR_VALUE, 0x44,
            width, 1);
        draw_text(game_text[382], colour, 0x4c, text_x, 1);
        dot_leader(colour, width, 1);
        bearing = bearing_sector(location[slot].longitude,
            location[slot].latitude, unit->longitude, unit->latitude);
        draw_text(game_text[358 + bearing], COLOUR_VALUE, 0x4c, width, 1);
        draw_text(game_text[383], colour, 0x54, text_x, 1);
        dot_leader(colour, width, 1);
        print_decimal_at(level, COLOUR_VALUE, 0x54, width, 1);
        draw_text(game_text[723], colour, 0x60, text_x, 1);
        dot_leader(colour, width, 1);
        draw_text(game_text[unit_kind_table[unit->kind].text_index],
            COLOUR_VALUE, 0x60, width, 1);
        draw_text(game_text[724], colour, 0x68, text_x, 1);
        dot_leader(colour, width, 1);
        draw_text(game_text[kind_pair_text[unit->group]], COLOUR_VALUE,
            0x68, width, 1);
        draw_text(game_text[725], colour, 0x70, text_x, 1);
        dot_leader(colour, width, 1);
        draw_text(game_text[mission_part_text[unit->mission_part]],
            COLOUR_VALUE,
            0x70, width, 1);
        draw_text(game_text[726], colour, 0x78, text_x, 1);
        dot_leader(colour, width, 1);
        draw_text(game_text[region_text_id[unit->region]], COLOUR_VALUE,
            0x78, width, 1);
        draw_button(0x90, 0x30, 0xc, 0xa0, COLOUR_BUTTON, game_text[384]);
        draw_button(0xa0, 0x30, 0xc, 0xa0, COLOUR_BUTTON, game_text[50]);
    }
    copy_to_screen(1);
    wait_for_flag();
    while (click == 0) {
        click = poll_button_click();
    }
    if (click == 1) {
        set_slot_angles(slot);
        time_scale = 1;
        time_steps_left = 1;
    }
    redraw_needed = 1;
    init_counters();
}
