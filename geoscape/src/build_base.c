#include "game.h"

#define BOX_COLOUR 0xf0
#define NUMBER_COLOUR 0x8b
#define NAME_COLOUR 0x86
#define SLOT_BASE 3          /* kind of a slot that holds a base */
#define BASE_COUNT 8
#define GRID 6               /* a base is GRID x GRID cells */
#define CELL_SIZE 32         /* of the grid on the screen, in pixels */
#define GRID_TOP 8
#define ITEM_KINDS 96
#define PRODUCTION_SLOTS 35

/*
 * Returns the number of the first base slot that holds no base, or -1 when all
 * BASE_COUNT slots hold one: the text of src/find_empty_base.c, which comes
 * from the same source file and is expanded in place here.
 */
static short find_empty_base(void)
{
    short found = -1;
    short base;

    for (base = 0; base < BASE_COUNT; base++) {
        if (baselist[base].unused != 0) {
            found = base;
            break;
        }
    }
    return found;
}


/*
 * @0001eb10: a click while the player looks for the place of a new base.
 * A click on the button at the top gives up, one on land shows the region
 * and its price and asks for a confirmation. The first base (`first` is not
 * 0) costs nothing and is placed at once: it uses slot 0 and moves slots 1
 * to 6 to the same place. Every other base gets a free slot and an empty
 * record; the player pays, types a name and picks the cell of the first
 * building. With `first` set, `region` has no value when it is compared
 * with the funds; the result of that comparison does not matter then.
 */
void build_base(short first)
{
    short confirmed;
    short colour;
    short region;
    short button;
    short slot;
    short number;
    short i;
    short j;
    short x;
    short y;
    struct point16 point;
    struct slot_entry *entry;
    struct base_rec *base;

    confirmed = 0;
    colour = NAME_COLOUR;
    if (left_clicks_taken != 0 && pick_x < 0x101) {
        if (pick_y <= 0x1c) {
            if (pick_y >= 8 && pick_y <= 0x14 && pick_x >= 0xa0
                && pick_x <= 0xe6 && first == 0) {
                hide_cursor();
                wait_retraces(2);
                invert_button_box(0);
                wait_retraces(10);
                wait_for_flag();
                invert_button_box(0);
                redraw_cursor();
                wait_retraces(10);
                init_counters();
                pending_action = 0;
            }
            return;
        }
        point = pick_globe_point(pick_x, pick_y);
        if (point.x == -1) {
            return;
        }
        if (draw_world_and_no_pick(point.x, point.y) != 0) {
            return;
        }
        if (first == 0) {
            load_background_picture(1);
            load_palette_set(1);
            draw_box(0x40, 0x10, 0x48, 0xe0, BOX_COLOUR);
            region = find_region(point.x, point.y);
            draw_text(game_text[144], BOX_COLOUR, 0x50, 0x44, 1);
            print_decimal(base_cost[region], NUMBER_COLOUR, text_x, 1);
            draw_text(game_text[145], BOX_COLOUR, 0x5a, 0x44, 1);
            draw_text(game_text[region_text_id[region]], NUMBER_COLOUR, 0x5a,
                -1, 1);
            draw_button(0x68, 0x44, 0xc, 0x32, BOX_COLOUR, game_text[77]);
            draw_button(0x68, 0x8a, 0xc, 0x32, BOX_COLOUR, game_text[50]);
            copy_to_screen(1);
            wait_for_flag();
            do {
                button = poll_button_click();
            } while (button == 0);
            wait_for_flag();
            if (button == 1) {
                if (funds < base_cost[region]) {
                    show_text_screen(6, NUMBER_COLOUR);
                } else {
                    confirmed = 1;
                }
            }
        }
        if (first != 0) {
            location[0].kind = SLOT_BASE;
            location[0].longitude = point.x;
            location[0].latitude = point.y;
            location[0].unit = 0;
            location[0].is_hidden = 0;
            location[0].is_detached = 0;
            base = &baselist[0];
            base->unused = 0;
            for (i = 1; i < 7; i++) {
                location[i].longitude = point.x;
                location[i].latitude = point.y;
            }
            update_base_detection(0);
            i = find_region(point.x, point.y);
            alien_missions[i].part[0].claim_state = 0;
            alien_missions[i].part[0].units_spawned = 0;
            alien_missions[i].part[0].progress = 5;
            alien_missions[i].part[0].claimed_by = 0;
            confirmed = 1;
        } else if (confirmed != 0) {
            slot = find_free_slot();
            if (slot == -1) {
                return;
            }
            entry = &location[slot];
            number = find_empty_base();
            if (number == -1) {
                confirmed = 0;
            } else {
                base = &baselist[number];
                entry->kind = SLOT_BASE;
                entry->longitude = point.x;
                entry->latitude = point.y;
                entry->unit = number;
                entry->is_hidden = 0;
                entry->is_detached = 0;
                base->detection[0] = 0;
                base->detection[1] = 0;
                base->detection[2] = 0;
                base->engineers = 0;
                base->scientists = 0;
                screen_pick = number;
                base->unused = 0;
                for (i = 0; i < GRID; i++) {
                    for (j = 0; j < GRID; j++) {
                        base->module[i][j] = -1;
                        base->days_left[i][j] = -1;
                    }
                }
                for (j = 0; j < ITEM_KINDS; j++) {
                    base->stores[j] = 0;
                }
                for (j = 0; j < ITEM_KINDS; j++) {
                    baseprojects[number].scientists[j] = 0;
                    baseprojects[number].entry[j] = 0;
                }
                for (j = 0; j < PRODUCTION_SLOTS; j++) {
                    baseproduct[number].hours_left[j] = 0;
                    baseproduct[number].engineers[j] = 0;
                    baseproduct[number].ordered[j] = 0;
                    baseproduct[number].made[j] = 0;
                }
            }
        }
        if (confirmed != 0) {
            pending_action = 0;
            if (funds >= base_cost[region] || first != 0) {
                if (first == 0) {
                    funds -= base_cost[region];
                    monthly_purchases[game_month] += base_cost[region];
                }
                load_background_picture(1);
                load_palette_set(1);
                animate_box(0x5a, 0x60, 0x14, 0x20, 0x3c, 0x20, 0x50, 0xc0,
                    0x14, colour);
                text_centre_x = 0x80;
                draw_text(game_text[146], colour, 0x4c, 0, 0);
                read_text_input(base->name, 0x6c, 0x36, 0xf, colour, 0);
                if (first == 0) {
                    clear_screen(1);
                    set_palette_set(2);
                    draw_base_grid(number);
                    draw_text(game_text[147], 0xdb, 0, 10, 1);
                    copy_to_screen(1);
                    wait_for_flag();
                    do {
                        button = mouse_button;
                        x = mouse_x;
                        y = mouse_y;
                    } while (button != 1 || y <= GRID_TOP
                        || x >= GRID * CELL_SIZE);
                    y = (y - GRID_TOP) / CELL_SIZE;
                    x = x / CELL_SIZE;
                    base->module[y][x] = 0;
                    base->days_left[y][x] = 0;
                    run_pick_loop();
                    set_palette_set(1);
                    add_to_cell_totals(entry->longitude, entry->latitude, 0);
                }
            }
        }
    }
}
