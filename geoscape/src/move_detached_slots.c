#include <string.h>
#include "game.h"

#define SLOT_COUNT 50
#define SOLDIER_COUNT 250
#define ITEM_PLACES 5        /* kinds of items that a craft carries */
#define SHADE 0x86           /* colour of a box and its texts */
#define LIGHT 0x8b           /* colour of the names of slots */

/*
 * @00041610: moves every slot that is under way by one step when its time is
 * up. A craft that follows another slot heads for the place of that slot,
 * one with a target point for the point. On arrival the kind of the target
 * decides: follow another craft (1), attack a base (3), ask whether the crew
 * should land and start the battle (4, 5, 6, 8), or show the target (7).
 * A craft on the ground counts as kind 6. Slots of kind 1 without a target
 * get their next leg from advance_unit. The rest of the division by the
 * speed is kept in move_remainder for the next step. Inferred: the names of the
 * locals. x and y keep the target of the slot before when a craft has none.
 */
void move_detached_slots(void)
{
    short i;
    short j;
    short unit;
    short target;
    short x;
    short y;
    short amount;
    short total;
    short kind;
    short craft_kind;
    short has_crew;
    short home;
    short button;
    short choice;
    unsigned char colour;
    char text[32];
    struct step_result step;
    struct slot_entry *entry;
    struct slot_entry *other;
    struct unit_rec *craft;
    struct unit_rec *chased;

    entry = location;
    for (i = 0; i < SLOT_COUNT; i++, entry++) {
        if (entry->is_detached != 0 && entry->kind != 0) {
            entry->travel_time--;
            if (entry->travel_time <= 0) {
                unit = entry->unit;
                craft = &craftlist[unit];
                if (craft->altitude == 0) {
                    amount = 0;
                    craft->altitude = 1;
                    if (craft->mission_part == 1) {
                        amount = 30;
                    }
                    if (craft->mission_part == 2) {
                        amount = 50;
                    }
                    if (craft->mission_part == 5) {
                        amount = 10;
                    }
                    if (amount != 0) {
                        add_to_second_totals(entry->longitude,
                            entry->latitude, amount);
                    }
                }
                if (craft->active == 1) {
                    target = craft->slot;
                    chased = &craftlist[location[target].unit];
                    x = location[target].longitude;
                    y = location[target].latitude;
                    craft->altitude = chased->altitude;
                    if (craft->altitude == 0) {
                        craft->altitude = 1;
                    }
                    craft->speed = unit_kind_table[craft->kind].max_speed;
                } else if (craft->active == 2) {
                    x = craft->longitude;
                    y = craft->latitude;
                }
                step = step_toward(entry->longitude, entry->latitude, x, y);
                entry->longitude = step.lon;
                entry->latitude = step.lat;
                if (step.lon == x && step.lat == y) {
                    if (craft->active == 1) {
                        kind = location[target].kind;
                        if (kind == 1
                            && craftlist[location[target].unit].altitude
                                == 0) {
                            kind = 6;
                        }
                        switch (kind) {
                        case 1:
                            chased = &craftlist[location[target].unit];
                            if (craft->link == -1) {
                                link_unit_to_slot(i, unit, target);
                            } else if (craft->speed < chased->speed) {
                                interdata[craft->link].flag = 1;
                                craft->link = -1;
                            }
                            if (craft->speed > chased->speed) {
                                craft->speed = chased->speed;
                            }
                            break;
                        case 3:
                            if (entry->kind == 1) {
                                if (defend_base(craft->slot, i) != -1) {
                                    if (base_has_available_soldier(craft->slot)
                                        != 0) {
                                        load_base_screen(
                                            location[craft->slot].unit, i);
                                    } else {
                                        button = 0;
                                        load_background_picture(15);
                                        load_palette_set(8);
                                        draw_box(0x14, 0x20, 0xa0, 0x100,
                                            SHADE);
                                        text_centre_x = 0xa0;
                                        text_wrap_width = 0xf0;
                                        text_centre_y = 0x5a;
                                        draw_text(game_text[918], SHADE, 0x40,
                                            0x50, 0);
                                        home = location[craft->slot].unit;
                                        text_centre_x = 0xa0;
                                        if (settings.language == 1) {
                                            strcpy(text, baselist[home].name);
                                            strcat(text, " zerst\x94rt");
                                            draw_text(text, SHADE, 0x70, 0x50,
                                                0);
                                        } else {
                                            draw_text(baselist[home].name,
                                                SHADE, 0x70, 0x50, 0);
                                        }
                                        box_count = 0;
                                        draw_button(0x9a, 0x64, 0x12, 0x78,
                                            SHADE, game_text[77]);
                                        copy_to_screen(1);
                                        wait_for_flag();
                                        while (button == 0) {
                                            button = poll_button_click();
                                        }
                                        remove_base(craft->slot);
                                    }
                                    time_scale = 1;
                                    time_steps_left = 1;
                                }
                                slots_flying--;
                                if (entry->is_hidden != 0) {
                                    hidden_flying--;
                                }
                                entry->kind = 0;
                                craft->kind = -1;
                                for (j = 0, other = location; j < SLOT_COUNT;
                                        j++, other++) {
                                    if (other->kind == 2
                                        && (craftlist[other->unit].active == 1
                                            || craftlist[other->unit].active
                                                == 3)
                                        && craftlist[other->unit].slot == i) {
                                        detach_slot(j);
                                    }
                                }
                            } else {
                                clear_slot_detached(i);
                            }
                            break;
                        case 4:
                        case 5:
                        case 6:
                        case 8:
                            has_crew = 0;
                            if (craft->link != -1) {
                                interdata[craft->link].flag = 1;
                                craft->link = -1;
                            }
                            craft_kind = craft->kind;
                            if (unit_kind_table[craft_kind].cargo_space != 0) {
                                for (j = 0; j < SOLDIER_COUNT; j++) {
                                    if (soldierlist[j].rank != -1
                                        && soldierlist[j].craft == i) {
                                        has_crew = 1;
                                        break;
                                    }
                                }
                                for (j = 0; j < ITEM_PLACES; j++) {
                                    if (craft->carried_items[j] != 0) {
                                        has_crew = 1;
                                        break;
                                    }
                                }
                                if (has_crew != 0) {
                                    load_background_picture(15);
                                    load_palette_set(4);
                                    colour = SHADE;
                                    animate_box(0x5a, 0x70, 0x14, 0x20, 0x14,
                                        0x14, 0xa0, 0xd8, 0x14, SHADE);
                                    text_centre_x = 0x80;
                                    build_slot_label(i);
                                    draw_text(slot_label, LIGHT, 0x28, 0x20,
                                        0);
                                    text_centre_x = 0x80;
                                    choice = 0;
                                    draw_text(game_text[344], SHADE, 0x38, 0,
                                        0);
                                    text_centre_x = 0x80;
                                    build_slot_label(target);
                                    if (kind == 4 && settings.language == 1) {
                                        draw_text(slot_label, LIGHT, 0x58,
                                            0x20, 1);
                                    } else {
                                        draw_text(slot_label, LIGHT, 0x58,
                                            0x20, 0);
                                    }
                                    text_centre_x = 0x80;
                                    draw_text(game_text[345], colour, 0x82,
                                        0x20, 0);
                                    box_count = 0;
                                    draw_button(0x96, 0x28, 0x14, 0x50, colour,
                                        game_text[280]);
                                    draw_button(0x96, 0x88, 0x14, 0x50, colour,
                                        game_text[281]);
                                    copy_to_screen(1);
                                    wait_for_flag();
                                    while (choice == 0) {
                                        choice = poll_button_click();
                                    }
                                    init_counters();
                                    if (choice == 1) {
                                        if (kind == 8) {
                                            start_slot_battle(i, target);
                                        } else if (kind == 4) {
                                            start_random_grid_battle(target,
                                                i);
                                        } else {
                                            start_interception(i, target);
                                        }
                                        craft->is_detached = 1;
                                        time_scale = 1;
                                        time_steps_left = 1;
                                    }
                                    detach_slot(i);
                                }
                            }
                            if (has_crew == 0) {
                                if (kind == 6) {
                                    craft->speed
                                        = unit_kind_table[craft_kind].max_speed
                                            / 2;
                                    craft->altitude = 1;
                                    if (craft->link != -1) {
                                        interdata[craft->link].flag = 1;
                                        craft->link = -1;
                                    }
                                } else {
                                    detach_slot(i);
                                }
                            }
                            break;
                        case 7:
                            show_slot_screen(i);
                            break;
                        }
                    } else if (entry->kind == 1) {
                        advance_unit(i);
                    }
                }
                if (craft->speed != 0 && craft->altitude != 0) {
                    total = step.code + entry->move_remainder;
                    entry->travel_time = total / craft->speed;
                    entry->move_remainder = total % craft->speed;
                }
            }
        }
    }
}
