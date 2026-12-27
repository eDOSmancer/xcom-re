#include "game.h"

/*
 * @0002fac0: the screen of the four links (interdata): draws each link,
 * counts down its timers and lets the unit go when they run out, until
 * link_screen_on is cleared.
 */
void run_link_screen(void)
{
    struct unit_rec *unit = NULL;
    char *dst = NULL;
    struct link_rec *link;
    short c;
    short k;
    short b;
    short slot;
    short shown;
    short j;
    short a;

    links_waiting = 0;
    link_count = 0;
    link_screen_on = 1;
    link = interdata;
    for (a = 0; a < 4; a++, link++) {
        if (link->flag == 0) {
            if (link->is_expanded == 1) {
                links_waiting++;
            }
            link_count++;
        }
    }
    link_frame = 0;
    blink_tick = 0;
    blink_phase = 0;
    do {
        shown = 0;
        link_frame++;
        link_index = 0;
        link = interdata;
        if (link_frame > 3) {
            link_frame = 0;
        }
        for (b = 0; b < 4; b++, link++) {
            if (link->flag == 0 && link->is_expanded == 1) {
                link->p86->bit_5 = 0;
            }
        }
        link = interdata;
        for (c = 0; c < 4; c++, link++) {
            if (link->flag == 0) {
                if (link->is_expanded == 0) {
                    dst = shadow_screen + 0x504 + 0x1e00 * c;
                    draw_indexed_sprite(dst, link->craft_kind, inticon_data,
                                        inticon_table);
                    print_decimal(link->field_04, 0x52, dst + 0x791, 1);
                } else {
                    draw_link_window(link, shown);
                    update_link(link);
                }
                shown++;
            }
        }
        link = interdata;
        for (j = 0; j < 4; j++, link++) {
            if (link->flag != 0) {
                continue;
            }
            if (link->anim_frame != 0 && --link->anim_frame == 0) {
                slot = link->craft_slot;
                link_screen_on = 0;
                link->flag = 1;
                link->p76->link = -1;
                if (location[slot].kind == 1
                    && link->p86->damage < link->p8a->damage_capacity) {
                    if (draw_world_and_no_pick(location[slot].longitude,
                                               location[slot].latitude)) {
                        location[slot].kind = 0;
                        link->p86->kind = -1;
                        for (k = 0; k < 50; k++) {
                            if (location[k].kind == 2) {
                                unit = &craftlist[location[k].unit];
                                if (unit->active == 1 && unit->slot == slot) {
                                    unit->speed =
                                        unit_kind_table[unit->kind].max_speed;
                                    location[k].is_detached = 1;
                                    unit->slot = unit->base_slot;
                                }
                            }
                        }
                    } else {
                        location[slot].kind = 5;
                        location[slot].travel_time = 24 + random_upto(72);
                        location[slot].is_detached = 0;
                        link->p86->altitude = 0;
                        link->p86->speed = 0;
                    }
                }
                advance_mission(link->p86, link->p76);
            }
            if (link->field_6e != 0 && (link->field_6e -= 1) == 0
                && link->anim_frame == 0) {
                link->flag = 1;
                link->p76->link = -1;
                link_screen_on = 0;
            }
        }
        click_links();
        if (links_waiting != 0) {
            pick_y = click_y;
            pick_x = click_x;
            left_clicks_taken = take_counter(1);
            right_clicks_taken = take_counter(2);
            wait_retraces(2);
            rotate_palette();
            copy_to_screen(1);
        }
        if (links_waiting == 0) {
            link_screen_on = 0;
        }
        if (++blink_tick == 6) {
            blink_tick = 0;
            blink_phase = 1 - blink_phase;
        }
    } while (link_screen_on != 0);
    if (link_count == 0) {
        restore_strip_position();
    }
}
