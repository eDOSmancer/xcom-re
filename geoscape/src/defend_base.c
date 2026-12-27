#include "game.h"

#define GRID 6
#define LARGE_FACILITY 16       /* the modules from here on do not count */
#define GRAV_SHIELD 12          /* every defence fires twice */
#define MISSILE_DEFENCE 6
#define LASER_DEFENCE 9
#define PLASMA_DEFENCE 10
#define FUSION_DEFENCE 11
#define TEXT_COLOUR 219
#define CLEAR_COLOUR 247
#define FIRST_LINE 16
#define LAST_LINE 150
#define LINE_STEP 8
#define PAUSE 50
#define SHORT_PAUSE 20
#define VOLUME 63
#define MIDDLE 160              /* place of a sound: middle of the screen */
#define SOUND_HIT 9
#define SOUND_EXPLOSION 10

/*
 * @00033040: the defences of the base in base_slot shoot at the craft in
 * craft_slot. Every finished facility with a defence value fires once, or
 * twice with a grav shield; a hit adds half its value plus a random part to
 * the damage of the craft. Returns -1 when the craft is destroyed, its
 * damage when it is not, 0 when the base has no defences. In facility_table
 * `size` is the strength of a defence here, hit_percent its chance to hit in
 * percent. Inferred: the names of the facilities and of the two sounds.
 */
short defend_base(short base_slot, short craft_slot)
{
    short click;
    short rounds;
    short row;
    short sound;
    struct base_rec *base;
    short result;
    short colour;
    short line;
    struct unit_rec *craft;
    short power;
    short armed;
    short round;
    short col;
    short module;

    base = &baselist[location[base_slot].unit];
    craft = &craftlist[location[craft_slot].unit];
    click = 0;
    colour = TEXT_COLOUR;
    armed = 0;
    line = 40;
    result = 0;
    sound = 3;
    rounds = 1;
    for (row = 0; row < GRID; row++) {
        for (col = 0; col < GRID; col++) {
            if (base->days_left[row][col] == 0) {
                module = base->module[row][col];
                if (module < LARGE_FACILITY && module != -1) {
                    if (module == GRAV_SHIELD) {
                        rounds = 2;
                    }
                    if (facility_table[module].size != 0) {
                        armed = 1;
                    }
                }
            }
        }
    }
    if (armed != 0) {
        set_palette_set(2);
        load_background_picture(4);
        load_palette_set(3);
        draw_box(0, 0, 200, 320, CLEAR_COLOUR);
        draw_text(base->name, colour, 6, 16, 0);
        draw_text(game_text[224], colour, 0, -1, 0);
        copy_to_screen(1);
        wait_retraces(PAUSE);
        draw_text(game_text[225], colour, 24, 16, 1);
        copy_to_screen(1);
        wait_retraces(PAUSE);
        for (round = 0; round < rounds; round++) {
            if (round == 1) {
                draw_text(game_text[226], colour, line, 16, 1);
                copy_to_screen(1);
                wait_retraces(PAUSE);
                line += LINE_STEP;
            }
            for (row = 0; row < GRID; row++) {
                for (col = 0; col < GRID; col++) {
                    if (base->days_left[row][col] == 0) {
                        module = base->module[row][col];
                        if (module < LARGE_FACILITY
                            && facility_table[module].size != 0
                            && module != -1) {
                            if (module == MISSILE_DEFENCE) {
                                sound = 3;
                            }
                            if (module == LASER_DEFENCE) {
                                sound = 7;
                            }
                            if (module == PLASMA_DEFENCE) {
                                sound = 8;
                            }
                            if (module == FUSION_DEFENCE) {
                                sound = 6;
                            }
                            draw_text(game_text[facility_table[module]
                                                    .text_index],
                                      colour, line, 16, 1);
                            copy_to_screen(1);
                            wait_retraces(PAUSE);
                            draw_text(game_text[227], colour, line, 150, 1);
                            copy_to_screen(1);
                            play_sound(sound, VOLUME, MIDDLE);
                            wait_retraces(PAUSE);
                            if ((unsigned short)random_upto(100)
                                < facility_table[module].hit_percent) {
                                draw_text(game_text[228], colour, line, 220,
                                          1);
                                copy_to_screen(1);
                                play_sound(SOUND_HIT, VOLUME, MIDDLE);
                                wait_retraces(PAUSE);
                                power = facility_table[module].size;
                                craft->damage +=
                                    power / 2
                                    + (unsigned short)random_upto(power);
                                if (craft->damage
                                    > unit_kind_table[craft->kind]
                                          .damage_capacity) {
                                    line += LINE_STEP;
                                    draw_text(game_text[229], colour, line,
                                              16, 1);
                                    copy_to_screen(1);
                                    play_sound(SOUND_EXPLOSION, VOLUME,
                                               MIDDLE);
                                    wait_retraces(SHORT_PAUSE);
                                    play_sound(SOUND_EXPLOSION, VOLUME,
                                               MIDDLE);
                                    wait_retraces(SHORT_PAUSE);
                                    play_sound(SOUND_EXPLOSION, VOLUME,
                                               MIDDLE);
                                    result = -1;
                                    /* GOTO: leaves all three loops */
                                    goto finished;
                                }
                            } else {
                                draw_text(game_text[230], colour, line, 220,
                                          1);
                                copy_to_screen(1);
                                wait_retraces(PAUSE);
                            }
                            line += LINE_STEP;
                            if (line > LAST_LINE) {
                                draw_box(0, 0, 200, 320, colour);
                                line = FIRST_LINE;
                                copy_to_screen(1);
                            }
                        }
                    }
                }
            }
        }
finished:
        wait_retraces(PAUSE);
        draw_button(170, 100, 18, 120, colour, game_text[77]);
        copy_to_screen(1);
        wait_for_flag();
        while (click == 0) {
            click = poll_button_click();
        }
        if (result != -1) {
            result = craft->damage;
        }
    }
    set_palette_set(1);
    return result;
}
