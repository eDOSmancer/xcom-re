#include "game.h"

#define LABEL_INK 219 /* colour of the labels */
#define VALUE_INK 209 /* colour of the values */
#define LEADER_WIDTH 150 /* column where the dot leaders end */

/* One line of the info screen: 16 bytes per entry of facility_table. */
struct info_line {
    short text; /* +0x00: index into game_text */
    short value; /* +0x02: printed as value * 1000 */
    unsigned char count; /* +0x04: printed as a number */
    unsigned char amount; /* +0x05: printed as amount * 1000 */
    char unk_06[2];
    short extra; /* +0x08: printed only when not zero */
    unsigned char level; /* +0x0a: printed as a number */
    char unk_0b;
    unsigned long kind; /* +0x0c: its low two bits pick the picture */
};

/* The entry the page is drawn for. */
struct info_ref {
    char unk_00[2];
    short line; /* +0x02: index of the info_line; 16 has its own layout */
    char unk_04[2];
    unsigned short text; /* +0x06: index into game_text, 0 for none */
};

/*
 * @00046630: draws the info page of one entry: the picture, then a row of
 * labels with dot leaders and their values, down the screen. Entry 16 gets
 * its own pictures at other places of the shadow screen.
 * The place of the info_line is worked out in two steps, as in the original:
 * first the offset, then, after the picture is loaded, the address.
 */
void draw_info_page(struct info_ref *ref)
{
    short label_ink;
    int pic;
    short row;
    unsigned char *dst;
    short value_ink;
    struct info_line *line;
    int offset = ref->line * (int)sizeof(struct info_line);

    label_ink = LABEL_INK;
    value_ink = VALUE_INK;
    dst = shadow_screen + 0x28f8;
    load_background_picture(9);
    copy_picture_to_buffer(picture_buffer);
    line = (struct info_line *)((char *)facility_table + offset);
    if (settings.language == 0) {
        text_wrap_width = 0xcf;
    } else {
        text_wrap_width = 0xd9;
    }
    draw_text(game_text[line->text], label_ink, 0x18, 10, 0);
    if (ref->line == 0x10) {
        dst = shadow_screen + 0x14e8;
        draw_indexed_sprite(dst, 9, basebits_pictures, basebits_table);
        dst += 0x20;
        draw_indexed_sprite(dst, 10, basebits_pictures, basebits_table);
        dst += 0x27e0;
        draw_indexed_sprite(dst, 11, basebits_pictures, basebits_table);
        dst += 0x20;
        draw_indexed_sprite(dst, 12, basebits_pictures, basebits_table);
    } else {
        pic = line->kind & 3;
        draw_indexed_sprite(dst, pic + 1, basebits_pictures, basebits_table);
        draw_indexed_sprite(dst, ref->line + 0x11, basebits_pictures,
                            basebits_table);
    }
    row = 40;
    draw_text(game_text[445], label_ink, row, 10, 1);
    dot_leader(label_ink, LEADER_WIDTH, 1);
    print_decimal_at(line->count, value_ink, row, LEADER_WIDTH, 1);
    draw_text(game_text[446], value_ink, 0, -1, 1);
    row = 50;
    draw_text(game_text[447], label_ink, row, 10, 1);
    dot_leader(label_ink, LEADER_WIDTH, 1);
    draw_text(info_currency_sign, value_ink, row, LEADER_WIDTH, 1);
    print_decimal(line->value * 1000, value_ink, text_x, 1);
    row = 60;
    draw_text(game_text[448], label_ink, row, 10, 1);
    dot_leader(label_ink, LEADER_WIDTH, 1);
    draw_text(info_currency_sign, value_ink, row, LEADER_WIDTH, 1);
    print_decimal(line->amount * 1000, value_ink, text_x, 1);
    row = 70;
    if (line->extra != 0) {
        draw_text(game_text[342], label_ink, row, 10, 1);
        dot_leader(label_ink, LEADER_WIDTH, 1);
        print_decimal_at(line->extra, value_ink, row, LEADER_WIDTH, 1);
        row += 10;
        draw_text(game_text[343], label_ink, row, 10, 1);
        dot_leader(label_ink, LEADER_WIDTH, 1);
        print_decimal_at(line->level, value_ink, row, LEADER_WIDTH, 1);
        draw_small_char('%', value_ink, text_x);
    }
    if (ref->text != 0) {
        text_wrap_width = 0x136;
        draw_text(game_text[ref->text], label_ink, 0x68, 10, 1);
    }
}
