#include "game.h"

#define SCREEN_WIDTH 320
#define PANEL_START 0xe7ea  /* screen offset of the first bar row */
#define PANEL_STEP 0x500    /* five rows down to the next bar */
#define BAR_MAX 0x65        /* longest bar, in pixels */

/* Fills a bar of `value` pixels (at most BAR_MAX) under the rule at row. */
static void fill_bar(unsigned char *row, unsigned char colour,
                     unsigned char value)
{
    unsigned char k;
    unsigned char count;
    unsigned char *p;

    count = value;
    p = row + SCREEN_WIDTH;
    if (value > BAR_MAX) {
        count = BAR_MAX;
    }
    for (k = 0; k < count; k++) {
        *p++ = colour;
    }
}


/*
 * @0001f250: draw the stat bars of the selected battle unit (current_unit)
 * in the panel, five rows apart: each bar is a rule with a row of colour
 * under it, and its number is written at the right of the bar. The fourth
 * bar is stun, drawn over the health bar and never longer than health.
 */
void draw_unit_bars(void)
{
    short count;
    unsigned char n;
    unsigned char *row = screen + PANEL_START;
    short result;
    unsigned char colour;
    unsigned char *p;
    unsigned char k;

    draw_rule_pair(row, current_unit->max_time_units, 0x47);
    fill_bar(row, 0x40, current_unit->time_units);
    result = current_unit->time_units;
    draw_small_number(result, 0x40, screen + 0xe908);

    row += PANEL_STEP;
    draw_rule_pair(row, current_unit->max_energy, 0x15);
    fill_bar(row, 0x10, current_unit->energy);
    draw_small_number(current_unit->energy, 0x10, screen + 0xe91a);

    row += PANEL_STEP;
    draw_rule_pair(row, current_unit->max_health, 0x25);
    fill_bar(row, 0x20, current_unit->health);
    draw_small_number(current_unit->health, 0x20, screen + 0xf308);

    if (current_unit->stun > current_unit->health) {
        count = current_unit->health;
    } else {
        count = current_unit->stun;
    }
    n = count;
    colour = 0x04;
    p = row + SCREEN_WIDTH;
    if (n > BAR_MAX) {
        n = BAR_MAX;
    }
    for (k = 0; k < n; k++) {
        *p++ = colour;
    }

    row += PANEL_STEP;
    draw_rule_pair(row, 100, 0xc5);
    fill_bar(row, 0xc0, current_unit->morale);
    draw_small_number(current_unit->morale, 0xc0, screen + 0xf31a);

    draw_text(current_unit->name + 1, 0x80, 0xb0, 0x86, 1);
    if (current_unit->unit_kind < KIND_TANK) {
        unpack_rle_rows(screen + 0xddab,
                     smoke_pictures
                     + ((unsigned short *)smoke_table)
                           [current_unit->rank + 20],
                     0x20);
    }
}
