#include "game.h"

/*
 * @0003b7c0: draw the panel of the current mode: a box with a top line and
 * a button, a second button for the selected slot when its unit is of
 * kind 2, and a second line in modes 2 and 4. Each draw clears
 * box_count afterwards.
 */
void draw_slot_panel(void)
{
    unsigned char colour = 0xf0;
    unsigned char shade = 0x86;
    struct slot_entry *slot;

    if (pending_action == 1) {
        load_background_picture(1);
        load_palette_set(1);
        draw_box(0, 0, 0x1c, 0x100, colour);
        if (settings.language == 2) {
            draw_text(game_text[282], colour, 6, 0xa, 1);
        } else {
            draw_text(game_text[282], colour, 0xa, 0xa, 1);
        }
        draw_button(8, 0x6e, 0xc, 0x3c, shade, game_text[50]);
        if ((DAT_000627d6 & 1) != 0) {
            slot = location + slot_index;
            if (craftlist[slot->unit].kind == 2) {
                draw_button(8, 0xb4, 0xc, 0x3c, shade, game_text[283]);
            }
        }
        box_count = 0;
    }
    if (pending_action == 2 || pending_action == 4) {
        load_background_picture(1);
        load_palette_set(1);
        draw_box(0, 0, 0x1c, 0x100, colour);
        draw_text(game_text[284], colour, 0xa, 8, 1);
        if (pending_action == 2) {
            draw_button(8, 0xba, 0xc, 0x36, colour, game_text[50]);
        }
        box_count = 0;
    }
}
