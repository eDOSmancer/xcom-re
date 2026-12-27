#include "game.h"

/*
 * @00030090: draws the screen of one panel: the tiles of the fixed list
 * panel_entries and of the list of the panel, then its labels, a caption
 * and the flagged slot sprites, and finally unpacks the picture to the
 * screen. Lists have 4 bytes per entry (tile x, tile y, unused, kind) and
 * end with 0xff.
 */
void draw_panel(short index)
{
    unsigned char *entry;
    unsigned char *table;
    unsigned char x;
    unsigned char y;
    unsigned char kind;

    table = slot_rows[index];
    for (entry = panel_entries; *entry != 0xff; entry++) {
        x = *entry++;
        y = *entry++;
        entry++;
        kind = *entry;
        mark_tile_edges(x, y, kind);
    }

    for (entry = table; *entry != 0xff; entry++) {
        x = *entry++;
        y = *entry++;
        entry++;
        kind = *entry;
        mark_tile_edges(x, y, kind);
    }

    draw_label_records(panel_label_records[index]);
    draw_text(game_text[27], 0x40, 0x8f, 0, 1);
    draw_flagged_slot_sprites(table);
    unpack_picture(man_picture, screen);
}
