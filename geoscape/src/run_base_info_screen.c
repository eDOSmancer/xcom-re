#include "game.h"

#define SLOTS 50
#define SCREEN_LONGS 16000      /* the screen in units of four bytes */
#define GRID 6
#define LARGE_FACILITY 16       /* modules from here on are not counted */
#define SCREEN_WIDTH 320
#define BAR_LEFT 166            /* column of the bars */
#define BAR_STEP (10 * SCREEN_WIDTH)
#define VALUE_LEFT 126          /* column of the numbers */
#define LABEL_COLOUR 214
#define VALUE_COLOUR 209
#define TITLE_COLOUR 242
#define SLOT_BASE 3             /* kind of a slot that holds a base */
#define SHORT_DETECTION 4
#define LONG_DETECTION 5
#define HYPERWAVE 15
#define BASE_FIRST_X 182        /* the row of eight small bases */
#define BASE_LAST_X 310
#define BASE_STEP 16
#define BAND_MAX_LENGTH 150

/*
 * @0001eae0: fill three lines of the screen, starting at line 2, with colour
 * for length columns from the left edge. The length is cut to BAND_MAX_LENGTH.
 */
void fill_band_rows(unsigned char *screen, unsigned char length,
                    unsigned char colour)
{
    unsigned char i;

    screen += 2 * SCREEN_WIDTH;
    if (length > BAND_MAX_LENGTH) {
        length = BAND_MAX_LENGTH;
    }
    i = 0;
    while (i < length) {
        /* the pointer steps on first, so the lines below are reached with
           offsets one short of a full line */
        *screen++ = colour;
        screen[SCREEN_WIDTH - 1] = colour;
        screen[2 * SCREEN_WIDTH - 1] = colour;
        i++;
    }
}


/*
 * @0001d8e0: information screen of base `base`: its name, its people, the
 * used and the whole room of its sections, its defence and its detection
 * systems as numbers and bars, and the buttons for the transfers, the
 * stores and show_base_costs. A click on the name edits it, a click on a small
 * base at the top shows that base. Returns the base that was shown last.
 *
 * Inferred: what the modules 4, 5 and 15 are. Several locals have more than
 * one job, as the registers show: `which` is the slot and then the base
 * clicked on, `i` the long that is copied and then the row, `y` the column
 * of the grid and then the mouse button, `x` the module and then the mouse
 * line, `command` the defence value and then the button.
 */
