#include "game.h"

#define LINE_BYTES 320
#define TEXT_COLOUR 219
#define VALUE_COLOUR 209
#define WEAPON_COLOUR 214
#define PICTURE_WIDTH 32
#define ROW_LENGTH 220          /* pixels for a row of people or vehicles */
#define FIRST_ITEM 5            /* carried_items before it are vehicles */
#define ITEM_COUNT 55
#define ON_MISSION 1            /* work_state of a craft away: inferred */

/* pictures of basebits.pck */
#define PIC_CRAFT 33
#define PIC_SOLDIER 38
#define PIC_ITEMS 39
#define PIC_VEHICLE 40
#define PIC_WEAPON 48

/* what a button does */
#define ACT_WEAPON_1 1
#define ACT_WEAPON_2 2
#define ACT_CREW 3
#define ACT_ITEMS 4
#define ACT_ARMOUR 5
#define ACT_LEAVE 6

/*
 * @0003efe0: equipment screen of the craft in `craft` (a slot of location).
 * Shows its damage and fuel in percent, its weapons, and one small picture
 * for each soldier, for every four items and for each vehicle. The buttons
 * open the screens that change them. Does nothing when the craft is away.
 */
void run_craft_equipment_screen(short craft)
{
    char *sprite;
    short items;
    short colour;
    short j;
    short buttons;
    short step;
    short weapon;
    short actions[6];
    short i;
    short clicked;

    colour = TEXT_COLOUR;
    format_unit_text(craft);
    if (cur_craft->work_state == ON_MISSION) {
        return;
    }
    for (;;) {
        buttons = 0;
        load_background_picture(14);
        load_palette_set(4);
        animate_box(90, 128, 20, 32, 0, 0, 200, 320, 20, 219);
        text_centre_x = 160;
        draw_text(unit_text, colour, 8, 40, 0);
        draw_text(game_text[646], colour, 24, 24, 1);
        print_decimal(cur_craft->damage * 100
                      / cur_craft_type->damage_capacity,
                      VALUE_COLOUR, text_x, 1);
        draw_small_char('%', VALUE_COLOUR, text_x);
        draw_text(game_text[307], colour, 24, 232, 1);
        print_decimal(cur_craft->fuel * 100 / cur_craft_type->fuel_capacity,
                      VALUE_COLOUR, text_x, 1);
        draw_small_char('%', VALUE_COLOUR, text_x);
        shadow_cursor = shadow_screen + 48 * LINE_BYTES + 144;
        sprite = (char *)basebits_pictures
                 + basebits_table[PIC_CRAFT + cur_craft->kind];
        draw_sprite(shadow_cursor, sprite, PICTURE_WIDTH);

        weapon = cur_craft->weapon_1;
        if (weapon != -1) {
            draw_text(game_text[store_items[weapon].text_index],
                      WEAPON_COLOUR, 48, 56, 1);
            draw_text(game_text[323], colour, 64, 56, 1);
            print_decimal(cur_craft->rounds_1, WEAPON_COLOUR, text_x, 1);
            draw_text(game_text[327], colour, 72, 56, 1);
            print_decimal(store_items[weapon].rounds, WEAPON_COLOUR,
                          text_x, 1);
            shadow_cursor = shadow_screen + 63 * LINE_BYTES + 121;
            sprite = (char *)basebits_pictures
                     + basebits_table[PIC_WEAPON + weapon];
            draw_sprite(shadow_cursor, sprite, PICTURE_WIDTH);
        }
        weapon = cur_craft->weapon_2;
        if (weapon != -1) {
            draw_text(game_text[store_items[weapon].text_index],
                      WEAPON_COLOUR, 48, 204, 1);
            draw_text(game_text[323], colour, 64, 204, 1);
            print_decimal(cur_craft->rounds_2, WEAPON_COLOUR, text_x, 1);
            draw_text(game_text[327], colour, 72, 204, 1);
            print_decimal(store_items[weapon].rounds, WEAPON_COLOUR,
                          text_x, 1);
            shadow_cursor = shadow_screen + 63 * LINE_BYTES + 184;
            sprite = (char *)basebits_pictures
                     + basebits_table[PIC_WEAPON + weapon];
            draw_sprite(shadow_cursor, sprite, PICTURE_WIDTH);
        }

        if (cur_craft_type->weapon_pods != 0) {
            draw_button(48, 24, 32, 24, colour, weapon_1_label);
            actions[buttons++] = ACT_WEAPON_1;
        }
        if (cur_craft_type->weapon_pods == 2) {
            draw_button(48, 272, 32, 24, colour, weapon_2_label);
            actions[buttons++] = ACT_WEAPON_2;
        }
        if (cur_craft_type->cargo_space != 0) {
            count_slot_soldiers(craft);
            draw_button(96, 24, 16, 64, colour, game_text[324]);
            actions[buttons++] = ACT_CREW;
            step = 10;
            while (soldier_count * step > ROW_LENGTH) {
                step--;
            }
            shadow_cursor = shadow_screen + 96 * LINE_BYTES + 96;
            sprite = (char *)basebits_pictures + basebits_table[PIC_SOLDIER];
            j = 0;
            if (soldier_count > 0) {
                do {
                    draw_sprite(shadow_cursor, sprite, PICTURE_WIDTH);
                    shadow_cursor += step;
                    j++;
                } while (j < soldier_count);
            }

            draw_button(120, 24, 16, 64, colour, game_text[325]);
            actions[buttons] = ACT_ITEMS;
            buttons++;
            items = 0;
            for (j = FIRST_ITEM; j < ITEM_COUNT; j++) {
                items += cur_craft->carried_items[j];
            }
            items /= 4;
            step = 10;
            while ((hwp_total + items) * step > ROW_LENGTH) {
                step--;
            }
            shadow_cursor = shadow_screen + 120 * LINE_BYTES + 96;
            sprite = (char *)basebits_pictures + basebits_table[PIC_ITEMS];
            i = 0;
            if (items > 0) {
                do {
                    draw_sprite(shadow_cursor, sprite, PICTURE_WIDTH);
                    shadow_cursor += step;
                    i++;
                } while (i < items);
            }
            sprite = (char *)basebits_pictures + basebits_table[PIC_VEHICLE];
            i = 0;
            if (hwp_total > 0) {
                do {
                    draw_sprite(shadow_cursor, sprite, PICTURE_WIDTH);
                    shadow_cursor += step;
                    i++;
                } while (i < hwp_total);
            }

            draw_button(144, 24, 16, 64, colour, game_text[326]);
            actions[buttons] = ACT_ARMOUR;
            buttons++;
        }
        draw_button(168, 128, 24, 64, colour, game_text[77]);
        actions[buttons] = ACT_LEAVE;
        copy_to_screen(1);
        do {
            clicked = poll_button_click();
        } while (clicked == 0);
        switch (actions[clicked - 1]) {
        case ACT_WEAPON_1:
            give_stock_to_unit(craft, 1);
            break;
        case ACT_WEAPON_2:
            give_stock_to_unit(craft, 2);
            break;
        case ACT_CREW:
            toggle_soldier_craft(craft);
            break;
        case ACT_ITEMS:
            apply_pick_to_unit(craft);
            break;
        case ACT_ARMOUR:
            soldier_screen_loop(craft);
            break;
        case ACT_LEAVE:
            return;
        }
    }
}
