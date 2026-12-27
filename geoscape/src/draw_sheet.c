#include "game.h"

/*
 * @00046cc0: draws the sheet of a record: a picture, then rows of a label, a
 * dot leader and a value. The values of the first seven rows come from the
 * table of the kind; the kind's line gives the text of rows 8 to 11 and an
 * optional second row. The last row is the text of the record.
 */
void draw_sheet(struct sheet_rec *rec)
{
    short colour = 0xf5;
    unsigned short colour_text = 0xf0;
    short step = 0x2e;
    short origin = 10;
    unsigned short width = 0xb8;
    struct unit_template *values;

    load_background_picture(origin);
    copy_picture_to_buffer(picture_buffer);
    if (rec->kind < 3) {
        values = &unit_templates[24];
    } else {
        values = &unit_templates[32];
    }

    draw_text(game_text[809], colour, step, origin, 1);
    dot_leader(colour, width, 1);
    print_decimal_at(values->time_units, colour, step, width, 1);
    step += 8;
    draw_text(game_text[811], colour, step, origin, 1);
    dot_leader(colour, width, 1);
    print_decimal_at(values->health, colour, step, width, 1);
    step += 8;
    draw_text(game_text[967], colour, step, origin, 1);
    dot_leader(colour, width, 1);
    print_decimal_at(values->front_armour, colour, step, width, 1);
    step += 8;
    draw_text(game_text[968], colour, step, origin, 1);
    dot_leader(colour, width, 1);
    print_decimal_at(values->left_armour, colour, step, width, 1);
    step += 8;
    draw_text(game_text[969], colour, step, origin, 1);
    dot_leader(colour, width, 1);
    print_decimal_at(values->right_armour, colour, step, width, 1);
    step += 8;
    draw_text(game_text[970], colour, step, origin, 1);
    dot_leader(colour, width, 1);
    print_decimal_at(values->rear_armour, colour, step, width, 1);
    step += 8;
    draw_text(game_text[971], colour, step, origin, 1);
    dot_leader(colour, width, 1);
    print_decimal_at(values->under_armour, colour, step, width, 1);
    step += 8;

    draw_text(game_text[458], colour, step, origin, 1);
    dot_leader(colour, width, 1);
    draw_text(game_text[kind_lines[rec->kind].text],
                 colour, step, width, 1);
    step += 8;
    draw_text(game_text[583], colour, step, origin, 1);
    dot_leader(colour, width, 1);
    print_decimal_at(kind_lines[rec->kind].value, colour, step, width, 1);

    step += 8;
    if (kind_lines[rec->kind].text2 != 0) {
        draw_text(game_text[459], colour, step, origin, 1);
        dot_leader(colour, width, 1);
        draw_text(game_text[kind_lines[rec->kind].text2],
                     colour, step, width, 1);
        step += 8;
        draw_text(game_text[972], colour, step, origin, 1);
        dot_leader(colour, width, 1);
        print_decimal_at(kind_lines[rec->kind].value2, colour, step,
                         width, 1);
        step += 8;
    }

    step += 2;
    draw_text(game_text[526 + rec->kind], colour, 0x18, 5, 0);
    text_wrap_width = 300;
    draw_text(game_text[rec->text], colour_text, step, 10, 1);
}
