#include "game.h"

#define NO_ITEM 0xff
#define NEEDS 3
#define VALUE_COLOUR 0xd1

/*
 * @0001bbc0: the screen that asks whether to start making product `item` at
 * base `base`: its cost, its needs and the stores it takes. Returns 1 when
 * the user agrees (second button), else 0.
 * Inferred: the language test and `small`, which is never read. The original
 * only shows that a branch without effect stands after lookup_graphic;
 * end_research has these lines word for word at the same place and hands
 * `small` to draw_text, where 0 is written here.
 */
short confirm_production(short base, short item)
{
    char *name;
    unsigned short result = 0;
    short enough = 1;
    char *text;
    unsigned short choice = 0;
    unsigned short hours;
    short top = 20;
    int small;
    short left = 0;
    short k;
    short height = 160;
    short graphic;
    short n;
    unsigned short y;
    short width = 320;
    unsigned short colour = 0xdb;

    if (base_points(base) <= product_table[item].work_space + 1) {
        load_background_picture(0x11);
        load_palette_set(7);
        show_text_screen(5, 0xf2);
    } else {
        load_background_picture(0x11);
        load_palette_set(7);
        draw_box(top, left, height, width, (unsigned char) colour);
        graphic = product_table[item].graphic_id;
        text = lookup_graphic(graphic);
        if (settings.language == 1) {
            small = 1;
        } else {
            small = 0;
        }
        text_centre_x = 160;
        draw_text(text, colour, top + 10, left + 16, 0);
        hours = product_table[item].engineer_hours;
        print_decimal_at(hours, colour, top + 30, left + 16, 1);

        draw_text(game_text[108], colour, top + 40, -1, 1);
        draw_text(game_text[109], colour, top + 40, left + 16, 1);
        print_decimal(product_table[item].unit_cost, VALUE_COLOUR, text_x, 1);
        draw_text(game_text[110], colour, top + 50, left + 16, 1);
        print_decimal(product_table[item].work_space, VALUE_COLOUR, text_x, 1);
        if (product_table[item].sub_08[0] != NO_ITEM) {
            text_centre_x = 160;
            draw_text(game_text[111], colour, top + 64, 0, 1);
            draw_text(game_text[112], colour, top + 72, 30, 1);
            draw_text(game_text[113], colour, top + 72, 155, 1);
            draw_text(game_text[114], colour, top + 72, 230, 1);
            for (y = top + 90, k = 0; k < NEEDS; k++) {
                if ((material_ids[k] = product_table[item].sub_08[k])
                        != NO_ITEM) {
                    name = lookup_graphic(material_ids[k]);
                    draw_text(name, colour, y, 30, 1);
                    material_amounts[k] = product_table[item].sub_0b[k];
                    print_decimal_at(material_amounts[k], VALUE_COLOUR, y,
                        170, 1);
                    print_decimal_at(baselist[base].stores[material_ids[k]],
                            VALUE_COLOUR, y, 245, 1);
                    if (material_amounts[k]
                            > baselist[base].stores[material_ids[k]]) {
                        enough = 0;
                    }
                    y += 10;
                } else {
                    material_ids[k] = NO_ITEM;
                    material_amounts[k] = 0;
                }
            }
        } else {
            for (n = 0; n < NEEDS; n++) {
                material_ids[n] = 0;
                material_amounts[n] = 0;
            }
        }
        draw_button((top + height) - 25, left + 16, 16, width / 2 - 24,
                colour, game_text[50]);
        if (enough != 0 && product_table[item].unit_cost < funds) {
            draw_button((top + height) - 25, left + width / 2 + 8, 16,
                    width / 2 - 24, colour, game_text[107]);
        }
        copy_to_screen(1);
        while (choice == 0) {
            choice = poll_button_click();
        }
        box_count = 0;
        if (choice == 2) {
            result = 1;
        }
    }
    return result;
}
