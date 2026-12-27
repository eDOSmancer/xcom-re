#include <string.h>
#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

#define LINE_BYTES 320
#define BAND_MAX_LENGTH 150   /* the longest band; longer lengths are cut */
#define ROW_STEP (10 * LINE_BYTES)  /* ten lines from one stat to the next */
#define BAR_INDENT 20               /* the bar starts right of the number */
#define NUMBER_COLOUR 0x90
#define LABEL_COLOUR 0x30
#define LABEL_X 8
#define BODY_PARTS 6
#define FIRST_LINE 31         /* line of the first stat */
#define NUMBER_LEFT 150
#define NAME_COLOUR 0x40
#define NAME_LINE 4
#define NAME_X 0x52
#define RANK_TEXT 177         /* game_text of the lowest of the six ranks */
#define SCREEN_CENTRE 160

/*
 * @0001f640: fill three lines of the screen, starting at line 2, with colour
 * for length columns from the left edge. The length is cut to BAND_MAX_LENGTH.
 */
void fill_band_rows(unsigned char *screen, unsigned char length,
                    unsigned char colour)
{
    unsigned char i;

    screen += 2 * LINE_BYTES;
    if (length > BAND_MAX_LENGTH) {
        length = BAND_MAX_LENGTH;
    }
    i = 0;
    while (i < length) {
        /* the pointer steps on first, so the lines below are reached with
           offsets one short of a full line */
        *screen++ = colour;
        screen[LINE_BYTES - 1] = colour;
        screen[2 * LINE_BYTES - 1] = colour;
        i++;
    }
}


/*
 * @0001f670: draws the page with all stats of the unit of an entry: the name,
 * with the rank before it for a soldier in the English version, the labels,
 * and for each stat its number, a frame as long as its highest value and a
 * band as long as its value. Accuracy is scaled by the health that is left.
 * psi_strength and psi_skill are the psionic strength and skill; both rows are
 * left out for a unit without the skill.
 *
 * Inferred from the registers of the bands: the variable part_wounds, and
 * that dst is set to screen before the offset is added.
 */
