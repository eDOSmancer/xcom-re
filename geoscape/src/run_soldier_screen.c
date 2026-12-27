#include "game.h"

#define ROW_BYTES 320
#define SCREEN_LONGS 16000   /* the screen in units of four bytes */
#define SOLDIER_COUNT 250
#define FIRST_LINE 82        /* line of the first ability */
#define LINE_STEP 12         /* lines from one ability to the next */
#define BAR_STEP (LINE_STEP * ROW_BYTES)
#define BAR_LEFT 150
#define VALUE_LEFT 131
#define PIC_RANK 42          /* first rank badge of basebits.pck */
#define TITLE_COLOUR 219
#define VALUE_COLOUR 209
#define LABEL_COLOUR 242

/*
 * @00028660: soldier screen of `base`. Draws the picture, the name, the
 * rank, missions, kills, craft, wounds and one bar for each ability (the
 * initial value and the improvement as two bands), then waits for a click.
 * The buttons go to the previous or next soldier of the base, leave, or
 * show choose_soldier_armour for the soldier; a click on the name edits it.
 *
 * initial[10] counts down: the screen shows (11 - initial[10]) * 10, plus
 * ten for each point of gained[8]. The last two bars, initial[8] and [9],
 * are drawn only when initial[9] is not 0.
 *
 * Inferred, because only the registers show it: the start value of `button`
 * (it is set again before it is read), the picture address in steps (ofs,
 * pic), and `i` for the value made from initial[10].
 */
