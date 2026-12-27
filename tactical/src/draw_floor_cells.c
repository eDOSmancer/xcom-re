#include "game.h"

#define ENTRY_COUNT 80
#define SLOT_COUNT 170
/* the floor map is drawn from this offset of the screen, in pixels */
#define MAP_ORIGIN 0x1430
#define MAP_LINES 37
#define MAP_COLUMNS 55

#define TILE_WIDTH 4
#define TILE_ROW_BYTES 1280     /* four lines of 320 pixels */
#define GROUP_TILE 12           /* tiles of a unit of four entries */
#define GROUP_TILE_OTHER 24
#define SLOT_TILE 9
#define MARKER 0x6c1a

/*
 * @00042b90: draws the units and marked objects of one level on the scanner
 * map, after draw_floor_tiles. The tile of a unit depends on its side and,
 * for a unit of four entries, on the part; a marked object lying on the map
 * gets tile 9; each of them blinks with shade_phase. At the end twelve
 * pixels in the middle of the screen are set to the colour
 * 1 + 2 * shade_phase.
 */
void draw_floor_cells(short level)
{
    char *dst;
    unsigned char *p;
    short line;
    struct entry14 *entry;
    short i;
    short col;
    unsigned short tile;
    short offset; /* columns from the centre of the view */
    struct key_slot *slot = NULL;

    entry = entries;
    slot = key_slots;
    for (i = 0; i < ENTRY_COUNT; i++, entry++) {
        if (entry->is_active && entry->level == level && entry->taken_over) {
            if (entry->in_group) {
                if (entry->side == 0) {
                    tile = entry->part + GROUP_TILE + shade_phase * 4;
                } else {
                    tile = entry->part + GROUP_TILE_OTHER + shade_phase * 4;
                }
            } else {
                tile = entry->side * 3 + shade_phase;
            }
            line = entry->y - view_y + 8;
            offset = entry->x - view_x;
            col = offset + 26;
            if (line >= 0 && line < MAP_LINES
                    && col >= 0 && col < MAP_COLUMNS) {
                dst = screen + MAP_ORIGIN;
                dst += line * TILE_ROW_BYTES + col * TILE_WIDTH;
                draw_tile(dst, tile);
            }
        }
    }
    for (i = 0; i < SLOT_COUNT; slot++, i++) {
        if (slot->kind != -1 && slot->cell[2] == level
                && slot->entry_index == -1 && slot->key == -1
                && ((slot->is_marked && active_side == 0)
                || (slot->is_flagged && active_side == 1))) {
            tile = SLOT_TILE + shade_phase;
            line = slot->cell[0] - view_y + 8;
            offset = slot->cell[1] - view_x;
            col = offset + 26;
            if (line >= 0 && line < MAP_LINES
                    && col >= 0 && col < MAP_COLUMNS) {
                dst = screen + MAP_ORIGIN;
                dst += line * TILE_ROW_BYTES + col * TILE_WIDTH;
                draw_tile(dst, tile);
            }
        }
    }

    /* the marker: pairs of pixels on six lines */
    p = screen + MARKER;
    tile = 1 + shade_phase * 2;
    *p = tile;
    p += 0x7;
    *p = tile;
    p += 0x13a;
    *p = tile;
    p += 0x5;
    *p = tile;
    p += 0x13c;
    *p = tile;
    p += 0x3;
    *p = tile;
    p += 0x3bd;
    *p = tile;
    p += 0x3;
    *p = tile;
    p += 0x13c;
    *p = tile;
    p += 0x5;
    *p = tile;
    p += 0x13a;
    *p = tile;
    p += 0x7;
    *p = tile;
}
