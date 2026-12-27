#include "game.h"

#define PROJECT_SLOTS 96 /* entries of project.dat for one base */
#define PRODUCTS 35
#define ARROW 14                 /* size of an arrow button, in pixels */
#define CRAFT_FIRST 200          /* graphic ids from here on are craft */
#define REPEAT_DELAY 35          /* retraces before a held button repeats */
#define MATERIALS 3              /* materials that one project can need */
#define NO_MATERIAL 0xff         /* unused entry of the material list */
#define BUTTON_CANCEL 1          /* results of poll_button_click() here */
#define BUTTON_ACCEPT 2

/*
 * @0001ab80: the scientists of base that no project entry uses: the base's
 * scientists less the byte of each of its PROJECT_SLOTS entries. The result
 * can be below zero.
 */
short free_scientists(short base)
{
    short remaining = baselist[base].scientists;
    short slot;

    for (slot = 0; slot < PROJECT_SLOTS; slot++) {
        remaining -= baseprojects[base].scientists[slot];
    }
    return remaining;
}


/*
 * @00019ce0: list-screen callback of the research screen. Event 1 sets the
 * layout and collects the projects of the base that have scientists, event
 * 2 draws the frame with the scientist counts and two buttons, event 3 draws
 * one project line with how far it has got.
 */
void research_list_screen(unsigned short event, short arg_2)
{
    short free_count;
    short margin;
    short i;
    short assigned;
    struct project_rec *rec;
    int done;
    unsigned char level;
    int total;
    int left;
    short percent;
    char *text;

    switch (event) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 320;
        list_shade = 219;
        list_frame_flag = arg_2;
        list_row_height = 8;
        list_first_row_y = 46;
        list_button_y = 176;
        rec = &baseprojects[shown_base];
        for (i = 0; i < 96; i++) {
            if (rec->entry[i] != 0) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(5);
        load_palette_set(2);
        break;
    case 2:
        assigned = baselist[shown_base].scientists;
        free_count = free_scientists(shown_base);
        margin = base_margin(shown_base);
        assigned -= free_count;
        text_centre_x = 160;
        draw_text(game_text[79], (unsigned char)list_shade,
            window_top + 8, 0, 0);
        draw_text(game_text[80], (unsigned char)list_shade,
            window_top + 24, window_left + 8, 1);
        print_decimal(free_count, 209, text_x, 1);
        draw_text(game_text[81], (unsigned char)list_shade,
            window_top + 24, window_width / 2 + window_left, 1);
        print_decimal(assigned, 209, text_x, 1);
        draw_text(game_text[82], (unsigned char)list_shade,
            window_top + 34, window_left + 8, 1);
        print_decimal(margin, 209, text_x, 1);
        draw_text(game_text[83], (unsigned char)list_shade,
            window_top + 44, window_left + 8, 1);
        draw_text(game_text[84], (unsigned char)list_shade,
            window_top + 44, window_left + 115, 1);
        draw_text(game_text[85], (unsigned char)list_shade,
            window_top + 44, window_left + 250, 1);
        draw_button(window_top + list_button_y, window_left + 8, 16,
            window_width / 2 - 12, 247, game_text[86]);
        draw_button(window_top + list_button_y,
            window_width / 2 + window_left + 4, 16, window_width / 2 - 12,
            247, game_text[77]);
        break;
    case 3:
        text = get_entry_label(list_item);
        draw_text(text, 247, list_row_y, window_left + 10, 1);
        print_decimal_at(baseprojects[shown_base].scientists[list_item],
            247, list_row_y, window_left + 168, 1);
        if (baseprojects[shown_base].scientists[list_item] != 0) {
            done = baseprojects[shown_base].entry[list_item];
            total = research_table[list_item].count;
            left = total;
            left -= done;
            if (left > total / 3) {
                percent = baseprojects[shown_base].scientists[list_item]
                    * 100 / total;
                if (percent > 25) {
                    level = 5;
                } else if (percent > 13) {
                    level = 4;
                } else if (percent > 7) {
                    level = 3;
                } else {
                    level = 2;
                }
            } else {
                level = 1;
            }
        } else {
            level = 0;
        }
        draw_text(game_text[51 + level], 247, list_row_y,
            window_left + 250, 1);
        break;
    }
}


#define BLOCK_ROWS 14 /* the two arrows are blocks of 13 x 14 pixels */
#define BLOCK_COLS 13
#define SCREEN_WIDTH 320
#define ARROW_FROM_RIGHT 0x50 /* from the right edge of the box */
#define ARROW_SIZE 14 /* a click counts up to this far from its corner */
#define UP_LINE 0x46 /* from the top edge of the box */
#define DOWN_LINE 0x5a
#define FIRST_DELAY 35 /* retraces before a held arrow repeats */