void run_soldier_screen(short number, short base)
{
    short y;
    char *pic;
    int ofs;
    unsigned long *dst;
    short i;
    unsigned char *bar;
    unsigned long *src;
    struct soldier_rec *soldier;
    short button = 0;
    short done;

    done = 0;
    while (done == 0) {
        load_background_picture(6);
        soldier = soldierlist;
        soldier += number;
        bar = shadow_screen + FIRST_LINE * ROW_BYTES + BAR_LEFT;
        dst = (unsigned long *)shadow_screen;
        src = picture_buffer;
        y = FIRST_LINE;
        button = 0;
        for (i = 0; i < SCREEN_LONGS; i++, dst++, src++) {
            *dst = *src;
        }

        draw_text(soldier->name, TITLE_COLOUR, 9, 40, 0);
        ofs = basebits_table[soldier->rank + PIC_RANK];
        pic = basebits_pictures;
        pic += ofs;
        draw_sprite(shadow_screen + 4 * ROW_BYTES + 4, pic, 32);
        draw_button(33, 0, 14, 28, 247, "<<");
        draw_button(33, 30, 14, 48, 247, game_text[77]);
        draw_button(33, 80, 14, 28, 247, ">>");
        draw_button(33, 130, 14, 60, 247, game_text[326]);
        if (soldier->armour != 0) {
            draw_text(game_text[352 + soldier->armour], VALUE_COLOUR, 35, 194,
                      1);
        } else {
            draw_text(game_text[309], VALUE_COLOUR, 38, 194, 1);
        }
        draw_text(game_text[805], TITLE_COLOUR, 48, 0, 1);
        draw_text(game_text[328 + soldier->rank], VALUE_COLOUR, 48, -1, 1);
        draw_text(game_text[806], TITLE_COLOUR, 48, 130, 1);
        print_decimal(soldier->missions, VALUE_COLOUR, text_x, 1);
        draw_text(game_text[807], TITLE_COLOUR, 48, 230, 1);
        print_decimal(soldier->kills, VALUE_COLOUR, text_x, 1);
        draw_text(game_text[237], TITLE_COLOUR, 56, 0, 1);
        if (soldier->craft == -1) {
            draw_text(game_text[309], VALUE_COLOUR, 56, -1, 1);
        } else {
            build_slot_label(soldier->craft);
            draw_text(slot_label, VALUE_COLOUR, 56, -1, 1);
        }
        if (soldier->recovery_days != 0) {
            draw_text(game_text[808], TITLE_COLOUR, 56, 130, 1);
            print_decimal(soldier->recovery_days, VALUE_COLOUR, text_x, 1);
            if (soldier->recovery_days == 1) {
                draw_text(game_text[962], VALUE_COLOUR, 56, -1, 1);
            } else {
                draw_text(game_text[963], VALUE_COLOUR, 56, -1, 1);
            }
        }
        if (soldier->in_psi_lab != 0) {
            draw_text(game_text[964], LABEL_COLOUR, 66, 0, 1);
        }

        draw_text(game_text[809], LABEL_COLOUR, y, 6, 1);
        print_decimal_at(soldier->initial[0] + soldier->gained[0],
                         VALUE_COLOUR, y, VALUE_LEFT, 1);
        draw_bar_frame(bar, soldier->initial[0] + soldier->gained[0], 48);
        draw_two_bands(bar, soldier->initial[0], soldier->gained[0], 56);
        y += LINE_STEP;
        draw_text(game_text[810], LABEL_COLOUR, y, 6, 1);
        print_decimal_at(soldier->initial[2] + soldier->gained[2],
                         VALUE_COLOUR, y, VALUE_LEFT, 1);
        bar += BAR_STEP;
        draw_bar_frame(bar, soldier->initial[2] + soldier->gained[2], 144);
        draw_two_bands(bar, soldier->initial[2], soldier->gained[2], 152);
        y += LINE_STEP;
        draw_text(game_text[811], LABEL_COLOUR, y, 6, 1);
        print_decimal_at(soldier->initial[1] + soldier->gained[1],
                         VALUE_COLOUR, y, VALUE_LEFT, 1);
        bar += BAR_STEP;
        draw_bar_frame(bar, soldier->initial[1] + soldier->gained[1], 32);
        draw_two_bands(bar, soldier->initial[1], soldier->gained[1], 40);
        y += LINE_STEP;
        draw_text(game_text[812], LABEL_COLOUR, y, 6, 1);
        i = (11 - soldier->initial[10] + soldier->gained[8]) * 10;
        print_decimal_at(i, VALUE_COLOUR, y, VALUE_LEFT, 1);
        bar += BAR_STEP;
        draw_bar_frame(bar, i, 64);
        draw_two_bands(bar, (11 - soldier->initial[10]) * 10,
                       soldier->gained[8] * 10, 72);
        y += LINE_STEP;
        draw_text(game_text[813], LABEL_COLOUR, y, 6, 1);
        print_decimal_at(soldier->initial[3] + soldier->gained[3],
                         VALUE_COLOUR, y, VALUE_LEFT, 1);
        bar += BAR_STEP;
        draw_bar_frame(bar, soldier->initial[3] + soldier->gained[3], 16);
        draw_two_bands(bar, soldier->initial[3], soldier->gained[3], 24);
        y += LINE_STEP;
        draw_text(game_text[814], LABEL_COLOUR, y, 6, 1);
        print_decimal_at(soldier->initial[5] + soldier->gained[5],
                         VALUE_COLOUR, y, VALUE_LEFT, 1);
        bar += BAR_STEP;
        draw_bar_frame(bar, soldier->initial[5] + soldier->gained[5], 128);
        draw_two_bands(bar, soldier->initial[5], soldier->gained[5], 136);
        y += LINE_STEP;
        draw_text(game_text[815], LABEL_COLOUR, y, 6, 1);
        print_decimal_at(soldier->initial[6] + soldier->gained[6],
                         VALUE_COLOUR, y, VALUE_LEFT, 1);
        bar += BAR_STEP;
        draw_bar_frame(bar, soldier->initial[6] + soldier->gained[6], 160);
        draw_two_bands(bar, soldier->initial[6], soldier->gained[6], 168);
        y += LINE_STEP;
        draw_text(game_text[816], LABEL_COLOUR, y, 6, 1);
        print_decimal_at(soldier->initial[4] + soldier->gained[4],
                         VALUE_COLOUR, y, VALUE_LEFT, 1);
        bar += BAR_STEP;
        draw_bar_frame(bar, soldier->initial[4] + soldier->gained[4], 80);
        draw_two_bands(bar, soldier->initial[4], soldier->gained[4], 88);
        y += LINE_STEP;
        bar += BAR_STEP;
        if (soldier->initial[9] != 0) {
            draw_text(game_text[817], LABEL_COLOUR, y, 6, 1);
            print_decimal_at(soldier->initial[8], VALUE_COLOUR, y, VALUE_LEFT,
                             1);
            draw_bar_frame(bar, soldier->initial[8], 176);
            draw_two_bands(bar, soldier->initial[8], 0, 184);
            y += LINE_STEP;
            draw_text(game_text[818], LABEL_COLOUR, y, 6, 1);
            print_decimal_at(soldier->initial[9], VALUE_COLOUR, y, VALUE_LEFT,
                             1);
            bar += BAR_STEP;
            draw_bar_frame(bar, soldier->initial[9], 176);
            draw_two_bands(bar, soldier->initial[9], 0, 184);
        }
        copy_to_screen(1);

        /* wait for a button, or a click on the name (button 5) */
        while (button == 0) {
            button = poll_button_click();
            if (mouse_button != 0 && mouse_y < 26 && mouse_x > 26) {
                button = 5;
            }
        }
        switch (button) {
        case 1:
            for (;;) {
                if (number == 0) {
                    number = SOLDIER_COUNT;
                }
                number--;
                if (soldierlist[number].rank != -1
                    && soldierlist[number].base == base) {
                    break;
                }
            }
            break;
        case 2:
            done = 1;
            break;
        case 3:
            for (;;) {
                number++;
                if (number == SOLDIER_COUNT) {
                    number = 0;
                }
                if (soldierlist[number].rank != -1
                    && soldierlist[number].base == base) {
                    break;
                }
            }
            break;
        case 4:
            choose_soldier_armour(number);
            break;
        case 5:
            read_text_input(soldier->name, 9, 40, 22, TITLE_COLOUR, 0);
            break;
        }
    }
}
