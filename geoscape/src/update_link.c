#include "game.h"

#define WEAPONS 2
#define SHOTS 15             /* shots of one weapon that can be on the way */
#define BEAM_WEAPON 4        /* weapon kinds from here on */
#define NO_RANGE 0x230

/*
 * play_sound takes a short, but this file passes its first argument as an
 * int, unconverted: it was probably compiled without a prototype.
 */
#define START_SOUND ((int (*)(int num, short volume, short pan))play_sound)

/*
 * @00030eb0: one tick of a link window. Moves the shots of both weapons on
 * (field_24, 0 is a free place), counts down the waits in reload_wait and,
 * while field_1a is 1 to 3, fires each weapon that is in reach and has shots
 * left (rounds_1 and rounds_2 of the craft). Then it brings the speed of
 * approach field_20 towards the wanted distance field_1e, sets that distance
 * from field_1a and the reach of the weapons, ends the link when the unit is
 * out of reach, and lets the unit shoot back (unit_turn) when it is near
 * enough.
 */
void update_link(struct link_rec *link)
{
    struct unit_rec *unit;
    short chance;
    short weapon;
    struct rec18 *weapon_rec;
    short j;
    short limit[WEAPONS];
    short count;
    short k;
    short i;
    struct unit_rec *craft;
    short step;
    struct entry_1c *info;

    craft = link->p76;
    unit = link->p86;
    info = link->p8a;
    for (i = 0; i < WEAPONS; i++) {
        weapon = link->weapon_kind[i];
        weapon_rec = link->p7e[i];
        for (j = 0; j < SHOTS; j++) {
            count = link->field_24[i][j];
            if (count != 0) {
                if (weapon < BEAM_WEAPON) {
                    count += shot_speed[weapon] + link->field_20;
                    if (count >= link->distance) {
                        shot_arrives(link, i);
                        count = 0;
                    }
                    if (count >= weapon_rec->range * 8) {
                        count = 0;
                    }
                } else {
                    if (count == 16) {
                        shot_arrives(link, i);
                    }
                    count /= 2;
                }
                link->field_24[i][j] = count;
            }
        }
    }
    if (link->reload_wait[0] != 0) {
        link->reload_wait[0]--;
    }
    if (link->reload_wait[1] != 0) {
        link->reload_wait[1]--;
    }
    if (link->anim_frame == 0 && link->field_6e == 0 && link->field_1a > 0
        && link->field_1a < 4) {
        for (i = 0; i < WEAPONS; i++) {
            weapon = link->weapon_kind[i];
            if (weapon != -1) {
                weapon_rec = link->p7e[i];
                if (link->distance / 8 <= weapon_rec->range
                    && link->reload_wait[i] == 0) {
                    if (i == 0) {
                        if (craft->rounds_1 != 0) {
                            for (j = 0; j < SHOTS; j++) {
                                if (link->field_24[0][j] == 0) {
                                    craft->rounds_1--;
                                    START_SOUND(weapon + 3, 0x3f, 0xa0);
                                    if (weapon < BEAM_WEAPON) {
                                        link->field_24[0][j] = 1;
                                    } else {
                                        link->field_24[0][j] = 16;
                                    }
                                    link->reload_wait[0] =
                                        shot_reload[weapon][link->field_1a
                                        - 1];
                                    break;
                                }
                            }
                        }
                    } else {
                        if (craft->rounds_2 != 0) {
                            for (k = 0; k < SHOTS; k++) {
                                if (link->field_24[1][k] == 0) {
                                    craft->rounds_2--;
                                    START_SOUND(weapon + 3, 0x3f, 0xa0);
                                    if (weapon < BEAM_WEAPON) {
                                        link->field_24[1][k] = 1;
                                    } else {
                                        link->field_24[1][k] = 16;
                                    }
                                    link->reload_wait[1] =
                                        shot_reload[weapon][link->field_1a
                                        - 1];
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    step = link->field_20;
    if (unit->speed_countdown == 0) {
        craft->speed = cur_craft_type->max_speed;
        if (craft->speed > unit->speed) {
            craft->speed = unit->speed;
        }
        if (unit->speed > craft->speed) {
            step = 8;
        }
    }
    link->distance += step;
    if (link->distance < link->field_1e) {
        if (link->distance > link->field_1e) {
            link->distance = link->field_1e;
        } else if (link->field_20 * 8 > link->field_1e - link->distance) {
            link->field_20--;
            if (link->field_20 == 0) {
                link->field_20 = 0; /* inferred: only the test left a trace */
            }
        } else {
            link->field_20++;
            if (link->field_20 > 4) {
                link->field_20 = 4;
            }
        }
    } else if (link->distance > link->field_1e) {
        if (link->distance < link->field_1e) {
            link->distance = link->field_1e;
        } else if (link->field_20 * 8 < link->field_1e - link->distance) {
            link->field_20++;
            if (link->field_20 == 0) {
                link->field_20 = -1;
            }
        } else {
            link->field_20--;
            if (link->field_20 < -2) {
                link->field_20 = -2;
            }
        }
    } else {
        link->field_20 = 0;
    }
    for (i = 0; i < WEAPONS; i++) {
        limit[i] = NO_RANGE;
        weapon = link->weapon_kind[i];
        if (weapon != -1) {
            weapon_rec = link->p7e[i];
            if (i == 0) {
                if (craft->rounds_1 != 0) {
                    limit[i] = weapon_rec->range * 8;
                }
            } else {
                if (craft->rounds_2 != 0) {
                    limit[i] = weapon_rec->range * 8;
                }
            }
        }
    }
    switch (link->field_1a) {
    case 0:
        link->field_1e = NO_RANGE;
        break;
    case 1:
        link->field_1e = limit[0];
        if (limit[0] == NO_RANGE || limit[1] > limit[0]) {
            link->field_1e = limit[1];
        }
        if (limit[1] == NO_RANGE) {
            link->field_1e = limit[0];
        }
        break;
    case 2:
        if (limit[0] < limit[1]) {
            link->field_1e = limit[0];
        } else {
            link->field_1e = limit[1];
        }
        break;
    case 3:
        link->field_1e = 0x40;
        break;
    case 4:
        link->field_1e = 0x278;
        break;
    }
    if (link->countdown != 0) {
        link->countdown--;
    } else if (link->field_1a == 4 && link->distance >= 0x250
               && link->anim_frame == 0) {
        link_screen_on = 0;
        link->flag = 1;
        link->p76->link = -1;
        detach_slot(link->target_slot);
    }
    if (unit->speed_countdown == 0 && link->distance > 0x3c0
            && link->anim_frame == 0) {
        link->flag = 1;
        link->p76->link = -1;
        link_screen_on = 0;
    }
    if (unit->bit_5 == 0) {
        if (unit->reload_countdown != 0) {
            unit->reload_countdown--;
        }
        unit->bit_5 = 1;
        if (unit->speed_countdown != 0 && link->field_6e == 0
            && link->anim_frame == 0) {
            unit->speed_countdown--;
            if (unit->speed_countdown == 0) {
                unit->speed = info->max_speed;
                if (cur_craft_type->max_speed < info->max_speed) {
                    link->text_id = 13;
                    link->text_steps_left = 50;
                }
            }
        }
    }
    if (link->field_6c != 0) {
        link->field_6c /= 2;
    }
    if (link->distance <= info->weapon_range && unit->reload_countdown == 0
        && link->anim_frame == 0 && link->field_6e == 0
        && link_frame == link_index) {
        chance = info->field_10 - difficulty * 2;
        link->field_6c = 16;
        unit->reload_countdown = chance + random_upto(chance);
        unit_turn(link);
    }
    link_index++;
}
