#include "game.h"

/*
 * @00047120: draw the page of the craft type given by `req`: copy the 52
 * rows of the picture for req->kind to the shadow screen, then the labels
 * and numbers of unit_kind_table[req->kind + 5] with the texts of the entry.
 */
void draw_craft_type_page(struct request *req)
{
    struct entry_1c *entry;
    unsigned long *src;
    unsigned long *dst;
    short id;
    short flag;
    short colour_b;
    short colour_a;
    short row;
    short col;
    int index;              /* the first five entries are not used here */
    int offset;

    colour_b = colour_a = 0x86;
    id = req->kind;
    index = id;
    index += 5;
    entry = &unit_kind_table[index];
    flag = 0;
    if (settings.language == 1) {
        flag = 1;
    }
    load_background_picture(0xb);
    copy_picture_to_buffer(picture_buffer);
    dst = (unsigned long *)(shadow_screen + 0x820);
    offset = id * 8320;     /* 52 rows of 160 bytes for each kind */
    src = (unsigned long *)((unsigned char *)interwin_data + 0x5780 + offset);
    for (row = 0; row < 0x34; row++) {
        for (col = 0; col < 40; col++) {
            *dst++ = *src++;
        }
        dst += 0x28; /* 0xa0 bytes: 40 longs */
    }
    draw_text(game_text[582], colour_a, 0x44, 0xa, flag);
    dot_leader(colour_a, 0xbe, flag);
    print_decimal_at(entry->damage_capacity, colour_b, 0x44, 0xbe, flag);
    draw_text(game_text[583], colour_a, 0x54, 0xa, flag);
    dot_leader(colour_a, 0xbe, flag);
    print_decimal_at(entry->weapon_power, colour_b, 0x54, 0xbe, flag);
    draw_text(game_text[584], colour_a, 0x64, 0xa, flag);
    dot_leader(colour_a, 0xbe, flag);
    print_decimal_at(entry->weapon_range, colour_b, 0x64, 0xbe, flag);
    draw_text(game_text[568], colour_a, 0x74, 0xa, flag);
    dot_leader(colour_a, 0xbe, flag);
    print_decimal_at(entry->max_speed, colour_b, 0x74, 0xbe, flag);
    draw_text(game_text[716], colour_b, 0x44, -1, flag);
    text_wrap_width = 0x9e;
    draw_text(game_text[690 + req->kind], colour_a, 0x18, 5, flag);
    text_wrap_width = 0x12c;
    draw_text(game_text[(unsigned short)req->text], colour_a, 0x8c, 0xa, 1);
}
