#include "game.h"

#define SCREEN_WIDTH 320 /* bytes in one row of the shadow screen */
#define PIECE_CELL 8 /* pixels in one step of the offsets */

/* One piece of a big object; the record has more, unused bytes. */
struct piece_ref {
    char unk_00[20];
    unsigned char sprite; /* +0x14: index of the sprite in bigobs.pck */
    char unk_15[3];
    unsigned char from_right; /* +0x18: column from the right, 2 - value */
    unsigned char from_bottom; /* +0x19: row from the bottom, 3 - value */
};

/*
 * @000465c0: draws one piece of a big object on the shadow screen, at the
 * column x and the row y of the object. The sprite comes from bigobs.pck
 * through the offsets in bigobs.tab (bigobs_pictures, bigobs_table) and is
 * drawn by draw_indexed_sprite.
 */
void draw_big_piece(short y, short x, struct piece_ref *piece)
{
    unsigned char *dst;

    dst = shadow_screen
          + (y + (3 - piece->from_bottom) * PIECE_CELL) * SCREEN_WIDTH
          + x + (2 - piece->from_right) * PIECE_CELL;
    draw_indexed_sprite(dst, piece->sprite, bigobs_pictures, bigobs_table);
}
