#include <string.h>
#include "game.h"

/* Texts of game_text that the screen shows. */
#define TEXT_KIND 387     /* one for each kind of the linked slot */
#define COLOUR_TEXT 0xf0
#define SHADE_BUTTON 0x86

/*
 * @00044a90: the screen of one slot: its background, a box, the name of its
 * kind and the numbers of the slot and of the slot it is linked to. Waits for
 * a button; button 2 sets the angles of the slot and runs unit_action_screen.
 */
void show_slot_screen(short index)
{
    char label[32];
    short kind_index;
    struct unit_rec *unit;
    short choice;
    struct slot_entry *slot;
    short colour;
    struct entry_1c *kind;
    struct slot_entry *other;

    slot = &location[index];
    unit = &craftlist[slot->unit];
    kind = &unit_kind_table[unit->kind];
    other = &location[unit->slot];
    load_background_picture(12);
    colour = COLOUR_TEXT;
    load_palette_set(5);
    draw_box(0x10, 0x10, 0xa8, 0xe0, (unsigned char)colour);
    text_centre_x = 0x80;
    strcpy(label, game_text[kind->text_index]);
    strcat(label, slot_separator);
    strcat(label, format_decimal(slot->value));
    draw_text(label, (unsigned char)colour, 0x30, 0, 0);
    text_centre_x = 0x80;
    draw_text(game_text[396], (unsigned char)colour, 0x40, 0, 0);
    text_centre_x = 0x80;
    draw_text(game_text[397], (unsigned char)colour, 0x50, 0, 0);
    strcpy(label, game_text[TEXT_KIND + other->kind]);
    strcat(label, format_decimal(other->value));
    text_centre_x = 0x80;
    draw_text(label, (unsigned char)colour, 0x60, 0, 0);
    text_centre_x = 0x80;
    draw_text(game_text[398], (unsigned char)colour, 0x78, 0, 0);
    draw_button(0x90, 0x3a, 0xc, 0x8c, SHADE_BUTTON, game_text[77]);
    draw_button(0xa0, 0x3a, 0xc, 0x8c, SHADE_BUTTON,
        game_text[386]);
    location[unit->slot].kind = 0;
    kind_index = unit->kind;
    unit->speed = unit_kind_table[kind_index].max_speed / 2;
    unit->active = 0;
    slot->is_detached = 0;
    copy_to_screen(1);
    wait_for_flag();
    do {
        choice = poll_button_click();
    } while (choice == 0);
    if (choice == 2) {
        set_slot_angles(index);
        unit_action_screen(index);
    }
    init_counters();
}
