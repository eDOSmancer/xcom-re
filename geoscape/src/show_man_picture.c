#include <string.h>
#include "game.h"

/* Reference to an entry: the kind of the entry is at +2. */
struct pic_ref {
    short unk_00;
    short kind;
};

/*
 * @000473c0: draws the picture of an entry. Clears the screen, prints the
 * kind text, loads the picture file of kinds 100 to 102, unpacks it into the
 * shadow screen and prints five text lines with their values, each eight
 * rows below the one before.
 */
void show_man_picture(struct pic_ref *entry)
{
    short colour_a = 0xf0;
    short colour_b = 0xf5;
    short step = 0x46;

    strcpy(data_dir, dir_arg);
    clear_screen(1);
    draw_text(game_text[253 + entry->kind], colour_a, 0x18, 5, 0);
    switch (entry->kind) {
    case 100:
        load_data_file(picture_buffer, man_1m0_file);
        break;
    case 101:
        load_data_file(picture_buffer, man_2_file);
        break;
    case 102:
        load_data_file(picture_buffer, man_3_file);
        break;
    }
    unpack_picture(picture_buffer, shadow_screen);
    draw_text(game_text[967], colour_a, step, 0x96, 1);
    dot_leader(colour_a, 0x113, 1);
    print_decimal_at(armour_sides[entry->kind - 99][0], colour_b, step,
        0x113, 1);
    step += 8;
    draw_text(game_text[968], colour_a, step, 0x96, 1);
    dot_leader(colour_a, 0x113, 1);
    print_decimal_at(armour_sides[entry->kind - 99][1], colour_b, step,
        0x113, 1);
    step += 8;
    draw_text(game_text[969], colour_a, step, 0x96, 1);
    dot_leader(colour_a, 0x113, 1);
    print_decimal_at(armour_sides[entry->kind - 99][2], colour_b, step,
        0x113, 1);
    step += 8;
    draw_text(game_text[970], colour_a, step, 0x96, 1);
    dot_leader(colour_a, 0x113, 1);
    print_decimal_at(armour_sides[entry->kind - 99][3], colour_b, step,
        0x113, 1);
    step += 8;
    draw_text(game_text[971], colour_a, step, 0x96, 1);
    dot_leader(colour_a, 0x113, 1);
    print_decimal_at(armour_sides[entry->kind - 99][4], colour_b, step,
        0x113, 1);
    loaded_picture = -1;
}
