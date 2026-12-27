#include "game.h"

/*
 * @000143b0: draw the list of the ten save slots: a number, a row of three
 * texts and the values of each slot with a short text picked by the
 * slot's kind. Rows are 12 pixels apart; a slot whose in_use is 0 stays
 * empty.
 */
void draw_save_list(void)
{
    short y = 0x20;
    short i;
    short kind;

    for (i = 0; i < 10; i++) {
        draw_button(y, 10, 12, 24, 0x86, format_decimal(i + 1));
        y += 2;
        draw_text(game_text[69], 0xf0, 0x18, 0x24, 1);
        draw_text(game_text[789], 0xf0, 0x18, 0xc3, 1);
        draw_text(game_text[790], 0xf0, 0x18, 0xe1, 1);
        if (save_slots[i].in_use != 0) {
            draw_text((char *)&save_slots[i].name, 0x8b, y, 0x24, 1);
            dot_leader(0x8b, 0xc3, 1);
            print_decimal_at(save_slots[i].hours, 0x8b, y, 0xc3, 1);
            draw_text(time_colon, 0x8b, y, -1, 1);
            if (save_slots[i].minutes < 10) {
                print_decimal(0, 0x8b, text_x, 1);
            }
            print_decimal(save_slots[i].minutes, 0x8b, text_x, 1);
            kind = save_slots[i].day;
            print_decimal_at(kind, 0x8b, y, 0xe1, 1);
            if (kind == 1 || kind == 0x15 || kind == 0x1f) {
                draw_text(game_text[171], 0x8b, y, -1, 1);
            } else if (kind == 2 || kind == 0x16) {
                draw_text(game_text[172], 0x8b, y, -1, 1);
            } else if (kind == 3 || kind == 0x17) {
                draw_text(game_text[173], 0x8b, y, -1, 1);
            } else {
                draw_text(game_text[174], 0x8b, y, -1, 1);
            }
            draw_text(game_text[month_text_index[save_slots[i].month]],
                         0x8b, y, 0xff, 1);
            print_decimal_at((unsigned short)save_slots[i].year, 0x8b, y,
                             0x11d, 1);
        }
        y += 12;
    }
}
