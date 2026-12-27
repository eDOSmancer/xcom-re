#include "game.h"

/*
 * @0003bb50: draws the detail screen of slot `slot_index`: the picture,
 * the name of its unit's kind, what the unit is doing and a list of labelled
 * values. State 0 and state 1 show the same text. Inferred from the register
 * allocation: that those two cases are written out separately, and which
 * numbers go through an int before they are used.
 */
void draw_slot_info(short slot_index)
{
    struct slot_entry *place;
    short kind;
    int index;
    struct unit_rec *unit;
    unsigned char label;
    unsigned char value; /* colour of the values */
    unsigned char state; /* colour of the line about the state */
    int amount;
    int number;
    struct entry_1c *entry;

    place = &location[slot_index];
    index = place->unit;
    unit = &craftlist[index];
    entry = &unit_kind_table[unit->kind];
    label = 0xf0;
    value = 0x86;
    load_background_picture(12);
    state = 0x8b;
    load_palette_set(5);
    draw_box(8, 8, 0xb8, 0xf0, label);
    draw_text(game_text[entry->text_index], label, 0x14, 0x20, 0);
    draw_text("-", label, 0x14, -1, 0);
    print_decimal(place->value, label, text_x, 0);
    draw_text(game_text[288], label, 0x24, 0x20, 1);
    if (unit->is_detached) {
        if (unit->damage != 0) {
            draw_text(game_text[289], state, 0x20, -1, 1);
        } else {
            draw_text(game_text[290], state, 0x20, -1, 1);
        }
    } else {
        if (unit->active == 0) {
            draw_text(game_text[291], state, 0x20, -1, 1);
        }
        if (unit->active == 3) {
            draw_text(game_text[292], state, 0x20, -1, 1);
        }
        if (unit->active == 1) {
            kind = location[unit->slot].kind;
            switch (kind) {
                case 1:
                    draw_text(game_text[293], state, 0x20, -1, 1);
                    break;
                case 3:
                    draw_text(game_text[294], state, 0x20, -1, 1);
                    break;
                case 4:
                    draw_text(game_text[295], state, 0x20, -1, 1);
                    break;
                case 5:
                    draw_text(game_text[296], state, 0x20, -1, 1);
                    break;
                case 6:
                    draw_text(game_text[297], state, 0x20, -1, 1);
                    break;
                case 7:
                    draw_text(game_text[298], state, 0x20, -1, 1);
                    break;
                case 8:
                    draw_text(game_text[249], state, 0x20, -1, 1);
                    break;
            }
            if (kind != 3) {
                number = unit->slot;
                print_decimal(location[number].value, state, text_x, 1);
            }
        }
    }
    draw_text(game_text[299], label, 0x34, 0x20, 1);
    draw_text(baselist[location[unit->base_slot].unit].name, value, 0x14, -1,
        1);
    draw_text(game_text[300], label, 0x3c, 0x20, 1);
    print_decimal(unit->speed, value, text_x, 1);
    draw_text(game_text[301], label, 0x44, 0x20, 1);
    number = entry->max_speed;
    print_decimal(number, value, text_x, 1);
    draw_text(game_text[302], label, 0x4c, 0x20, 1);
    switch (unit->altitude) {
        case 0:
            draw_text(game_text[303], value, 0x4c, -1, 1);
            break;
        case 1:
            draw_text(game_text[303], value, 0x4c, -1, 1);
            break;
        case 2:
            draw_text(game_text[304], value, 0x4c, -1, 1);
            break;
        case 3:
            draw_text(game_text[305], value, 0x4c, -1, 1);
            break;
        case 4:
            draw_text(game_text[306], value, 0x4c, -1, 1);
            break;
    }
    draw_text(game_text[307], label, 0x54, 0x20, 1);
    number = unit->fuel * 100;
    number /= entry->fuel_capacity;
    print_decimal((short)number, value, text_x, 1);
    draw_text("%", value, 0x54, -1, 1);
    draw_text(game_text[308], label, 0x5c, 0x20, 1);
    if (unit->weapon_1 == -1) {
        draw_text(game_text[309], value, 0x5c, -1, 1);
    } else {
        index = store_items[unit->weapon_1].text_index;
        draw_text(game_text[index], value, 0x5c, -1, 1);
        draw_text(game_text[310], label, 0x5c, 0xa4, 1);
        number = unit->rounds_1;
        print_decimal(number, value, text_x, 1);
    }
    draw_text(game_text[311], label, 0x64, 0x20, 1);
    if (unit->weapon_2 == -1) {
        draw_text(game_text[309], value, 0x64, -1, 1);
    } else {
        index = unit->weapon_2;
        number = store_items[index].text_index;
        draw_text(game_text[number], value, 0x64, -1, 1);
        draw_text(game_text[310], label, 0x64, 0xa4, 1);
        amount = unit->rounds_2;
        print_decimal(amount, value, text_x, 1);
    }
}
