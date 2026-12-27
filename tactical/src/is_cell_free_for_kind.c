#include "game.h"

/*
 * @00030ad0: tell whether an item of this kind fits at a cell of the list.
 * The cells it would cover (span_y by span_x, 16 apart) are compared with
 * those of every shown key slot in the same group (list entry byte 2) whose
 * "has an entry" state equals placed. Returns 1 when no cell is shared, else
 * 0; for groups 2 and 3 the slot in the way is left in blocking_slot (its
 * number) and slot_kind (its kind).
 */
short is_cell_free_for_kind(short kind, short cell, unsigned char *list,
                            short placed)
{
    short held;
    unsigned char *place;
    short y0;
    short z0;
    short w;
    short sz;
    short h;
    short sy;
    short sx;
    short c;
    short d;
    short sw;
    short sh;
    struct key_slot *slot;
    short b;
    short a;
    short x;
    short s;
    short y;
    short x0;

    place = &list[cell * 4];
    x0 = list[cell * 4] * 8;
    y0 = place[1] * 16;
    z0 = place[2];
    w = item_kinds[kind].span_y;
    h = item_kinds[kind].span_x;
    blocking_slot = -1;
    slot = key_slots;
    for (s = 0; s < 170; s++, slot++) {
        if (slot->is_shown != 0 && slot->kind != -1) {
            if (slot->entry_index != -1) {
                held = 1;
            } else {
                held = 0;
            }
            if (placed == held) {
                sz = list[slot->hand * 4 + 2];
                if (sz == z0) {
                    sx = list[slot->hand * 4] * 8;
                    sy = list[slot->hand * 4 + 1] * 16;
                    sw = item_kinds[slot->kind].span_y;
                    sh = item_kinds[slot->kind].span_x;
                    for (a = 0; a < w; a++) {
                        for (b = 0; b < h; b++) {
                            x = a * 16 + x0;
                            y = b * 16 + y0;
                            for (c = 0; c < sw; c++) {
                                for (d = 0; d < sh; d++) {
                                    if (x == sx + c * 16 && y == sy + d * 16) {
                                        if (sz == 2 || sz == 3) {
                                            blocking_slot = s;
                                            slot_kind = slot->kind;
                                        }
                                        return 0;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}