void draw_stat_page(struct entry14 *entry)
{
    unsigned char part_wounds;
    char text[70];
    struct battle_unit *unit;
    short n;
    short i;
    unsigned char *dst;
    short wounds;

    wounds = 0;
    unit = entry->source;
    clear_screen(1);
    unpack_picture(unibord_pck, screen);
    for (i = 0; i < BODY_PARTS; i++) {
        part_wounds = unit->wounds[i];
        wounds += part_wounds;
    }
    text_centre_x = SCREEN_CENTRE;
    if (entry->side == 0 && !entry->bit_6 && !entry->in_group
            && language == 0) {
        strcpy(text, game_text[RANK_TEXT + unit->rank]);
        strcat(text, " ");
        strcat(text, unit->name + 1);
        draw_text(text, NAME_COLOUR, NAME_LINE, NAME_X, 0);
    } else {
        draw_text(unit->name + 1, NAME_COLOUR, NAME_LINE, NAME_X, 0);
    }
    draw_text(game_text[1], LABEL_COLOUR, 31, LABEL_X, 1);
    draw_text(game_text[2], LABEL_COLOUR, 41, LABEL_X, 1);
    draw_text(game_text[3], LABEL_COLOUR, 51, LABEL_X, 1);
    draw_text(game_text[111], LABEL_COLOUR, 61, LABEL_X, 1);
    draw_text(game_text[112], LABEL_COLOUR, 71, LABEL_X, 1);
    draw_text(game_text[7], LABEL_COLOUR, 81, LABEL_X, 1);
    draw_text(game_text[4], LABEL_COLOUR, 91, LABEL_X, 1);
    draw_text(game_text[5], LABEL_COLOUR, 101, LABEL_X, 1);
    draw_text(game_text[6], LABEL_COLOUR, 111, LABEL_X, 1);
    draw_text(game_text[113], LABEL_COLOUR, 121, LABEL_X, 1);
    if (unit->psi_skill != 0) {
        draw_text(game_text[114], LABEL_COLOUR, 131, LABEL_X, 1);
        draw_text(game_text[115], LABEL_COLOUR, 141, LABEL_X, 1);
    }
    draw_text(game_text[9], LABEL_COLOUR, 151, LABEL_X, 1);
    draw_text(game_text[10], LABEL_COLOUR, 161, LABEL_X, 1);
    draw_text(game_text[11], LABEL_COLOUR, 171, LABEL_X, 1);
    draw_text(game_text[12], LABEL_COLOUR, 181, LABEL_X, 1);
    draw_text(game_text[116], LABEL_COLOUR, 191, LABEL_X, 1);

    dst = screen;
    dst += FIRST_LINE * LINE_BYTES + NUMBER_LEFT;
    draw_number(unit->time_units, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->max_time_units, 0x44);
    fill_band_rows(dst, unit->time_units, 0x40);
    dst += ROW_STEP - BAR_INDENT;
    draw_number(unit->energy, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->max_energy, 0x94);
    fill_band_rows(dst, unit->energy, 0x90);
    dst += ROW_STEP - BAR_INDENT;
    draw_number(unit->health, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->max_health, 0x24);
    fill_band_rows(dst, unit->health, 0x20);
    fill_band_rows(dst, unit->stun, 4);
    dst += ROW_STEP - BAR_INDENT;
    draw_number(wounds, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, wounds, 0x24);
    fill_band_rows(dst, wounds, 0x20);
    dst += ROW_STEP - BAR_INDENT;
    i = (11 - unit->morale_loss_rate) * 10;
    draw_number(i, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, i, 0xc4);
    fill_band_rows(dst, i, 0xc0);
    dst += ROW_STEP - BAR_INDENT;
    draw_number(unit->morale, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, 100, 0xc5);
    fill_band_rows(dst, unit->morale, 0xc1);
    dst += ROW_STEP - BAR_INDENT;
    draw_number(unit->reactions, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->max_reactions, 0x14);
    fill_band_rows(dst, unit->reactions, 0x10);
    n = unit->base_accuracy;
    draw_capped_bar(dst + ROW_STEP, n, 0x84);
    n *= unit->health;
    n /= unit->max_health;
    dst += ROW_STEP - BAR_INDENT;
    draw_number(n, NUMBER_COLOUR, dst, 1);
    fill_band_rows(dst + BAR_INDENT, n, 0x80);
    dst += ROW_STEP;
    n = unit->turn_offset;
    if (entry->in_group) {
        n = 0;
    }
    draw_capped_bar(dst + BAR_INDENT, n, 0x64);
    n *= unit->health;
    n /= unit->max_health;
    draw_number(n, NUMBER_COLOUR, dst, 1);
    fill_band_rows(dst + BAR_INDENT, n, 0x60);
    dst += ROW_STEP;
    draw_number(unit->load_limit, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->load_limit, 0x34);
    fill_band_rows(dst, unit->load_limit, 0x30);
    dst += ROW_STEP - BAR_INDENT;
    if (unit->psi_skill != 0) {
        draw_number(unit->psi_strength, NUMBER_COLOUR, dst, 1);
        dst += BAR_INDENT;
        draw_capped_bar(dst, unit->psi_strength, 0xc4);
        fill_band_rows(dst, unit->psi_strength, 0xc0);
        dst += ROW_STEP - BAR_INDENT;
        draw_number(unit->psi_skill, NUMBER_COLOUR, dst, 1);
        dst += BAR_INDENT;
        draw_capped_bar(dst, unit->psi_skill, 0xc4);
        fill_band_rows(dst, unit->psi_skill, 0xc0);
        dst += ROW_STEP - BAR_INDENT;
    } else {
        dst += 2 * ROW_STEP;
    }
    draw_number(unit->front_armour, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->max_front_armour, 0x54);
    fill_band_rows(dst, unit->front_armour, 0x50);
    dst += ROW_STEP - BAR_INDENT;
    draw_number(unit->left_armour, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->max_left_armour, 0x54);
    fill_band_rows(dst, unit->left_armour, 0x50);
    dst += ROW_STEP - BAR_INDENT;
    draw_number(unit->right_armour, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->max_right_armour, 0x54);
    fill_band_rows(dst, unit->right_armour, 0x50);
    dst += ROW_STEP - BAR_INDENT;
    draw_number(unit->rear_armour, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->max_rear_armour, 0x54);
    fill_band_rows(dst, unit->rear_armour, 0x50);
    dst += ROW_STEP - BAR_INDENT;
    draw_number(unit->under_armour, NUMBER_COLOUR, dst, 1);
    dst += BAR_INDENT;
    draw_capped_bar(dst, unit->max_under_armour, 0x54);
    fill_band_rows(dst, unit->under_armour, 0x50);
    if (right_clicks_taken != 0) {
        redraw_view = 1;
        screen_mode = saved_screen_mode;
    }
}
