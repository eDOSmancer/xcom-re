#include <stdlib.h>
#include "game.h"

#define QUARTER 720          /* a quarter turn, in table entries */
#define HALF_TURN 1440       /* half a turn of longitude */
#define SLOT_COUNT 50        /* slot records looked at */
#define MAX_PICKS 8          /* entries the menu can show */
#define KIND_TOWN 2          /* kind whose unit is skipped when flagged */
#define KIND_SHIP 3
#define KIND_CRAFT 7

/*
 * @00043400: let the player pick a slot of the globe near a point of the
 * screen. The slots near it are collected; one is taken at once, several
 * give a menu of up to MAX_PICKS entries. picked_slot receives the slot,
 * -1 when there is none, picked_x and picked_y the point.
 */
void pick_slot_at(short x, short y)
{
    short scale;
    int v;
    int limit;
    struct point16 pos;
    short i;
    short sel;
    short k;
    short height;
    short count;
    short top;
    struct slot_entry *slot;
    short picks[MAX_PICKS];
    short allowed;
    int dist;

    count = 0;
    slot = location;
    pos = pick_globe_point(x, y);
    scale = globe_radius / 90;
    if (pos.y < 0) {
        v = sine_table[pos.y + QUARTER];
    } else {
        v = cos_table[pos.y];
    }
    picked_slot = -1;
    k = 0;
    limit = v + 1;
    for (; k < SLOT_COUNT; k++, slot++) {
        if (slot->kind != 0 && slot->is_hidden == 0) {
            allowed = 1;
            if (slot->kind == KIND_TOWN
                && craftlist[slot->unit].is_at_base != 0) {
                allowed = 0;
            }
            if (allowed != 0) {
                dist = abs(pos.x - slot->longitude);
                if (dist > HALF_TURN) {
                    dist = LON_UNITS - dist;
                }
                if (dist < 30720 / (limit * scale)) {
                    dist = abs(pos.y - slot->latitude);
                    if (dist < 32 / scale) {
                        if (pending_action == 1) {
                            if (slot->kind != KIND_TOWN
                                && slot->kind != KIND_SHIP
                                && slot->kind != KIND_CRAFT
                                && count < MAX_PICKS) {
                                picks[count++] = k;
                            }
                        } else {
                            if (count < MAX_PICKS) {
                                picks[count++] = k;
                            }
                        }
                    }
                }
            }
        }
    }
    if (count == 1) {
        picked_slot = picks[0];
    } else if (count > 1) {
        top = 100 - count * 10 - 6;
        height = count * 20 + 12;
        load_background_picture(15);
        load_palette_set(8);
        sel = 0;
        animate_box(94, 60, 12, 136, top, 60, height, 136, 20, 134);
        top += 8;
        box_count = 0;
        for (i = 0; i < count; i++) {
            build_slot_label(picks[i]);
            draw_button(top, 70, 16, 116, 134, slot_label);
            top += 20;
        }
        copy_to_screen(1);
        wait_for_flag();
        while (sel == 0) {
            sel = poll_button_click();
        }
        init_counters();
        picked_slot = picks[sel - 1];
    }
    picked_x = pos.x;
    picked_y = pos.y;
}