short run_base_info_screen(short base)
{
    struct base_rec *rec;
    short done;
    short value_ink;
    short i;
    short far_radar;
    short command;
    short label_ink;
    unsigned char *bar;
    short x;
    short y;
    short which;
    struct slot_entry *slot;
    unsigned long *from;
    short j;
    short title_ink;
    unsigned long *to;
    short near_radar;

    done = 0;
    label_ink = LABEL_COLOUR;
    value_ink = VALUE_COLOUR;
    title_ink = TITLE_COLOUR;
    while (done == 0) {
        rec = &baselist[base];
        slot = location;
        for (which = 0; which < SLOTS; which++, slot++) {
            if (slot->kind == SLOT_BASE && slot->unit == base) {
                selected_base = which;
                break;
            }
        }
        base_margin(base);
        base_points(base);
        count_free_hangars(selected_base);
        base_totals(selected_base);
        far_radar = near_radar = command = 0;
        base_score(selected_base);
        cell_score /= 10;
        store_value_sum /= 10;
        from = picture_buffer;
        to = (unsigned long *)shadow_screen;
        load_background_picture(7);
        for (i = 0; i < SCREEN_LONGS; i++) {
            *to++ = *from++;
        }

        bar = shadow_screen;
        draw_text(baselist[base].name, title_ink, 8, 8, 0);
        draw_cell_row(8, BASE_FIRST_X, base);
        draw_text(game_text[129], title_ink, 30, 8, 1);
        draw_text(game_text[130], label_ink, 41, 8, 1);
        draw_text(game_text[131], label_ink, 51, 8, 1);
        draw_text(game_text[132], label_ink, 61, 8, 1);

        bar += 42 * SCREEN_WIDTH + BAR_LEFT;
        print_decimal_at(soldiers_no_craft, value_ink, 41, VALUE_LEFT, 1);
        draw_small_char(':', value_ink, text_x);
        print_decimal(soldiers_total, value_ink, text_x, 1);
        draw_capped_bar(bar, soldiers_total, 0x15);
        fill_band_rows(bar, soldiers_no_craft, 0x10);

        print_decimal_at(rec->engineers - engineers_busy, value_ink, 51,
                         VALUE_LEFT, 1);
        draw_small_char(':', value_ink, text_x);
        print_decimal(engineers_total, value_ink, text_x, 1);
        bar += BAR_STEP;
        draw_capped_bar(bar, engineers_total, 0x15);
        fill_band_rows(bar, rec->engineers - engineers_busy, 0x10);

        print_decimal_at(rec->scientists - scientists_busy, value_ink, 61,
                         VALUE_LEFT, 1);
        draw_small_char(':', value_ink, text_x);
        print_decimal(scientists_total, value_ink, text_x, 1);
        bar += BAR_STEP;
        draw_capped_bar(bar, scientists_total, 0x15);
        fill_band_rows(bar, rec->scientists - scientists_busy, 0x10);

        draw_text(game_text[133], title_ink, 72, 8, 1);
        draw_text(game_text[134], label_ink, 83, 8, 1);
        draw_text(game_text[135], label_ink, 93, 8, 1);
        draw_text(game_text[136], label_ink, 103, 8, 1);
        draw_text(game_text[137], label_ink, 113, 8, 1);
        draw_text(game_text[138], label_ink, 123, 8, 1);

        /* rooms: what is used, ':' and what there is, bar at half scale */
        print_decimal_at(people_total, value_ink, 83, VALUE_LEFT, 1);
        draw_small_char(':', value_ink, text_x);
        print_decimal(quarters_room, value_ink, text_x, 1);
        bar = shadow_screen + 84 * SCREEN_WIDTH + BAR_LEFT;
        draw_capped_bar(bar, quarters_room / 2, 0x35);
        fill_band_rows(bar, people_total / 2, 0x30);

        if (store_value_sum > cell_score) {
            store_value_sum = cell_score;
        }
        print_decimal_at(store_value_sum, value_ink, 93, VALUE_LEFT, 1);
        draw_small_char(':', value_ink, text_x);
        print_decimal(cell_score, value_ink, text_x, 1);
        bar += BAR_STEP;
        draw_capped_bar(bar, cell_score / 2, 0x35);
        fill_band_rows(bar, store_value_sum / 2, 0x30);

        print_decimal_at(scientists_busy, value_ink, 103, VALUE_LEFT, 1);
        draw_small_char(':', value_ink, text_x);
        print_decimal(lab_space, value_ink, text_x, 1);
        bar += BAR_STEP;
        draw_capped_bar(bar, lab_space / 2, 0x35);
        fill_band_rows(bar, scientists_busy / 2, 0x30);

        print_decimal_at(workshop_used, value_ink, 113, VALUE_LEFT, 1);
        draw_small_char(':', value_ink, text_x);
        print_decimal(workshop_space, value_ink, text_x, 1);
        bar += BAR_STEP;
        draw_capped_bar(bar, workshop_space / 2, 0x35);
        fill_band_rows(bar, workshop_used / 2, 0x30);

        print_decimal_at(hangars_taken, value_ink, 123, VALUE_LEFT, 1);
        draw_small_char(':', value_ink, text_x);
        print_decimal(hangars_built, value_ink, text_x, 1);
        bar += BAR_STEP;
        draw_capped_bar(bar, hangars_built * 18, 0x35);
        fill_band_rows(bar, hangars_taken * 18, 0x30);

        /* the finished facilities: `command` sums the value that is shown
           under text 140 */
        for (i = 0; i < GRID; i++) {
            for (y = 0; y < GRID; y++) {
                if (rec->days_left[i][y] == 0) {
                    x = rec->module[i][y];
                    if (x != -1 && x < LARGE_FACILITY) {
                        command += facility_table[x].size;
                        if (x == SHORT_DETECTION) {
                            near_radar++;
                        }
                        if (x == LONG_DETECTION) {
                            far_radar++;
                        }
                        if (x == HYPERWAVE) {
                            far_radar++;
                        }
                    }
                }
            }
        }
        bar = shadow_screen + 139 * SCREEN_WIDTH + BAR_LEFT;
        draw_text(game_text[140], label_ink, 138, 8, 1);
        print_decimal_at(command, value_ink, 138, VALUE_LEFT, 1);
        draw_capped_bar(bar, command / 8, 0x25);
        fill_band_rows(bar, command / 8, 0x20);

        draw_text(game_text[139], label_ink, 153, 8, 1);
        /* German: the number stands ten pixels further right */
        if (settings.language == 1) {
            print_decimal_at(near_radar, value_ink, 153, 136, 1);
        } else {
            print_decimal_at(near_radar, value_ink, 153, VALUE_LEFT, 1);
        }
        bar = shadow_screen + 154 * SCREEN_WIDTH + BAR_LEFT;
        draw_capped_bar(bar, near_radar * 25, 0x85);
        fill_band_rows(bar, near_radar * 25, 0x80);

        draw_text(game_text[934], label_ink, 163, 8, 1);
        if (settings.language == 1) {
            print_decimal_at(far_radar, value_ink, 163, 136, 1);
        } else {
            print_decimal_at(far_radar, value_ink, 163, VALUE_LEFT, 1);
        }
        bar += BAR_STEP;
        draw_capped_bar(bar, far_radar * 25, 0x85);
        fill_band_rows(bar, far_radar * 25, 0x80);

        box_count = 0;
        draw_button(180, 10, 14, 30, 247, game_text[77]);
        draw_button(180, 46, 14, 80, 247, game_text[141]);
        draw_button(180, 132, 14, 80, 247, game_text[935]);
        draw_button(180, 218, 14, 92, 247, game_text[955]);
        wait_for_flag();
        copy_to_screen(1);

        command = 0;
        while (command == 0) {
            command = poll_button_click();
            /* y = mouse button, j = column, x = line */
            y = mouse_button;
            j = mouse_x;
            x = mouse_y;
            if (y != 0) {
                if (j >= BASE_FIRST_X && j < BASE_LAST_X && x >= 8 && x < 24) {
                    which = (j - BASE_FIRST_X) / BASE_STEP;
                    if (which != base && baselist[which].unused == 0) {
                        base = which;
                        shown_base = which;
                        command = 6;    /* no button: draw again */
                        break;
                    }
                }
                if (j < 172 && x < 32) {
                    command = 5;        /* the name */
                    break;
                }
            }
        }
        switch (command) {
        case 1:
            done = 1;
            break;
        case 2:
            run_list_screen(transfer_list_screen, 1, 0);
            break;
        case 3:
            run_list_screen(stores_list_screen, 0, 0);
            break;
        case 4:
            show_base_costs(selected_base);
            break;
        case 5:
            read_text_input(rec->name, 8, 8, 15, TITLE_COLOUR, 0);
            break;
        }
        box_count = 0;
    }
    return base;
}