/*
 * @0001a570: the screen on which scientists of base `base` are given to
 * project `project`. Two arrows add or take away one; a held arrow repeats.
 * An arrow that acts is drawn with its light and dark shades exchanged. It
 * ends when a button is clicked. `idle` is the count of free scientists,
 * `margin` the room that is left (base_margin).
 */
void assign_scientists(short base, short project)
{
    short top = 0x1e;
    short click;
    short idle;
    short left = 0x2d;
    short row;
    short small;
    char *text;
    short height = 0x8c;
    short width = 0xe6;
    short wait;
    short x;
    short shade = 0xd6;
    short less = 0;
    short number_colour = 0xd1;
    short more = 0;
    short repeating = 0;
    short button = 0;
    short col;
    unsigned char *block;
    short y;
    short margin;

    idle = free_scientists(base);
    margin = base_margin(base);
    while (button == 0) {
        load_background_picture(5);
        load_palette_set(2);
        draw_box(top, left, height, width, shade);
        draw_button(top + height - 0x19, left + 0x10, 0x10, width - 0x20,
                    0xdb, game_text[77]);
        text = get_entry_label(project);
        small = settings.language != 0;
        draw_text(text, shade, top + 10, left + 0x10, small);
        draw_text(game_text[88], shade, top + 0x1e,
                  left + 0x10, 1);
        print_decimal(idle, number_colour, text_x, 1);
        draw_text(game_text[89], shade, top + 0x28,
                  left + 0x10, 1);
        print_decimal(margin, number_colour, text_x, 1);
        if (settings.language == 0) {
            draw_text(game_text[81], shade, top + 0x32,
                  left + 0x10, 0);
        } else {
            draw_text(game_text[81], shade, top + 0x32,
                  left + 0x20, 1);
        }
        print_decimal(baseprojects[base].scientists[project], number_colour,
                      text_x, 0);
        draw_text(game_text[90], shade, top + UP_LINE,
                  left + 0x28, 0);
        shadow_cursor = shadow_screen + (top + UP_LINE) * SCREEN_WIDTH
            + left + width - ARROW_FROM_RIGHT;
        block = arrow_up_shades;
        for (row = 0; row < BLOCK_ROWS; row++) {
            for (col = 0; col < BLOCK_COLS; col++) {
                if (more != 0) {
                    *shadow_cursor = shade + 4 - *block;
                } else {
                    *shadow_cursor = shade + *block;
                }
                block++;
                shadow_cursor++;
            }
            shadow_cursor += SCREEN_WIDTH - BLOCK_COLS;
        }
        draw_text(game_text[91], shade, top + DOWN_LINE,
                  left + 0x28, 0);
        shadow_cursor = shadow_screen + (top + DOWN_LINE) * SCREEN_WIDTH
            + left + width - ARROW_FROM_RIGHT;
        block = arrow_down_shades;
        for (row = 0; row < BLOCK_ROWS; row++) {
            for (col = 0; col < BLOCK_COLS; col++) {
                if (less != 0) {
                    *shadow_cursor = shade + 4 - *block;
                } else {
                    *shadow_cursor = shade + *block;
                }
                block++;
                shadow_cursor++;
            }
            shadow_cursor += SCREEN_WIDTH - BLOCK_COLS;
        }
        copy_to_screen(1);
        if (mouse_button != 0) {
            if (less != 0 || more != 0) {
                if (repeating != 0) {
                    wait_retraces(1);
                } else {
                    for (wait = 0; wait < FIRST_DELAY; wait++) {
                        wait_retraces(1);
                        if (mouse_button == 0) {
                            break;
                        }
                    }
                }
                repeating = 1;
            }
        } else {
            repeating = 0;
        }
        click = (short)mouse_button;
        x = mouse_x;
        y = mouse_y;
        more = 0;
        less = 0;
        if (click != 0) {
            if (x >= left + width - ARROW_FROM_RIGHT
                && x <= left + width - ARROW_FROM_RIGHT + ARROW_SIZE) {
                if (y >= top + UP_LINE && y <= top + UP_LINE + ARROW_SIZE
                    && idle != 0 && margin != 0) {
                    baseprojects[base].scientists[project]++;
                    idle--;
                    margin--;
                    more = 1;
                }
                if (y >= top + DOWN_LINE && y <= top + DOWN_LINE + ARROW_SIZE
                    && baseprojects[base].scientists[project] != 0) {
                    baseprojects[base].scientists[project]--;
                    idle++;
                    margin++;
                    less = 1;
                }
            }
        } else {
            /* INFERRED: more is 0 here already. The original has an empty
               block at this place; which statement stood in it is not known */
            more = 0;
        }
        button = poll_button_click();
        box_count = 0;
    }
}


