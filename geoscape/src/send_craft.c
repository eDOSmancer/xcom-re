#include <string.h>
#include "game.h"

#define COLOUR_BUTTON 0xf0
#define COLOUR_SHADE 0x86
#define COLOUR_NUMBER 0x8b
#define CENTRE_X 0x80
#define SLOT_COUNT 50
#define SOLDIER_COUNT 250
#define KIND_DESTINATION 7 /* a slot that is the target of an order */

/*
 * @0003b080: a click on the map while the craft of slot_index waits for a
 * target. A click on a slot of kind 1, 4, 5, 6 or 8 asks with the name of the
 * slot and sends the craft there; a click on a free point asks and makes a
 * destination slot of kind 7 for it. A destination that the craft had before
 * is freed. A click in the box at the top clears pending_action. A click in
 * the box beside it, for a craft of kind 2 that has no link but soldiers or
 * something in its byte list, asks and calls start_single_slot_battle. The
 * numbers in the calls are pictures, palettes and positions on the screen.
 */
void send_craft(void)
{
    struct unit_rec *craft;
    unsigned char kind;
    char text[36];
    unsigned char i;
    struct soldier_rec *soldier;
    short k;
    unsigned char colour;
    short shade;
    short found;
    int n;
    unsigned char click;

    craft = &craftlist[location[slot_index].unit];
    click = 0;
    if (left_clicks_taken == 0) {
        return;
    }
    if (pick_x < 0x101 && pick_y > 0x1c) {
        pick_slot_at(pick_x, pick_y);
        if (picked_x == -1) {
            return;
        }
        if (picked_slot != -1) {
            kind = location[picked_slot].kind;
            colour = COLOUR_BUTTON;
            if (kind != 1 && kind != 4 && kind != 5 && kind != 6
                && kind != 8) {
                return;
            }
            strcpy(text, game_text[274]);
            load_background_picture(12);
            load_palette_set(5);
            draw_box(0x40, 0x10, 0x48, 0xe0, colour);
            build_slot_label(picked_slot);
            strcat(text, slot_label);
            text_centre_x = CENTRE_X;
            if (settings.language == 0) {
                draw_text(text, colour, 0x50, 0, 0);
            } else {
                draw_text(text, colour, 0x50, 0, 1);
            }
            draw_button(0x68, 0x44, 0xc, 0x32, COLOUR_SHADE, game_text[77]);
            draw_button(0x68, 0x8a, 0xc, 0x32, COLOUR_SHADE, game_text[50]);
            copy_to_screen(1);
            wait_for_flag();
            while (click == 0) {
                click = poll_button_click();
            }
            wait_for_flag();
            if (click != 1) {
                return;
            }
            if (craft->active == 1 || craft->active == 3) {
                n = craft->slot;
                if (location[n].kind == KIND_DESTINATION) {
                    location[n].kind = 0;
                }
            }
            craft->work_state = 1;
            location[slot_index].is_detached = 1;
            if (craft->is_at_base) {
                location[slot_index].travel_time = 60;
                slots_at_work++;
                slots_flying++;
                location[slot_index].is_detached = 1;
                location[slot_index].move_remainder = 0;
                craft->is_at_base = 0;
            }
            if (craft->link != -1) {
                interdata[craft->link].flag = 1;
                craft->link = -1;
            }
            craft->slot = picked_slot;
            craft->altitude = 3;
            craft->active = 1;
            location[picked_slot].bit_2 = 1;
            craft->speed = unit_kind_table[craft->kind].max_speed;
            pending_action = 0;
        } else {
            load_background_picture(12);
            load_palette_set(7);
            draw_box(0x40, 0x10, 0x48, 0xe0, COLOUR_BUTTON);
            text_centre_x = CENTRE_X;
            draw_text(game_text[278], COLOUR_BUTTON, 0x50, 0, 0);
            draw_button(0x68, 0x44, 0xc, 0x32, COLOUR_SHADE, game_text[77]);
            draw_button(0x68, 0x8a, 0xc, 0x32, COLOUR_SHADE, game_text[50]);
            copy_to_screen(1);
            wait_for_flag();
            do {
                click = poll_button_click();
            } while (click == 0);
            init_counters();
            if (click != 1) {
                return;
            }
            if (craft->active == 1 || craft->active == 3) {
                n = craft->slot;
                if (location[n].kind == KIND_DESTINATION) {
                    location[n].kind = 0;
                }
            }
            craft->work_state = 1;
            location[slot_index].is_detached = 1;
            craft = &craftlist[location[slot_index].unit];
            for (i = 0; i < SLOT_COUNT; i++) {
                if (location[i].kind == 0) {
                    craft->slot = i;
                    location[i].longitude = picked_x;
                    location[i].latitude = picked_y;
                    location[i].is_hidden = 0;
                    location[i].is_detached = 0;
                    location[i].kind = KIND_DESTINATION;
                    location[i].value = next_location_value;
                    next_location_value++;
                    break;
                }
            }
            if (i != SLOT_COUNT) {
                if (craft->is_at_base) {
                    location[slot_index].is_detached = 1;
                    slots_at_work++;
                    slots_flying++;
                    location[slot_index].travel_time = 60;
                    location[slot_index].move_remainder = 0;
                    craft->is_at_base = 0;
                }
    craft->altitude = 3;
                craft->active = 1;
                craft->speed = unit_kind_table[craft->kind].max_speed;
            }
            pending_action = 0;
        }
        return;
    }
    if (pick_x >= 0x6e && pick_x < 0xb4 && pick_y >= 8 && pick_y < 0x14) {
        pending_action = 0;
    }
    if (DAT_000627d6 & 1) {
        if (craft->kind == 2 && craft->link == -1) {
            found = 0;
            for (k = 0; k < SOLDIER_COUNT; k++) {
                soldier = &soldierlist[k];
                if (soldier->rank != -1 && soldier->craft == slot_index) {
                    found = 1;
                    break;
                }
            }
            for (k = 0; k < 5; k++) {
                if (craft->carried_items[k] != 0) {
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                return;
            }
            if (pick_x >= 0xb4 && pick_x < 0xfa && pick_y >= 8
                && pick_y < 0x14) {
                shade = COLOUR_SHADE;
                load_background_picture(12);
                load_palette_set(6);
                draw_box(0x14, 0x20, 0xa0, 0x100, shade);
                text_centre_x = 0xa0;
                text_wrap_width = 0xf0;
                text_centre_y = 0x5a;
                draw_text(game_text[279], COLOUR_NUMBER, 0x40, 0x50, 0);
                draw_button(0x94, 0x3c, 0x12, 0x50, shade, game_text[280]);
                draw_button(0x94, 0xb4, 0x12, 0x50, shade, game_text[281]);
                copy_to_screen(1);
                wait_for_flag();
                do {
                    k = poll_button_click();
                } while (k == 0);
                if (k == 1) {
                    start_single_slot_battle(slot_index);
                }
            }
        }
    }
}
