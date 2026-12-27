#include "game.h"

#define ZOOM_STEPS 15        /* the box opens in 15 steps, 16 frames in all */
#define LEDGER_ROWS 16

/*
 * @0003c220: the ledger of the month. A box opens in ZOOM_STEPS steps from
 * the upper right corner to the whole screen, then come a row for each
 * record of diplom_table (its value of this month and, if funding_change is not
 * 0, that one too, both in thousands) and the total, until a click.
 */
void show_ledger(void)
{
    short colour;
    short i;
    short y;
    short top;
    short left;
    int value;
    short width;
    int total;
    short height;
    short clicked;

    colour = 0xf0;
    clicked = 0;
    total = 0;
    i = 0;
    do {
        top = -36 * i / ZOOM_STEPS + 36;
        left = -257 * i / ZOOM_STEPS + 257;
        width = 258 * i / ZOOM_STEPS + 62;
        height = 188 * i / ZOOM_STEPS + 12;
        load_background_picture(13);
        load_palette_set(1);
        draw_box(top, left, height, width, colour);
        copy_to_screen(1);
        i++;
    } while (i <= ZOOM_STEPS);
    draw_text(game_text[639], colour, 8, 32, 0);
    draw_text(game_text[640], colour, 24, 32, 0);
    draw_text(game_text[641], colour, 24, 140, 0);
    draw_text(game_text[642], colour, 24, 200, 0);
    y = 40;
    for (i = 0; i < LEDGER_ROWS; i++) {
        draw_text(game_text[diplom_table[i].name], colour, y, 32, 1);
        dot_leader(colour, 140, 1);
        draw_text(ledger_currency_sign, colour, y, 140, 1);
        value = diplom_table[i].month[game_month];
        value *= 1000;
        total += value;
        print_decimal(value, 139, text_x, 1);
        dot_leader(colour, 240, 1);
        if (diplom_table[i].funding_change != 0) {
            value = diplom_table[i].funding_change;
            value *= 1000;
            if (diplom_table[i].funding_change > 0) {
                draw_text(plus_sign, 139, y, 240, 1);
                print_decimal(value, 139, text_x, 1);
            } else {
                print_decimal_at(value, 139, y, 240, 1);
            }
        } else {
            print_decimal_at(0, colour, y, 240, 1);
        }
        y += 8;
    }
    draw_button(180, 135, 12, 50, colour, game_text[77]);
    draw_text(game_text[161], 134, y, 32, 1);
    dot_leader(134, 140, 1);
    draw_text(ledger_currency_sign, 134, y, 140, 1);
    print_decimal(total, 134, text_x, 1);
    copy_to_screen(1);
    wait_for_flag();
    while (clicked == 0) {
        clicked = poll_button_click();
    }
    init_counters();
}