#define PRODUCTION_SLOTS 35 /* production projects of one base */

/*
 * @0001ba40: the engineers of base that no production project uses: the
 * base's engineers less the engineers that each of its PRODUCTION_SLOTS
 * projects has ordered. The result can be below zero.
 */
short free_engineers(short base)
{
    short free = baselist[base].engineers;
    short project;

    for (project = 0; project < PRODUCTION_SLOTS; project++) {
        free -= baseproduct[base].engineers[project];
    }
    return free;
}


/*
 * @0001af70: list-screen callback of the production screen. Event 1 sets the
 * layout and collects the production projects of the base that are running,
 * event 2 draws the frame with the engineer, space and money counts and the
 * column heads, event 3 draws one project line with its progress and the
 * time that is left. Inferred: `n` and `value` do two jobs each, among them
 * `value = window_left` for the column of the dash.
 */
void production_list_screen(unsigned short event, short arg_2)
{
    short assigned;
    short free_count;
    short n;                /* project, then the room left in the base */
    char *text;
    unsigned short hours;
    struct production_rec *rec;
    unsigned short value;   /* days left, or left edge of the window */

    switch (event) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 320;
        list_shade = 247;
        if (settings.language == 0) {
            list_row_height = 8;
        } else {
            list_row_height = 16;
        }
        list_first_row_y = 72;
        list_frame_flag = arg_2;
        list_button_y = window_height - 24;
        for (n = 0; n < PRODUCTION_SLOTS; n++) {
            if (baseproduct[shown_base].hours_left[n] != 0) {
                list_items[list_count] = n;
                list_count++;
            }
        }
        load_background_picture(17);
        load_palette_set(7);
        break;
    case 2:
        assigned = baselist[shown_base].engineers;
        free_count = free_engineers(shown_base);
        assigned -= free_count;
        n = base_points(shown_base);
        text_centre_x = 160;
        draw_text(game_text[93], list_shade, window_top + 8, 0, 0);
        draw_text(game_text[94], list_shade, window_top + 24,
                     window_left + 8, 1);
        print_decimal(free_count, 209, text_x, 1);
        draw_text(game_text[95], list_shade, window_top + 24,
                     window_width / 2 + window_left, 1);
        print_decimal(assigned, 209, text_x, 1);
        draw_text(game_text[96], list_shade, window_top + 34,
                     window_left + 8, 1);
        print_decimal(n, 209, text_x, 1);
        draw_text(game_text[97], list_shade, window_top + 34,
                     window_width / 2 + window_left, 1);
        draw_text("$", 209, window_top + 34, -1, 1);
        print_decimal(funds, 209, text_x, 1);
        draw_text(game_text[98], 242, window_top + 52, window_left + 10, 1);
        if (settings.language == 0) {
            draw_text(game_text[99], 242, window_top + 44,
                         window_left + 90, 1);
            draw_text(game_text[100], 242, window_top + 44,
                         window_left + 137, 1);
            draw_text(game_text[101], 242, window_top + 44,
                         window_left + 180, 1);
            draw_text(game_text[102], 242, window_top + 44,
                         window_left + 223, 1);
            draw_text(game_text[103], 242, window_top + 44,
                      window_left + 265, 1);
        } else {
            draw_text(game_text[99], 242, window_top + 44,
                         window_left + 70, 1);
            draw_text(game_text[100], 242, window_top + 44,
                         window_left + 120, 1);
            draw_text(game_text[101], 242, window_top + 44,
                         window_left + 176, 1);
            draw_text(game_text[102], 242, window_top + 44,
                         window_left + 227, 1);
            draw_text(game_text[103], 242, window_top + 44,
                      window_left + 260, 1);
        }
        draw_button(window_top + list_button_y, window_left + 8, 16,
                     window_width / 2 - 12, 219, game_text[104]);
        draw_button(window_top + list_button_y,
                     window_width / 2 + window_left + 4, 16,
                     window_width / 2 - 12, 219, game_text[77]);
        break;
    case 3:
        rec = &baseproduct[shown_base];
        text = (char *)lookup_graphic(product_table[list_item].graphic_id);
        if (settings.language == 0) {
            draw_text(text, 219, list_row_y, window_left + 9, 1);
        } else {
            text_wrap_width = 111;
            draw_text(text, 219, list_row_y, window_left + 7, 1);
        }
        print_decimal_at(rec->engineers[list_item], 219, list_row_y,
                         window_left + 114, 1);
        print_decimal_at(rec->made[list_item], 219, list_row_y,
                         window_left + 153, 1);
        print_decimal_at(rec->ordered[list_item], 219, list_row_y,
                         window_left + 198, 1);
        draw_text("$", 219, list_row_y, window_left + 225, 1);
        print_decimal(product_table[list_item].unit_cost, 219, text_x, 1);
        if (rec->engineers[list_item] != 0) {
            value = 0;
            hours = rec->ordered[list_item] - 1 - rec->made[list_item];
            hours = hours * product_table[list_item].engineer_hours
                    + rec->hours_left[list_item];
            hours /= (unsigned short)rec->engineers[list_item];
            while (hours > 24) {
                value++;
                hours -= 24;
            }
            print_decimal_at(value, 219, list_row_y, window_left + 272, 1);
            draw_text("/", 219, list_row_y, -1, 1);
            print_decimal(hours, 219, text_x, 1);
        } else {
            value = window_left;
            draw_text("-", 219, list_row_y, value + 280, 1);
        }
        break;
    }
}


