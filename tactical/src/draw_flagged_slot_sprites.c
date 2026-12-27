#include "game.h"

#define SLOT_COUNT 170     /* slots in key_slots */
#define SCREEN_WIDTH 320
#define SPRITE_WIDTH 32    /* pixels, the width draw_sprite gets */

/*
 * Same as item_grid_address (0x31370): the address on the screen of the
 * cell of an item kind's grid
 * at (x, y); the kind's span_y and span_x move it up and to the left.
 */
static unsigned char *item_grid_address(short x, short y, short kind)
{
    struct battle_item_kind *item;
    int column;

    item = &item_kinds[kind];
    column = x + 8 * (3 - item->span_y);
    return screen + column * 320 + y + 8 * (2 - item->span_x);
}


/*
 * @00030200: draw the sprite of each key slot that is in use and has is_shown
 * set.
 */
void draw_flagged_slot_sprites(unsigned char *table)
{
    short i;
    struct key_slot *slot;
    unsigned char *target;
    unsigned char *rec;
    short kind;
    short row;
    short col;
    char *sprite;

    slot = key_slots;
    for (i = 0; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind != -1 && slot->is_shown != 0) {
            rec = table;
            if (slot->entry_index == -1) {
                rec = panel_entries;
            }
            kind = slot->kind;
            rec += slot->hand * 4;
            row = rec[0] * 8;
            col = rec[1] * 16;
            if (rec[2] == 2 || rec[2] == 3) {
                target = item_grid_address(row, col, kind);
            } else {
                target = screen + row * SCREEN_WIDTH + col;
            }
            sprite = bigobs_pictures + ((unsigned short *)bigobs_table)
                [item_kinds[kind].bigob_index];
            draw_sprite(target, sprite, SPRITE_WIDTH);
        }
    }
}
