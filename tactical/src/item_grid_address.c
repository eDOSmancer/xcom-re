#include "game.h"

/*
 * @00031370: the address on the screen of the cell of an item kind's grid
 * at (y, x). The spans of the item kind move the cell up and to
 * the left, in steps of 8 pixels (the kind is 0x36 bytes, item_kinds).
 */
unsigned char *item_grid_address(short y, short x, short kind)
{
    struct battle_item_kind *item;
    int row;

    item = &item_kinds[kind];
    row = y + 8 * (3 - item->span_y);
    return screen + row * 320 + x + 8 * (2 - item->span_x);
}
