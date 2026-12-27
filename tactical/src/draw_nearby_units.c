#include "game.h"

#define ENTRY_COUNT 80
#define SCREEN_WIDTH 320
#define TILE_SIZE 8
#define CENTRE_X 124      /* where the current entry is drawn */
#define CENTRE_Y 92
#define VIEW_RADIUS 10 /* entries up to 9 away in each direction are drawn */

/*
 * @000200e0: draw the screen of nearby units. Clear the screen, unpack the
 * background and print the title. Every entry of entries that has
 * is_active and lies less than VIEW_RADIUS rows and columns from the current
 * entry gets a tile at its place, chosen from its unit's walk_phase / 5 (at
 * most 5) and the shade offset shade_phase. Then the current unit's tile,
 * the foreground picture and the sound call follow, and the shade offset
 * is flipped between 0 and 1.
 */
void draw_nearby_units(void)
{
    struct entry14 *entry = entries;
    short row;
    short col;
    short i;
    char *dst;
    unsigned char tile;

    clear_screen(1);
    unpack_picture(detbord2_pck, screen);
    draw_text(game_text[14], 17, 85, 223, 1);
    for (i = 0; i < ENTRY_COUNT; i++, entry++) {
        row = entry->y - current_entry->y;
        col = entry->x - current_entry->x;
        if (row > -VIEW_RADIUS && row < VIEW_RADIUS
                && col > -VIEW_RADIUS && col < VIEW_RADIUS
                && entry->is_active) {
            dst = screen + (row * TILE_SIZE + CENTRE_Y) * SCREEN_WIDTH;
            dst += CENTRE_X;
            dst += col * TILE_SIZE;
            tile = entry->source->walk_phase / 5;
            if (tile != 0) {
                if (tile > 5) {
                    tile = 5;    /* 5: the last tile for walk_phase */
                }
                draw_tile_masked(dst, tile + shade_phase);
            }
        }
    }
    dst = screen + CENTRE_Y * SCREEN_WIDTH + CENTRE_X;
    draw_tile_masked(dst, current_unit->facing + 7);  /* 7: the arrows */
    unpack_picture(detbord_pck, screen);
    call_with_low_word(5);
    shade_phase = 1 - shade_phase;
    if (right_clicks_taken != 0) {
        redraw_view = 1;
        screen_mode = 1;
    }
}

