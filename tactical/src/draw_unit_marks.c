#include "game.h"

#define SPRITE_X 0x10       /* half the size of a sprite */
#define SPRITE_Y 0x20
#define SET_SIZE 0x24        /* mask numbers of one set, first one unused */
#define MASK_SIZE 9          /* 3 x 3 */
#define MASK_SIDE 3
#define OUTLINE_COLOUR 15
#define SCREEN_WIDTH 320
#define VIEW_WIDTH 317       /* 317 and 141: last place for a 3 x 3 block */
#define VIEW_HEIGHT 141

/*
 * @00040c00: paint the marks of one unit on the screen. Each entry of the
 * ring at overlay_ring whose four keys match the arguments paints two 3x3
 * blocks: an outline (colour 15) where its mask is set, and the mask itself
 * at a second offset. The second block starts 9 bytes before the mask
 * pointer, so when the first block was skipped it reads the previous mask;
 * kept as in the original. When show_unit_marks is set and the unit's kind is
 * not 9, only ring entry 0 is tested, and two pictures are drawn.
 */
void draw_unit_marks(short row, short col, short key3, short key4,
                     short key5, short key6)
{
    short j;
    unsigned char *pixel;
    short y2;
    short i;
    short n;
    signed char *index;
    struct overlay_entry *entry;
    short y;
    short x = 0;
    short head;
    unsigned char *mask;

    head = overlay_head;
    index = &mark_ring_table[mark_set_index * SET_SIZE] + 1;
    if (show_unit_marks != 0 && current_unit->unit_kind != KIND_CELATID) {
        if (overlay_ring[0].key_00 == key6 &&
            overlay_ring[0].key_0c == key4 &&
            overlay_ring[0].key_0a == key3 &&
            overlay_ring[0].key_08 == key5) {
            y = row + overlay_ring[0].row_06 - SPRITE_Y;
            x = col + overlay_ring[0].col_02 - SPRITE_X;
            draw_tile_clipped(x, y, (int)floorob_picture, 0x10);
            y = row + overlay_ring[0].row_04 - SPRITE_Y;
            draw_picture_clipped(x, y, floorob_picture, 0x20);
        }
        return;
    }
    entry = &overlay_ring[head];
    for (n = 0; n < overlay_count; n++, index++) {
        if (entry->key_00 == key6 && *index != -1 &&
            entry->key_0c == key4 && entry->key_0a == key3 &&
            entry->key_08 == key5) {
            y = row + entry->row_06 - 1;
            mask = mark_masks + *index * MASK_SIZE;
            x = col + entry->col_02 - 1;
            pixel = screen + SCREEN_WIDTH * y + x;
            if (y >= 0 && y < VIEW_HEIGHT
                    && x >= 0 && x < VIEW_WIDTH) {
                for (i = 0; i < MASK_SIDE; i++) {
                    for (j = 0; j < MASK_SIDE; j++) {
                        if (*mask != 0) {
                            *pixel = OUTLINE_COLOUR;
                        }
                        pixel++;
                        mask++;
                        x++;
                    }
                    pixel += SCREEN_WIDTH - MASK_SIDE;
                    x -= MASK_SIDE;
                    y++;
                }
            }
            y2 = row + entry->row_04 - 1;
            x = col + entry->col_02 - 1;
            pixel = screen + SCREEN_WIDTH * y2 + x;
            mask -= MASK_SIZE;
            if (y2 >= 0 && y2 < VIEW_HEIGHT
                    && x >= 0 && x < VIEW_WIDTH) {
                for (i = 0; i < MASK_SIDE; i++) {
                    for (j = 0; j < MASK_SIDE; j++) {
                        if (*mask != 0) {
                            *pixel = *mask;
                        }
                        pixel++;
                        mask++;
                        x++;
                    }
                    pixel += SCREEN_WIDTH - MASK_SIDE;
                    x -= MASK_SIDE;
                    y2++;
                }
            }
        }
        if (head == 0) {
            head = overlay_count - 1;
            entry = &overlay_ring[head];
        } else {
            head--;
            entry--;
        }
    }
}
