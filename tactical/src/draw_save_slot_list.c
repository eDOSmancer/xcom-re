#include "game.h"

#define SLOT_COUNT 10
#define FIRST_ROW 32 /* y of the first slot; the rows are 14 lines apart */
#define COLOUR 1
#define HEADING_Y 24
#define NAME_X 36
#define COUNT_X 195
#define CODE_X 225
#define KIND_X 255
#define FIELD_1C_X 285
#define NEXT_TO_TEXT (-1) /* x of draw_text: go on from the last text */
#define TEXT_SLOT_KIND 96 /* game_text entries chosen by month */

/*
 * @0002c570: the list of the ten save slots. For each row it draws the
 * button with the slot number and the three column headings, and for a
 * slot in use (in_use) its name, a dotted leader, and its numbers: the
 * count hours, minutes as two digits, the code day with the text
 * of its class, the text chosen by month and year.
 */
void draw_save_slot_list(void)
{
    short slot;
    short y = FIRST_ROW;
    short code;

    for (slot = 0; slot < SLOT_COUNT; slot++) {
        draw_button(y, 10, 12, 24, 129, format_decimal(slot + 1));
        y += 2;
        draw_text(game_text[89], COLOUR, HEADING_Y, NAME_X, 1);
        draw_text(game_text[90], COLOUR, HEADING_Y, COUNT_X, 1);
        draw_text(game_text[91], COLOUR, HEADING_Y, CODE_X, 1);
        if (save_slots[slot].in_use != 0) {
            draw_text(save_slots[slot].name, COLOUR, y, NAME_X, 1);
            dot_leader(COLOUR, COUNT_X, 1);
            print_number_at(save_slots[slot].hours, COLOUR, y,
                    COUNT_X, 1);
            draw_text(":", COLOUR, y, NEXT_TO_TEXT, 1);
            if (save_slots[slot].minutes < 10) {
                draw_number(0, COLOUR, text_x, 1);
            }
            draw_number(save_slots[slot].minutes, COLOUR, text_x, 1);
            code = save_slots[slot].day;
            print_number_at(code, COLOUR, y, CODE_X, 1);
            if (code == 1 || code == 21 || code == 31) {
                draw_text(game_text[92], COLOUR, y, NEXT_TO_TEXT, 1);
            } else if (code == 2 || code == 22) {
                draw_text(game_text[93], COLOUR, y, NEXT_TO_TEXT, 1);
            } else if (code == 3 || code == 23) {
                draw_text(game_text[94], COLOUR, y, NEXT_TO_TEXT, 1);
            } else {
                draw_text(game_text[95], COLOUR, y, NEXT_TO_TEXT, 1);
            }
            draw_text(
                    game_text[TEXT_SLOT_KIND + save_slots[slot].month],
                    COLOUR, y, KIND_X, 1);
            print_number_at(save_slots[slot].year, COLOUR, y,
                    FIELD_1C_X, 1);
        }
        y += 12;
    }
}
