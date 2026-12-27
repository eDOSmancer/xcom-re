#include "game.h"

/* The stock of armour kind k of a base is stores[ARMOUR_STOCK + k]. */
#define ARMOUR_STOCK 89

/*
 * @00040c30: armour screen for one soldier: picture 14 and palette set 5,
 * the three armour kinds of the current base with their stock. choice[0] is
 * "none", the other entries are the kinds that are in stock. The soldier's
 * old armour goes back to the stock and the new one is taken from it.
 */
void choose_soldier_armour(short soldier)
{
    short choice[3];
    short key = 0;
    short row;
    short count;
    short colour = 0xd6;
    short y;

    load_background_picture(14);
    load_palette_set(5);
    animate_box(0x5a, 0x80, 0x14, 0x20, 0x28, 0x40, 0x78, 0xc0, 0x14, 0xdb);
    text_centre_x = 0xa0;
    draw_text(game_text[351], (unsigned char)colour, 0x30, 0, 1);
    text_centre_x = 0xa0;
    draw_text(soldierlist[soldier].name, (unsigned char)colour, 0x38, 0,
                 1);
    draw_text(game_text[352], (unsigned char)colour, 0x48, 0x60, 1);
    draw_text(game_text[128], (unsigned char)colour, 0x48, 0xb0, 1);
    count = 0;
    draw_button(0x58, 0x50, 0xe, 0x64, (unsigned char)colour, game_text[309]);
    choice[0] = 0;
    y = 0x68;
    for (row = 0, count = 1; row < 3; row++) {
        if (baselist[shown_base].stores[90 + row] != 0) {
            draw_button(y, 0x50, 0xe, 0x64, (unsigned char)colour,
                         game_text[353 + row]);
            print_decimal_at(baselist[shown_base].stores[90 + row],
                             0xd1, y, 0xd8, 0);
            y += 0x10;
            choice[count] = row + 1;
            count++;
        }
    }
    copy_to_screen(1);
    while (key == 0) {
        key = poll_button_click();
    }

    if (soldierlist[soldier].armour != 0) {
        baselist[shown_base]
            .stores[ARMOUR_STOCK + soldierlist[soldier].armour]++;
    }
    count = choice[key - 1];
    soldierlist[soldier].armour = count;
    if (count != 0) {
        baselist[shown_base].stores[ARMOUR_STOCK + count]--;
    }
}