/*
 * @0001c040: setup screen of the production project `item` of `base`. It
 * shows the free engineers, the free room in the base and, each with an up
 * and a down arrow, the engineers on the project and the quantity ordered.
 * BUTTON_CANCEL clears the project. BUTTON_ACCEPT leaves the screen; when
 * `from_list` is set and something is ordered it first starts the project
 * and takes the materials and the price from the base and the funds.
 * Inferred from the registers: after the test of the mouse position `x` is
 * used again as the flag "one more may be ordered".
 */
void production_setup_screen(short base, short item, short from_list)
{
    short order_added;
    short top = 25;
    short free_space;
    short order_removed;
    short click;
    short engineer_removed = 0;
    short i;
    short min_ordered;
    short held;
    short engineer_x;
    short height = 150;
    short y;
    short engineers_left;
    short left;
    char *text;
    short button;
    short colour_value;
    short x;
    short up_y;
    short width = 320;
    short order_x;
    short colour = 242;
    short down_y;
    short engineer_added = 0;

    colour_value = 209;
    order_added = 0;
    down_y = 131;
    engineer_x = 132;
    order_removed = held = 0;
    up_y = 109;
    left = button = 0;
    order_x = 284;
    min_ordered = baseproduct[base].made[item] + 1;
    engineers_left = free_engineers(base);
    free_space = base_points(base);
    if (baseproduct[base].hours_left[item] == 0) {
        /* not running yet: its workshop room is still to be taken off */
        free_space -= product_table[item].work_space;
    }

    while (button == 0) {
        load_background_picture(17);
        load_palette_set(7);
        draw_box(top, left, height, width, (unsigned char)colour);
        draw_button(top + height - 25, left + 16, 16,
                     width / 2 - 24, 247, game_text[115]);
        draw_button(top + height - 25, left + width / 2 + 8, 16,
                     width / 2 - 24, 247, game_text[77]);
        text = lookup_graphic(product_table[item].graphic_id);
        text_centre_x = 160;
        draw_text(text, colour, top + 10, left + 16, 0);

        /* the free engineers and the free room */
        draw_text(game_text[116], colour, top + 30, left + 16, 1);
        print_decimal(engineers_left, colour_value, text_x, 1);
        draw_text(game_text[117], colour, top + 40, left + 16, 1);
        print_decimal(free_space, colour_value, text_x, 1);
        draw_text(game_text[118], colour, top + 50, left + 16, 0);
        draw_text(game_text[119], colour, top + 66, left + 16, 0);
        draw_text(marker_gt, colour, top + 58, left + width / 2 - 32, 0);
        print_decimal(baseproduct[base].engineers[item], colour_value,
                      text_x, 0);

        /* engineers of the project */
        draw_text(game_text[120], colour, top + 88, left + 40, 1);
        draw_shaded_block(arrow_up_shades, colour, up_y, engineer_x,
                          engineer_added);
        draw_text(game_text[121], colour, top + 108, left + 40, 1);
        draw_shaded_block(arrow_down_shades, colour, down_y, engineer_x,
                          engineer_removed);

        /* quantity ordered */
        draw_text(game_text[122], colour, top + 50, left + width / 2 + 8, 0);
        draw_text(game_text[123], colour, top + 66, left + width / 2 + 8, 0);
        draw_text(marker_gt, colour, top + 58, left + width - 48, 0);
        print_decimal(baseproduct[base].ordered[item], colour_value,
                      text_x, 0);
        draw_text(game_text[120], colour, top + 88, left + width / 2 + 32, 1);
        draw_shaded_block(arrow_up_shades, colour, up_y, order_x, order_added);
        draw_text(game_text[121], colour, top + 108, left + width / 2 + 32, 1);
        draw_shaded_block(arrow_down_shades, colour, down_y, order_x,
                          order_removed);
        copy_to_screen(1);

        /* a held arrow repeats after a short wait */
        if (mouse_button != 0) {
            if (engineer_removed != 0 || engineer_added != 0
                || order_removed != 0 || order_added != 0) {
                if (held != 0) {
                    wait_retraces(1);
                } else {
                    for (i = 0; i < REPEAT_DELAY; i++) {
                        wait_retraces(1);
                        if (mouse_button == 0) {
                            break;
                        }
                    }
                }
                held = 1;
            }
        } else {
            held = 0;
        }

        click = mouse_button;
        x = mouse_x;
        y = mouse_y;
        engineer_added = 0;
        engineer_removed = 0;
        order_added = 0;
        order_removed = 0;
        if (click != 0) {
            if (x >= engineer_x && x <= engineer_x + ARROW) {
                if (y >= up_y && y <= up_y + ARROW
                    && engineers_left != 0 && free_space != 0
                    && baseproduct[base].engineers[item]
                       < product_table[item].engineer_hours) {
                    baseproduct[base].engineers[item]++;
                    engineer_added = 1;
                    engineers_left--;
                    free_space--;
                }
                if (y >= down_y && y <= down_y + ARROW
                    && baseproduct[base].engineers[item] != 0) {
                    engineer_removed = 1;
                    baseproduct[base].engineers[item]--;
                    engineers_left++;
                    free_space++;
                }
            }
            if (x >= order_x && x <= order_x + ARROW) {
                if (y >= up_y && y <= up_y + ARROW) {
                    x = 1;      /* from here on: one more may be ordered */
                    if (product_table[item].graphic_id >= CRAFT_FIRST) {
                        if (count_free_hangars(selected_base)
                            < baseproduct[base].ordered[item]) {
                            load_background_picture(17);
                            load_palette_set(7);
                            show_text_screen(0, 242);
                            x = 0;
                        }
                    }
                    if (x != 0) {
                        baseproduct[base].ordered[item]++;
                        order_added = 1;
                    }
                }
                if (y >= down_y && y <= down_y + ARROW
                    && baseproduct[base].ordered[item] > min_ordered) {
                    order_removed = 1;
                    baseproduct[base].ordered[item]--;
                }
            }
        }

        button = poll_button_click();
        if (button == BUTTON_CANCEL) {
            baseproduct[base].hours_left[item] = 0;
            baseproduct[base].engineers[item] = 0;
            baseproduct[base].ordered[item] = 0;
            baseproduct[base].made[item] = 0;
        } else if (button == BUTTON_ACCEPT) {
            if (from_list != 0 && baseproduct[base].ordered[item] != 0) {
                /* start: take the materials and the price */
                baseproduct[base].hours_left[item] =
                    product_table[item].engineer_hours;
                baseproduct[base].made[item] = 0;
                for (i = 0; i < MATERIALS; i++) {
                    if (material_ids[i] != NO_MATERIAL) {
                        baselist[base].stores[material_ids[i]] -=
                            material_amounts[i];
                    }
                }
                funds -= product_table[item].unit_cost;
            }
            if (baseproduct[base].ordered[item] == 0) {
                baseproduct[base].engineers[item] = 0;
            }
        }
        box_count = 0;
    }
}


/*
 * @00020860: how many of the counter that entry `entry` of purchase_table
 * names base `index` has left: for kind 0 the stock of an item, for kind 3
 * the free scientists, for kind 4 the free engineers; any other kind gives 0.
 */
short remaining_count(short entry, short index)
{
    struct kind_entry20 *e;
    short value = 0;

    e = &purchase_table[entry];
    if (e->kind == 0) {
        value = baselist[index].stores[e->index];
    } else if (e->kind == 3) {
        value = free_scientists(index);
    } else if (e->kind == 4) {
        value = free_engineers(index);
    }
    return value;
}
