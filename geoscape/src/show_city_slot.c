#include "game.h"

#define REGIONS 12
#define CITY 3              /* the kind of place that is a city */
#define SPOTS 10
#define NO_SPOT -1
#define FIRST_CITY 0x2d9    /* texts with the names of the cities */
#define LAST_CITY 0x30b
#define SHADE 0x86

/*
 * @00017130: tells the player about slot `slot`, which has just appeared at a
 * city: gives it a serial number and shows the name of the city whose place
 * it has, counted through the regions (1 and 2 have no cities). The first
 * button centres the globe on the slot and slows the time down.
 */
void show_terror_alert(short slot)
{
    short lon;
    short lat;
    short found;
    short choice;
    short shade;
    struct slot_entry *entry;
    short counter;
    short region;
    short spot;

    shade = SHADE;
    choice = 0;
    found = FIRST_CITY;
    counter = FIRST_CITY;
    entry = &location[slot];
    for (region = 0; region < REGIONS; region++) {
        if (region == 1 || region == 2) {
            continue;
        }
        for (spot = 0; spot < SPOTS; spot++) {
            lon = place_spots[region][CITY][spot].lon;
            lat = place_spots[region][CITY][spot].lat;
            if (lon != NO_SPOT) {
                if (lon == entry->longitude && lat == entry->latitude) {
                    found = counter;
                }
                /* inferred: counter++ gives other registers */
                counter = 1 + counter;
            }
        }
    }
    location[slot].value = next_terror_site_id;
    next_terror_site_id++;
    load_background_picture(3);
    load_palette_set(4);
    animate_box(90, 112, 20, 32, 0, 0, 200, 256, 20, shade);
    text_centre_x = 128;
    if (settings.language == 1) {
        draw_text(game_text[933], shade, 56, 0, 1);
    } else {
        draw_text(game_text[933], shade, 56, 0, 0);
    }
    text_centre_x = 128;
    if (found >= FIRST_CITY && found < LAST_CITY + 1) {
        draw_text(game_text[found], shade, 80, 0, 0);
    }
    draw_button(140, 28, 16, 200, shade, game_text[49]);
    draw_button(160, 28, 16, 200, shade, game_text[50]);
    copy_to_screen(1);
    wait_for_flag();
    while (choice == 0) {
        choice = poll_button_click();
    }
    if (choice == 1) {
        set_slot_angles(slot);
        time_scale = 1;
        time_steps_left = 1;
    }
    redraw_needed = 1;
    init_counters();
}
