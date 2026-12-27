#include "game.h"

#define SLOT_COUNT 50
#define SOLDIER_COUNT 250
#define COUNTRIES 16
#define TITLE_COLOUR 242
#define SUM_COLOUR 209
#define MODULE_KINDS 17
#define GRID 6                       /* a base is 6 x 6 squares */
#define MAX_UPKEEP_MODULE 16


/*
 * @00029020: the monthly costs of base `base`: price, number and sum for two
 * kinds of craft, for soldiers, engineers and scientists, then the upkeep of
 * the finished facilities, the total, and what the countries pay. Waits for
 * a click. Two faults of the original: the loop at the top clears only
 * counts[0], so the other counts have no first value (nobody reads them),
 * and the upkeep is taken from the entry for the row in the base, not from
 * the one for the kind of the facility.
 * Inferred: the names of the locals, which loops share a counter, and which
 * sums have a variable (those of the transports, soldiers and engineers).
 */
void show_base_costs(short base)
{
    short y;
    struct unit_rec *craft;
    short j;
    short fighters;
    short transports;
    short engineers;
    short soldiers;
    int income;
    int cost_soldiers;
    short title_colour;
    short counts[MODULE_KINDS];
    struct base_rec *rec;
    short scientists;
    short left;
    int upkeep;
    short kind;
    short i;
    short text_colour;
    int total;
    int cost_engineers;
    int cost_transports;
    short price_x;
    struct soldier_rec *soldier;
    short cost_x;
    short person;
    short count_x;
    short unit;

    unit = location[base].unit;
    rec = baselist + unit;
    left = 10;
    price_x = 135;
    soldier = soldierlist;
    count_x = 205;
    cost_x = count_x + 45;
    y = 12;
    title_colour = TITLE_COLOUR;
    text_colour = 219;

    for (i = 0; i < MODULE_KINDS; i++) {
        counts[0] = 0;
    }
    scientists = rec->scientists;
    engineers = rec->engineers;

    soldiers = 0;
    for (person = 0; person < SOLDIER_COUNT; person++, soldier++) {
        if (soldier->rank != -1 && soldier->base == base) {
            soldiers++;
        }
    }
    transports = 0;
    fighters = 0;
    for (i = 0; i < SLOT_COUNT; i++) {
        if (location[i].kind == 2) {
            craft = &craftlist[location[i].unit];
            if (craft->base_slot == base) {
                if (craft->kind == 0) {
                    transports++;
                }
                if (craft->kind == 3) {
                    fighters++;
                }
            }
        }
    }

    load_background_picture(13);
    load_palette_set(7);
    draw_box(0, 0, 200, 320, TITLE_COLOUR);
    text_centre_x = 160;
    draw_text(game_text[955], title_colour, y, 0, 0);
    y += 20;
    draw_text(game_text[959], title_colour, y, price_x - 20, 1);
    draw_text(game_text[960], title_colour, y, count_x - 10, 1);
    draw_text(game_text[961], title_colour, y, cost_x, 1);
    y += 16;
    draw_text(game_text[956], title_colour, y, left, 1);

    /* craft: price, number, total */
    y += 8;
    draw_text(game_text[570], text_colour, y, left, 1);
    dot_leader(text_colour, price_x, 1);
    draw_text("$", text_colour, y, price_x, 1);
    print_decimal(500000, text_colour, text_x, 1);
    dot_leader(text_colour, count_x, 1);
    print_decimal_at(transports, text_colour, y, count_x, 1);
    dot_leader(text_colour, cost_x, 1);
    draw_text("$", text_colour, y, cost_x, 1);
    cost_transports = transports * 500000;
    print_decimal(cost_transports, text_colour, text_x, 1);

    y += 8;
    draw_text(game_text[573], text_colour, y, left, 1);
    dot_leader(text_colour, price_x, 1);
    draw_text("$", text_colour, y, price_x, 1);
    print_decimal(600000, text_colour, text_x, 1);
    dot_leader(text_colour, count_x, 1);
    print_decimal_at(fighters, text_colour, y, count_x, 1);
    dot_leader(text_colour, cost_x, 1);
    draw_text("$", text_colour, y, cost_x, 1);
    print_decimal(fighters * 600000, text_colour, text_x, 1);

    total = transports * 500000 + fighters * 600000;

    /* staff */
    y += 16;
    draw_text(game_text[957], title_colour, y, left, 1);
    y += 8;
    draw_text(game_text[130], text_colour, y, left, 1);
    dot_leader(text_colour, price_x, 1);
    draw_text("$", text_colour, y, price_x, 1);
    print_decimal(20000, text_colour, text_x, 1);
    dot_leader(text_colour, count_x, 1);
    print_decimal_at(soldiers, text_colour, y, count_x, 1);
    dot_leader(text_colour, cost_x, 1);
    draw_text("$", text_colour, y, cost_x, 1);
    cost_soldiers = soldiers * 20000;
    print_decimal(cost_soldiers, text_colour, text_x, 1);

    y += 8;
    draw_text(game_text[131], text_colour, y, left, 1);
    dot_leader(text_colour, price_x, 1);
    draw_text("$", text_colour, y, price_x, 1);
    print_decimal(25000, text_colour, text_x, 1);
    dot_leader(text_colour, count_x, 1);
    print_decimal_at(engineers, text_colour, y, count_x, 1);
    dot_leader(text_colour, cost_x, 1);
    draw_text("$", text_colour, y, cost_x, 1);
    cost_engineers = engineers * 25000;
    print_decimal(cost_engineers, text_colour, text_x, 1);

    y += 8;
    draw_text(game_text[132], text_colour, y, left, 1);
    dot_leader(text_colour, price_x, 1);
    draw_text("$", text_colour, y, price_x, 1);
    print_decimal(30000, text_colour, text_x, 1);
    dot_leader(text_colour, count_x, 1);
    print_decimal_at(scientists, text_colour, y, count_x, 1);
    dot_leader(text_colour, cost_x, 1);
    draw_text("$", text_colour, y, cost_x, 1);
    print_decimal(scientists * 30000, text_colour, text_x, 1);

    total += cost_soldiers + cost_engineers + scientists * 30000;

    /* facilities that are built: the upkeep of each */
    y += 16;
    draw_text(game_text[958], title_colour, y, left, 1);
    upkeep = 0;
    for (i = 0; i < GRID; i++) {
        for (j = 0; j < GRID; j++) {
            kind = rec->module[i][j];
            if (kind != -1 && kind <= MAX_UPKEEP_MODULE
                && rec->days_left[i][j] == 0) {
                counts[kind]++;
                upkeep += facility_table[i].upkeep * 1000;
            }
        }
    }
    total += upkeep;
    dot_leader(text_colour, cost_x, 1);
    draw_text("$", text_colour, y, cost_x, 1);
    print_decimal(upkeep, text_colour, text_x, 1);

    y += 16;
    draw_text(game_text[961], SUM_COLOUR, y, count_x, 1);
    dot_leader(SUM_COLOUR, cost_x, 1);
    draw_text("$", SUM_COLOUR, y, cost_x, 1);
    print_decimal(total, SUM_COLOUR, text_x, 1);

    draw_text(game_text[162], text_colour, y, left, 1);
    draw_text("=$", text_colour, y, -1, 1);
    income = 0;
    for (j = 0; j < COUNTRIES; j++) {
        income += diplom_table[j].month[game_month] * 1000;
    }
    print_decimal(income, text_colour, text_x, 1);

    draw_button(170, 10, 20, 300, TITLE_COLOUR, game_text[77]);
    copy_to_screen(1);
    while (poll_button_click() == 0) {
        ;
    }
}
