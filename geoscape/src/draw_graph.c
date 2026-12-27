#include <stdlib.h>

#include "game.h"

#define MONTHS 12
#define COUNTRIES 16   /* the first 16 numbers of a month's row */
#define REGION_ROW 16  /* the regions follow */
#define REGION_END 31
#define THOUSAND 1000
#define SCREEN_WIDTH 320
#define AXIS_COLOUR 0x25
#define GRID_COLOUR 0xa0

/*
 * @00026900: draw the graph of page `page` with its lower left corner at
 * (left, bottom): a grid of `columns` months and `rows` lines, the labels
 * of both axes, and a line for each entry that is switched on. `step`
 * is the smallest value of one row; it is doubled until the graph fits.
 */
void draw_graph(int step, unsigned short columns, unsigned short rows,
                unsigned short width, unsigned short height, short left,
                short bottom, short page)
{
    short month;
    short colour = 0x68;
    short inset;
    int sum;
    unsigned short row_height;
    short count = 0;
    short next_y;
    short next_x;
    short row;
    short column;
    unsigned short graph_width;
    short label_x;
    short i;
    short entry;
    int min = 0;
    short has_total = 0;
    short is_total;
    unsigned short graph_height;
    short x;
    short base_row;
    unsigned short column_width;
    short label_y;
    int max = 0;
    short y;
    unsigned int limit;
    short line_colour;
    short item;
    short indent;
    int value;

    if (page == 2 || page == 4 || page == 5) {
        for (i = 0; i < COUNTRIES + 1; i++) {
            if (toggles_pages_2_4_5[i] != 0) {
                count++;
            }
        }
        if (toggles_pages_2_4_5[COUNTRIES] != 0) {
            has_total = 1;
        }
    } else if (page == 1 || page == 3) {
        for (i = 0; i < 16; i++) {
            if (toggles_pages_1_3[i] != 0) {
                count++;
            }
        }
        if (toggles_pages_1_3[15] != 0) {
            has_total = 1;
        }
    } else if (page == 6) {
        for (i = 0; i < 5; i++) {
            if (toggles_page_6[i] != 0) {
                count++;
            }
        }
    }

    switch (page) {
        case 1:
            if (has_total != 0) {
                for (month = 0; month < MONTHS; month++) {
                    sum = 0;
                    for (i = REGION_ROW; i < REGION_END; i++) {
                        sum += alien_stats[month][i];
                    }
                    if (sum > max) {
                        max = sum;
                    }
                }
            } else {
                for (i = REGION_ROW; i < REGION_END; i++) {
                    for (month = 0; month < MONTHS; month++) {
                        if (max < alien_stats[month][i]) {
                            max = alien_stats[month][i];
                        }
                    }
                }
            }
            break;
        case 2:
            if (has_total != 0) {
                for (month = 0; month < MONTHS; month++) {
                    sum = 0;
                    for (i = 0; i < COUNTRIES; i++) {
                        sum += alien_stats[month][i];
                    }
                    if (sum > max) {
                        max = sum;
                    }
                }
            } else {
                for (i = 0; i < COUNTRIES; i++) {
                    for (month = 0; month < MONTHS; month++) {
                        if (max < alien_stats[month][i]) {
                            max = alien_stats[month][i];
                        }
                    }
                }
            }
            break;
        case 3:
            if (has_total != 0) {
                for (month = 0; month < MONTHS; month++) {
                    sum = 0;
                    for (i = REGION_ROW; i < REGION_END; i++) {
                        sum += xcom_stats[month][i];
                    }
                    if (sum > max) {
                        max = sum;
                    }
                    if (min > sum) {
                        min = sum;
                    }
                }
            }
            for (i = REGION_ROW; i < REGION_END; i++) {
                if (toggles_pages_1_3[i - REGION_ROW] != 0) {
                    for (month = 0; month < MONTHS; month++) {
                        if (xcom_stats[month][i] > max) {
                            max = xcom_stats[month][i];
                        }
                        if (min > xcom_stats[month][i]) {
                            min = xcom_stats[month][i];
                        }
                    }
                }
            }
            break;
        case 4:
            if (has_total != 0) {
                for (month = 0; month < MONTHS; month++) {
                    sum = 0;
                    for (i = 0; i < COUNTRIES; i++) {
                        sum += xcom_stats[month][i];
                    }
                    if (sum > max) {
                        max = sum;
                    }
                    if (min > sum) {
                        min = sum;
                    }
                }
            }
            for (i = 0; i < COUNTRIES; i++) {
                if (toggles_pages_2_4_5[i] != 0) {
                    for (month = 0; month < MONTHS; month++) {
                        if (max < xcom_stats[month][i]) {
                            max = xcom_stats[month][i];
                        }
                        if (xcom_stats[month][i] < min) {
                            min = xcom_stats[month][i];
                        }
                    }
                }
            }
            break;
        case 5:
            if (has_total != 0) {
                for (month = 0; month < MONTHS; month++) {
                    sum = 0;
                    for (i = 0; i < COUNTRIES; i++) {
                        sum += diplom_table[i].month[month];
                    }
                    if (max < sum) {
                        max = sum;
                    }
                }
            } else {
                for (i = 0; i < COUNTRIES; i++) {
                    if (toggles_pages_2_4_5[i] != 0) {
                        for (month = 0; month < MONTHS; month++) {
                            if (diplom_table[i].month[month] > max) {
                                max = diplom_table[i].month[month];
                            }
                        }
                    }
                }
            }
            break;
        case 6:
            if (toggles_page_6[0] != 0) {
                for (month = 0; month < MONTHS; month++) {
                    limit = 0;
                    for (i = 0; i < COUNTRIES; i++) {
                        limit += diplom_table[i].month[month];
                    }
                    if (limit > max) {
                        max = limit;
                    }
                }
            }
            if (toggles_page_6[1] != 0) {
                for (i = 0; i < MONTHS; i++) {
                    if (monthly_purchases[i] / THOUSAND > max) {
                        max = monthly_purchases[i] / THOUSAND;
                    }
                }
            }
            if (toggles_page_6[2] != 0) {
                for (i = 0; i < MONTHS; i++) {
                    if (monthly_costs[i] / THOUSAND > max) {
                        max = monthly_costs[i] / THOUSAND;
                    }
                }
            }
            if (toggles_page_6[3] != 0) {
                for (i = 0; i < MONTHS; i++) {
                    if (month_end_funds[i] / THOUSAND > max) {
                        max = month_end_funds[i] / THOUSAND;
                    }
                    if (month_end_funds[i] / THOUSAND < min) {
                        min = month_end_funds[i] / THOUSAND;
                    }
                }
            }
            if (toggles_page_6[4] != 0) {
                for (month = 0; month < MONTHS; month++) {
                    sum = 0;
                    for (i = REGION_ROW; i < REGION_END; i++) {
                        sum += xcom_stats[month][i];
                        sum -= alien_stats[month][i];
                    }
                    sum += monthly_research_points[month];
                    if (sum > max) {
                        max = sum;
                    }
                    if (sum < min) {
                        min = sum;
                    }
                }
            }
            break;
    }

    max -= min;
    if (max > (rows - 1) * step) {
        while (max > (rows - 1) * step) {
            step *= 2;
        }
    }
    base_row = 0;
    while (base_row * step < abs(min)) {
        base_row++;
    }

    column_width = width / columns;
    row_height = height / rows;
    graph_width = (columns - 1) * column_width;
    graph_height = (rows - 1) * row_height;
    shadow_cursor = left + shadow_screen + bottom * SCREEN_WIDTH;
    for (i = 0; i < graph_width; i++) {
        *shadow_cursor = AXIS_COLOUR;
        shadow_cursor++;
    }
    shadow_cursor = shadow_screen + left + bottom * SCREEN_WIDTH;
    for (i = 0; i < graph_height; i++) {
        *shadow_cursor = AXIS_COLOUR;
        shadow_cursor -= SCREEN_WIDTH;
    }
    for (column = 1; column < columns; column++) {
        shadow_cursor = left + shadow_screen + column_width * column
            + SCREEN_WIDTH * bottom;
        for (i = 0; i < graph_height; i++) {
            *shadow_cursor = GRID_COLOUR;
            shadow_cursor -= SCREEN_WIDTH;
        }
    }
    for (row = 1; row < rows; row++) {
        shadow_cursor = left + shadow_screen
            + SCREEN_WIDTH * (bottom - row_height * row);
        for (i = 0; i < graph_width; i++) {
            *shadow_cursor = GRID_COLOUR;
            shadow_cursor++;
        }
    }

    for (x = 0; x < columns - 1; x++) {
        for (y = 0; y < rows - 1; y++) {
            for (inset = 1; inset < 5; inset++) {
                shadow_cursor = left + shadow_screen + SCREEN_WIDTH * bottom
                    - SCREEN_WIDTH * inset;
                shadow_cursor += x * column_width;
                shadow_cursor -= SCREEN_WIDTH * y * row_height;
                for (i = inset; i < row_height - inset; i++) {
                    shadow_cursor[inset] = GRID_COLOUR + inset;
                    *(shadow_cursor + column_width - inset) = GRID_COLOUR
                        + inset;
                    shadow_cursor -= SCREEN_WIDTH;
                }
                shadow_cursor = shadow_screen + left + SCREEN_WIDTH * bottom
                    + inset;
                shadow_cursor += x * column_width
                    - SCREEN_WIDTH * (row_height * y);
                for (i = inset; i <= column_width - inset; i++) {
                    *(shadow_cursor - inset * SCREEN_WIDTH) = GRID_COLOUR
                        + inset;
                    *(shadow_cursor - (row_height - inset) * SCREEN_WIDTH) =
                        GRID_COLOUR + inset;
                    shadow_cursor++;
                }
            }
        }
    }

    label_x = left;
    label_y = bottom - 4;
    for (row = 0; row < rows; row++) {
        if (row - base_row < 0) {
            indent = 13;
            limit = 10;
        }
        if (row - base_row == 0) {
            indent = 8;
            limit = 10;
        }
        while (abs((row - base_row) * step) >= limit) {
            indent += 5;
            limit *= 10;
        }
        print_decimal_at(step * row - step * base_row, colour, label_y,
                         label_x - indent, 1);
        label_y -= row_height;
    }

    label_x = left - 1;
    label_y = bottom + 8;
    month = game_month + 1;
    if (month == MONTHS) {
        month = 0;
    }
    for (column = 0; column < columns; column++) {
        text_centre_x = label_x;
        draw_text(game_text[month_text_index[month++]], colour, label_y, -1,
                  1);
        if (month == MONTHS) {
            month = 0;
        }
        label_x += column_width;
    }

    thousands_gap = 0;
    row = bottom + 16; /* inferred: `row` used again as the text's line */
    if (game_month == MONTHS - 1) {
        print_decimal_at(game_year, colour, row, left, 1);
    } else {
        print_decimal_at(game_year - 1, colour, row, left, 1);
        print_decimal_at(game_year, colour, row, (columns - 1) * column_width
            + left - 18, 1);
    }
    thousands_gap = 1;

    item = -1;
    line_colour = 8;
    is_total = 0;
    for (entry = 0; entry < count; entry++) {
        month = game_month + 1;
        if (month == MONTHS) {
            month = 0;
        }
        if (page == 2 || page == 4 || page == 5) {
            item++;
            line_colour += 8;
            while (toggles_pages_2_4_5[item] == 0) {
                item++;
                line_colour += 8;
            }
            if (item == 16) {
                is_total = 1;
            }
        } else if (page == 1 || page == 3) {
            item++;
            line_colour += 8;
            while (toggles_pages_1_3[item] == 0) {
                item++;
                line_colour += 8;
            }
            if (item == 15) {
                is_total = 1;
            }
        } else if (page == 6) {
            item++;
            line_colour += 8;
            while (toggles_page_6[item] == 0) {
                item++;
                line_colour += 8;
            }
        }
        switch (page) {
            case 1:
                if (is_total != 0) {
                    value = 0;
                    for (i = REGION_ROW; i < REGION_END; i++) {
                        value += alien_stats[month][i];
                    }
                } else {
                    value = alien_stats[month][REGION_ROW + item];
                }
                break;
            case 2:
                if (is_total != 0) {
                    value = 0;
                    for (i = 0; i < COUNTRIES; i++) {
                        value += alien_stats[month][i];
                    }
                } else {
                    value = alien_stats[month][item];
                }
                break;
            case 3:
                if (is_total != 0) {
                    value = 0;
                    for (i = REGION_ROW; i < REGION_END; i++) {
                        value += xcom_stats[month][i];
                    }
                } else {
                    value = xcom_stats[month][REGION_ROW + item];
                }
                break;
            case 4:
                if (is_total != 0) {
                    value = 0;
                    for (i = 0; i < COUNTRIES; i++) {
                        value += xcom_stats[month][i];
                    }
                } else {
                    value = xcom_stats[month][item];
                }
                break;
            case 5:
                if (is_total != 0) {
                    value = 0;
                    for (i = 0; i < COUNTRIES; i++) {
                        value += diplom_table[i].month[month];
                    }
                } else {
                    value = diplom_table[item].month[month];
                }
                break;
            case 6:
                if (item == 0) {
                    value = 0;
                    for (i = 0; i < COUNTRIES; i++) {
                        value += diplom_table[i].month[month];
                    }
                } else if (item == 1) {
                    value = monthly_purchases[month] / THOUSAND;
                } else if (item == 2) {
                    value = monthly_costs[month] / THOUSAND;
                } else if (item == 3) {
                    value = month_end_funds[month] / THOUSAND;
                } else if (item == 4) {
                    value = 0;
                    for (i = REGION_ROW; i < REGION_END; i++) {
                        value += xcom_stats[month][i];
                        value -= alien_stats[month][i];
                    }
                    value += monthly_research_points[month];
                }
                break;
        }
        for (column = 0; column < columns - 1; column++) {
            switch (page) {
                case 1:
                    sum = value;
                    month++;
                    if (month == MONTHS) {
                        month = 0;
                    }
                    if (is_total != 0) {
                        value = 0;
                        for (i = REGION_ROW; i < REGION_END; i++) {
                            value += alien_stats[month][i];
                        }
                    } else {
                        value = alien_stats[month][REGION_ROW + item];
                    }
                    break;
                case 2:
                    sum = value;
                    month++;
                    if (month == MONTHS) {
                        month = 0;
                    }
                    if (is_total != 0) {
                        value = 0;
                        for (i = 0; i < COUNTRIES; i++) {
                            value += alien_stats[month][i];
                        }
                    } else {
                        value = alien_stats[month][item];
                    }
                    break;
                case 3:
                    sum = value;
                    month++;
                    if (month == MONTHS) {
                        month = 0;
                    }
                    if (is_total != 0) {
                        value = 0;
                        for (i = REGION_ROW; i < REGION_END; i++) {
                            value += xcom_stats[month][i];
                        }
                    } else {
                        value = xcom_stats[month][REGION_ROW + item];
                    }
                    break;
                case 4:
                    sum = value;
                    month++;
                    if (month == MONTHS) {
                        month = 0;
                    }
                    if (is_total != 0) {
                        value = 0;
                        for (i = 0; i < COUNTRIES; i++) {
                            value += xcom_stats[month][i];
                        }
                    } else {
                        value = xcom_stats[month][item];
                    }
                    break;
                case 5:
                    sum = value;
                    month++;
                    if (month == MONTHS) {
                        month = 0;
                    }
                    if (is_total != 0) {
                        value = 0;
                        for (i = 0; i < COUNTRIES; i++) {
                            value += diplom_table[i].month[month];
                        }
                    } else {
                        value = diplom_table[item].month[month];
                    }
                    break;
                case 6:
                    sum = value;
                    month++;
                    if (month == MONTHS) {
                        month = 0;
                    }
                    if (item == 0) {
                        value = 0;
                        for (i = 0; i < COUNTRIES; i++) {
                            value += diplom_table[i].month[month];
                        }
                    } else if (item == 1) {
                        value = monthly_purchases[month] / THOUSAND;
                    } else if (item == 2) {
                        value = monthly_costs[month] / THOUSAND;
                    } else if (item == 3) {
                        value = month_end_funds[month] / THOUSAND;
                    } else if (item == 4) {
                        value = 0;
                        for (i = REGION_ROW; i < REGION_END; i++) {
                            value += xcom_stats[month][i];
                            value -= alien_stats[month][i];
                        }
                        value += monthly_research_points[month];
                    }
                    break;
            }
            x = left + column * column_width;
            y = bottom - row_height * sum / step - row_height * base_row;
            next_x = left + (column + 1) * column_width;
            next_y = bottom - value * row_height / step
                - base_row * row_height;
            line_setup(x, y, next_x, next_y);
            while (x != next_x || y != next_y) {
                shadow_cursor = shadow_screen + x + y * SCREEN_WIDTH;
                if (x >= 125 && x <= 315 && y <= 175 && y >= 49) {
                    *shadow_cursor = line_colour;
                }
                step_line_point(&x, &y);
            }
        }
    }
}
