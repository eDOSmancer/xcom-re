#include "game.h"

/*
 * @00045d50: draw the row of the entry given by `entry`: its name from
 * game_text, then six labels with three numbers from the record
 * store_items[entry[1] - 5]. The labels are drawn with steps 0x50, 0x60,
 * 0x70 and 0x80 (the 5 is the origin), the others with origin -1 and the
 * literal "%" after the third number.
 */
void draw_stat_row(short *entry)
{
    struct kind_stat_row *row;
    short step;
    short colour;
    short value_colour;

    row = &store_items[entry[1] - 5];
    step = 0x50;
    value_colour = 0xf5;
    colour = 0xf0;
    draw_text(game_text[row->name], colour, 0x18, 5, 0);
    draw_text(game_text[421], colour, step, 5, 0);
    print_decimal(row->field_06, value_colour, text_x, 0);
    step += 0x10;
    draw_text(game_text[422], colour, step, 5, 0);
    print_decimal(row->range, value_colour, text_x, 0);
    draw_text(game_text[423], value_colour, 0, -1, 0);
    step += 0x10;
    draw_text(game_text[424], colour, step, 5, 0);
    print_decimal(row->field_06, value_colour, text_x, 0);
    draw_text("%", value_colour, 0, -1, 0);
    step += 0x10;
    draw_text(game_text[425], colour, step, 5, 0);
    print_decimal(row->reload_time, value_colour, text_x, 0);
    draw_text(game_text[426], value_colour, 0, -1, 0);
}
