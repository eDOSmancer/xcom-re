#include "game.h"

#define COLOUR_LABEL 0xf0
#define COLOUR_VALUE 0xf5
#define COLOUR_TITLE 0x20
#define SCREEN_WIDTH 320
#define NO_KIND 0xff /* marks an empty link to another kind */

/*
 * @00045ed0: the sheet of one kind (an item of the equipment list): title,
 * its picture, a table of percentages in three rows, the kind that it is
 * made from and, below, a free text. The kinds that are linked to it (up to
 * three, by the bytes at +0x1a, +0x1b and +0x1c of the record) are drawn the
 * same way: name, number and picture, 0x31 rows apart.
 *
 * INFERRED: row, x and target before each picture, and number for the second
 * and third linked kind; the compiled code only shows that such values exist.
 */
void draw_kind_sheet(struct request *sheet)
{
    struct kind_info *other;
    char *title;
    short row;
    struct kind_info *info;
    char *target;
    short value_colour;
    short y;
    short x;
    short small;
    short colour;
    short number;

    colour = COLOUR_LABEL;
    value_colour = COLOUR_VALUE;
    info = &kind_table[sheet->kind];

    load_background_picture(8);
    copy_picture_to_buffer(picture_buffer);
    small = settings.language != 0;
    if (settings.language == 0) {
        text_wrap_width = 0x96;
    } else {
        text_wrap_width = 0xa0;
    }
    draw_text(lookup_graphic(sheet->kind + 15), colour, 0x18, 5, small);
    row = 4;
    x = 0x9e;
    target = shadow_screen + (row + (3 - info->span_y) * 8) * SCREEN_WIDTH
        + x + (2 - info->span_x) * 8;
    draw_indexed_sprite(target, info->sprite, bigobs_pictures, bigobs_table);
    if (info->is_weapon != 0) {
        draw_text(game_text[437], colour, 0x43, 8, 1);
        draw_text(game_text[438], colour, 0x43, 0x50, 1);
        draw_text(game_text[439], colour, 0x43, 0x98, 1);
        text_centre_x = 0xee;
        draw_text(game_text[440], colour, 7, 0, 1);
        text_centre_x = 0x128;
        draw_text(game_text[441], colour, 7, 0, 1);
        y = 0x52;
        if (info->auto_accuracy != 0) {
            draw_text(game_text[442], colour, y, 8, small);
            print_decimal_at(info->auto_accuracy, value_colour, y, 0x58, 0);
            draw_big_char('%', value_colour, text_x);
            print_decimal_at(info->auto_cost, value_colour, y, 0x90, 0);
            draw_big_char('%', value_colour, text_x);
            y = 0x65;
        }
        if (info->snap_accuracy != 0) {
            draw_text(game_text[443], colour, y, 8, small);
            print_decimal_at(info->snap_accuracy, value_colour, y, 0x58, 0);
            draw_big_char('%', value_colour, text_x);
            print_decimal_at(info->snap_cost, value_colour, y, 0x90, 0);
            draw_big_char('%', value_colour, text_x);
            y += 0x13;
        }
        if (info->aimed_accuracy != 0) {
            draw_text(game_text[444], colour, y, 8, small);
            print_decimal_at(info->aimed_accuracy, value_colour, y, 0x58, 0);
            draw_big_char('%', value_colour, text_x);
            print_decimal_at(info->aimed_cost, value_colour, y, 0x90, 0);
            draw_big_char('%', value_colour, text_x);
        }
    }
    y = 0x10;
    if (info->damage != 0) {
        text_centre_x = 0xee;
        draw_text(game_text[427 + info->damage_type], colour, y + 8, 0xc8, 1);
        title = format_decimal(info->damage);
        text_centre_x = 0xee;
        draw_text(title, COLOUR_TITLE, y + 0x18, 0xc8, 0);
    } else if (info->is_weapon != 0) {
        if (info->ammo_1 != NO_KIND) {
            other = &kind_table[info->ammo_1];
            text_centre_x = 0xee;
            draw_text(game_text[427 + other->damage_type], colour, y + 8,
                0xc8, 1);
            title = format_decimal(other->damage);
            text_centre_x = 0xee;
            draw_text(title, COLOUR_TITLE, y + 0x18, 0xc8, 0);
            row = y + 1;
            x = 0x11b;
            target = shadow_screen
                + (row + (3 - other->span_y) * 8) * SCREEN_WIDTH + x
                + (2 - other->span_x) * 8;
            draw_indexed_sprite(target, other->sprite, bigobs_pictures,
                bigobs_table);
            y = 0x41;
        }
        if (info->ammo_2 != NO_KIND) {
            other = &kind_table[info->ammo_2];
            text_centre_x = 0xee;
            draw_text(game_text[427 + other->damage_type], colour, y + 8,
                0xc8, 1);
            number = other->damage;
            title = format_decimal(number);
            text_centre_x = 0xee;
            draw_text(title, COLOUR_TITLE, y + 0x18, 0xc8, 0);
            row = y + 1;
            x = 0x11b;
            target = shadow_screen
                + (row + (3 - other->span_y) * 8) * SCREEN_WIDTH + x
                + (2 - other->span_x) * 8;
            draw_indexed_sprite(target, other->sprite, bigobs_pictures,
                bigobs_table);
            y += 0x31;
        }
        if (info->ammo_3 != NO_KIND) {
            other = &kind_table[info->ammo_3];
            text_centre_x = 0xee;
            draw_text(game_text[427 + other->damage_type], colour, y + 8,
                0xc8, 1);
            number = other->damage;
            title = format_decimal(number);
            text_centre_x = 0xee;
            draw_text(title, COLOUR_TITLE, y + 0x18, 0xc8, 0);
            row = y + 1;
            x = 0x11b;
            target = shadow_screen
                + (row + (3 - other->span_y) * 8) * SCREEN_WIDTH + x
                + (2 - other->span_x) * 8;
            draw_indexed_sprite(target, other->sprite, bigobs_pictures,
                bigobs_table);
        }
    }
    if (sheet->text != 0) {
        if (info->is_weapon != 0) {
            text_wrap_width = 0xb4;
            if (info->ammo_3 == NO_KIND) {
                text_wrap_width = 300;
            }
            y = 0x8a;
        } else {
            text_wrap_width = 300;
            y = 0x43;
        }
        draw_text(game_text[(unsigned short)sheet->text], colour, y, 8, 1);
    }
}
