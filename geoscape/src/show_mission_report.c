#include "game.h"

#define SCORE_LINES 13
#define BACK_KINDS 10       /* kinds of things brought back */
#define LOW_ROW 0xa4        /* their lines are not drawn from this y on */
#define TEXT_SHADE 0x86     /* titles and the total */

/* where the parts of the screen are */
#define TEXT_LEFT 0x10
#define HEAD_ROW 0x18
#define RATING_ROW 0xb4

/*
 * @00032a30: the report after a battle: its result, the names of the columns,
 * then a line with a count and points for each line of mission_score, for
 * each kind of thing brought back and for bulk_lots (50 and 5 for each),
 * the total and a rating of it. After a click the total goes to the cell of
 * the mission's slot. `n` does two jobs: the points of a line and a counter;
 * `state` too: whether anything was brought back, then the rating.
 */
void show_mission_report(void)
{
    short colour;
    short longitude;
    short n;
    short outcome;
    short number_colour;
    short total;
    struct slot_entry *entry;
    short y;
    short state;
    short latitude;
    short mode;
    short clicked;
    short j;
    short i;
    short count_x;
    short points_x;
    int value;

    clicked = 0;
    colour = 0xf0;
    number_colour = 0x8b;
    y = 0x20;
    total = 0;
    draw_box(0, 0, 0xc8, 0x140, (unsigned char)colour);
    play_sound(0x89, 0x3f, 0xa0);
    outcome = mission_state.mission_outcome;
    mode = mission_state.mission_mode;
    if (outcome > 2) {
        outcome = 2;
    }
    if (mode == 3 && mission_state.mission_score[4].count == 1) {
        outcome = 1;
    }
    if (settings.language == 1 && mode == 3) {
        draw_text(game_text[result_text_index[mode][outcome]], TEXT_SHADE, 8,
            TEXT_LEFT, 1);
    } else {
        draw_text(game_text[result_text_index[mode][outcome]], TEXT_SHADE, 8,
            TEXT_LEFT, 0);
    }
    if (settings.language == 0) {
        count_x = 0xc8;
        points_x = 0x104;
    } else if (settings.language == 1) {
        count_x = 0xf8;
        points_x = 0x110;
    } else {
        count_x = 0xe8;
        points_x = 0x110;
    }
    draw_text(game_text[98], TEXT_SHADE, HEAD_ROW, TEXT_LEFT, 1);
    if (settings.language == 0) {
        draw_text(game_text[128], TEXT_SHADE, HEAD_ROW, count_x, 1);
    } else {
        draw_text(game_text[128], TEXT_SHADE, HEAD_ROW, count_x - 10, 1);
    }
    draw_text(game_text[704], TEXT_SHADE, HEAD_ROW, points_x, 1);

    for (i = 0; i < SCORE_LINES; i++) {
        if (mission_state.mission_score[i].count != 0) {
            draw_text(game_text[209 + i], (unsigned char)colour, y,
                TEXT_LEFT, 1);
            dot_leader((unsigned char)colour, count_x, 1);
            print_decimal_at(mission_state.mission_score[i].count,
                (unsigned char)number_colour, y, count_x, 1);
            dot_leader((unsigned char)colour, points_x, 1);
            n = mission_state.mission_score[i].points;
            print_decimal_at(n, (unsigned char)number_colour, y, points_x,
                1);
            total += n;
            y += 8;
        }
    }

    state = 0;
    for (n = 0; n < 9; n++) {
        if (mission_state.mission_data[n] != 0) {
            state = 1;
        }
    }
    if (state != 0) {
        y += 4;
        if (mode < 2) {
            draw_text(game_text[222], TEXT_SHADE, y, TEXT_LEFT, 1);
        } else {
            draw_text(game_text[223], TEXT_SHADE, y, TEXT_LEFT, 1);
        }
        y += 8;
        for (j = 0; j < BACK_KINDS; j++) {
            if (mission_state.mission_data[j] != 0) {
                n = points_per_item[j] * mission_state.mission_data[j];
                total += n;
                if (y < LOW_ROW) {
                    draw_text(game_text[kind_text_id[j]],
                        (unsigned char)colour, y, TEXT_LEFT, 1);
                    dot_leader((unsigned char)colour, count_x, 1);
                    print_decimal_at(mission_state.mission_data[j],
                        (unsigned char)number_colour, y, count_x, 1);
                    dot_leader((unsigned char)colour, points_x, 1);
                    print_decimal_at(n, (unsigned char)number_colour, y,
                        points_x, 1);
                    y += 8;
                }
            }
        }
    }

    if (bulk_lots != 0) {
        draw_text(game_text[896], (unsigned char)colour, y, TEXT_LEFT, 1);
        dot_leader((unsigned char)colour, count_x, 1);
        value = bulk_lots * 50;
        print_decimal_at(value, (unsigned char)number_colour, y, count_x, 1);
        dot_leader((unsigned char)colour, points_x, 1);
        value = bulk_lots * 5;
        print_decimal_at(value, (unsigned char)number_colour, y, points_x,
            1);
        y += 8;
        total += bulk_lots * 5;
    }
    y += 4;
    draw_text(game_text[161], TEXT_SHADE, y, TEXT_LEFT, 1);
    dot_leader(TEXT_SHADE, points_x, 1);
    print_decimal_at(total, TEXT_SHADE, y, points_x, 1);
    state = 0;
    if (total > -200) {
        state = 1;
    }
    if (total > 0) {
        state = 2;
    }
    if (total > 200) {
        state = 3;
    }
    if (total > 500) {
        state = 4;
    }
    draw_text(game_text[698], TEXT_SHADE, RATING_ROW, 0x40, 1);
    draw_text(game_text[699 + state], TEXT_SHADE, RATING_ROW, -1, 1);
    draw_button(0xb4, 0x10, 0xc, 0x28, (unsigned char)colour, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    while (clicked == 0) {
        clicked = poll_button_click();
    }
    entry = &location[mission_state.first_slot];
    longitude = entry->longitude;
    latitude = entry->latitude;
    add_to_cell_totals(longitude, latitude, total);
}
