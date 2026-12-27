#include "game.h"

/*
 * @00045ad0: draws the stats of one kind: a line of text from the kind's
 * entry, then seven rows of text, each 8 pixels below the one before, every
 * row followed by a value from the entry. The value colour is 0xf5.
 */
void draw_kind_stats(short index)
{
    int stats = index * 7;   /* seven words of stats per kind */
    struct info_entry *row = &up_table[index];
    short text_colour = 0xf0;
    short y = kind_layout[stats + 2];
    short origin = kind_layout[stats + 4];
    short value_colour = kind_layout[stats];
    struct entry_1c *entry = &unit_kind_table[row->value];

    value_colour = 0xf5;
    draw_text(game_text[entry->text_index],
                 (unsigned char)text_colour, 0x18, 5, 0);
    text_wrap_width = kind_layout[stats + 5];
    draw_text(game_text[row->text],
                 (unsigned char)text_colour,
                 (unsigned char)kind_layout[stats + 1],
                 kind_layout[stats + 3], 1);
    draw_text(game_text[414 + 0], (unsigned char)text_colour,
                 (unsigned char)y, origin, 1);
    print_decimal(entry->max_speed, (unsigned char)value_colour, text_x, 1);
    y += 8;
    draw_text(game_text[414 + 1], (unsigned char)text_colour,
                 (unsigned char)y, origin, 1);
    print_decimal(entry->acceleration, (unsigned char)value_colour, text_x,
                  1);
    y += 8;
    draw_text(game_text[414 + 2], (unsigned char)text_colour,
                 (unsigned char)y, origin, 1);
    print_decimal(entry->fuel_capacity, (unsigned char)value_colour, text_x,
                  1);
    y += 8;
    draw_text(game_text[414 + 3], (unsigned char)text_colour,
                 (unsigned char)y, origin, 1);
    print_decimal(entry->weapon_pods, (unsigned char)value_colour, text_x,
                  1);
    y += 8;
    draw_text(game_text[414 + 4], (unsigned char)text_colour,
                 (unsigned char)y, origin, 1);
    print_decimal(entry->damage_capacity, (unsigned char)value_colour, text_x,
                  1);
    y += 8;
    draw_text(game_text[414 + 5], (unsigned char)text_colour,
                 (unsigned char)y, origin, 1);
    print_decimal(entry->cargo_space, (unsigned char)value_colour, text_x, 1);
    y += 8;
    draw_text(game_text[414 + 6], (unsigned char)text_colour,
                 (unsigned char)y, origin, 1);
    print_decimal(entry->hwp_capacity, (unsigned char)value_colour, text_x, 1);
}
