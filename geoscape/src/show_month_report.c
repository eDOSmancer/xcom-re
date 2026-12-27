#include <string.h>

#include "game.h"

#pragma intrinsic(strcpy, strcat) /* the original expands both inline (-oi) */

#define FIRST_YEAR 1999
#define COUNTRIES 16
#define CELLS 31                /* totals of a month: 16 places, 15 regions */
#define FIRST_REGION_CELL 16
#define SLOTS 50
#define BASES 8
#define GRID 6
#define SOLDIERS 250
#define REGION_TRIES 40

#define SLOT_BASE 3
#define SLOT_CRAFT 2
#define SLOT_ALIEN_BASE 4
#define FACILITY_KINDS 17
#define CRAFT_SKYRANGER 0
#define CRAFT_INTERCEPTOR 3

#define TITLE_COLOUR 240
#define TEXT_COLOUR 139
#define TEXT_WIDTH 310
#define LINE_GAP 2

/*
 * @000231c0: the end of a month: new missions of the aliens, what the 16
 * countries pay from now on, the cost of the bases, craft and people, and
 * then the report: rating, countries that are pleased, displeased or have
 * signed a pact, and the change of the funds. After it a hidden alien base
 * may be found. In the first month of the game nothing is shown.
 *
 * `amount` holds every sum of money, the number of soldiers and the rating.
 * Which uses share one variable, and the order of the declarations, were
 * found by search, so they are inferred: `m` is the step of the game's
 * progress and counts the soldiers; `n` is the number of a text and counts
 * the countries in two loops; `module` also counts the pleased countries
 * written so far, and the countries in the last loop.
 */
void show_month_report(void)
{
    short place;
    struct diplom_rec *country;
    struct soldier_rec *soldier;
    short limit;
    int amount;
    char text[400];
    short alien_points;
    int alien_total;
    short written;
    short j;
    int own_total;
    struct base_rec *base;
    short pleased;
    short leaving;
    int own_share;
    short region;
    int percent;
    char message[100];
    short i;
    short last_month;
    int alien_share;
    short craft;
    short displeased;
    short translated;
    short k;
    struct slot_entry *slot;
    int alien_score;
    short own_points;
    short module;
    short claimer;
    int own_score;
    short n;
    short m;
    int change;

    pleased = 0;
    country = diplom_table;
    load_background_picture(13);
    displeased = 0;
    leaving = 0;
    alien_score = own_score = 0;
    load_palette_set(4);
    if (game_year != FIRST_YEAR || game_month != 0) {
        start_random_mission();
        if (months_elapsed > 5) {
            start_random_mission();
        }
        if (months_elapsed >= 14 - difficulty || research_table[57].bit_0a) {
            slot = location;
            for (i = 0; i < SLOTS; i++) {
                if (slot->kind == SLOT_BASE) {
                    region = find_region(slot->longitude, slot->latitude);
                    if (alien_missions[region].part[6].claim_state == -1) {
                        alien_missions[region].part[6].claim_state = 0;
                        alien_missions[region].part[6].units_spawned = 0;
                        alien_missions[region].part[6].progress = 5;
                        alien_missions[region].part[6].claimed_by =
                            random_upto(4);
                        break;
                    }
                }
                slot++;
            }
        }
    }

    m = 0;
    if (months_elapsed >= 1) {
        m = 1;
    }
    if (months_elapsed >= 3) {
        m = 2;
    }
    if (months_elapsed >= 6) {
        m = 3;
    }
    if (months_elapsed >= 9) {
        m = 4;
    }
    claimer = part5_claimers[m][random_upto(9)];
    for (j = 0; j < REGION_TRIES; j++) {
        region = random_upto(10);
        if (region != 1 && region != 2
            && alien_missions[region].part[5].claim_state == -1) {
            alien_missions[region].part[5].claim_state = 0;
            alien_missions[region].part[5].units_spawned = 0;
            alien_missions[region].part[5].progress = 5;
            alien_missions[region].part[5].claimed_by = claimer;
            break;
        }
    }

    last_month = game_month - 1;
    if (last_month == -1) {
        last_month = 11;
    }
    for (k = FIRST_REGION_CELL; k < CELLS; k++) {
        own_score += xcom_stats[last_month][k];
        alien_score += alien_stats[last_month][k];
    }
    own_score += monthly_research_points[last_month];
    if (game_year != FIRST_YEAR || game_month != 0) {
        monthly_research_points[last_month] += 400;
    }

    alien_share = alien_score / 20;
    own_share = own_score / 10;
    for (k = 0; k < COUNTRIES; k++) {
        amount = country->month[last_month] * 1000;
        funds += amount;
        if (game_year == FIRST_YEAR && game_month == 0) {
            country->month[game_month] = country->month[last_month];
        } else {
            country->funding_change = 0;
            if (country->in_project != 0) {
                if (country->is_leaving == 0) {
                    percent = random_upto(15) + 5;
                    amount = percent * country->month[last_month] / 100;
                    alien_total = alien_stats[last_month][k];
                    alien_total += alien_share;
                    alien_points = alien_total;
                    own_total = xcom_stats[last_month][k] + own_share;
                    own_points = own_total;

                    if (alien_points > own_points + 30) {
                        if (random_upto(alien_points) > own_points
                            && amount != 0) {
                            displeased++;
                            country->funding_change = amount;
                            country->funding_change = -amount;
                        }
                    } else if (own_points > alien_points + 30) {
                        if (random_upto(own_points) > alien_points) {
                            if (country->month[last_month] + amount
                                > country->limit) {
                                amount = country->limit
                                         - country->month[last_month];
                            }
                            country->funding_change = amount;
                            if (amount != 0) {
                                pleased++;
                            }
                        }
                    }
                    country->month[game_month] = amount;
                } else {
                    country->funding_change = country->month[last_month];
                    country->funding_change = -country->funding_change;
                    leaving++;
                    country->in_project = 0;
                }
                country->month[game_month] =
                    country->month[last_month] + country->funding_change;
            } else {
                country->month[game_month] = country->in_project;
            }
        }
        country++;
    }
    for (k = 0; k < CELLS; k++) {
        alien_stats[game_month][k] = 0;
        xcom_stats[game_month][k] = 0;
    }

    monthly_costs[last_month] = 0;
    monthly_research_points[game_month] = 0;
    base = baselist;
    for (i = 0; i < BASES; i++) {
        if (!base->unused) {
            for (k = 0; k < GRID; k++) {
                for (j = 0; j < GRID; j++) {
                    if (base->module[k][j] != 0xff
                        && base->days_left[k][j] == 0) {
                        module = base->module[k][j];
                        if (module < FACILITY_KINDS) {
                            amount = facility_table[module].upkeep;
                            funds -= amount * 1000;
                            monthly_costs[last_month] += amount * 1000;
                        }
                    }
                }
            }
            amount = base->engineers;
            amount *= 25000;
            funds -= amount;
            monthly_costs[last_month] += amount;
            amount = base->scientists;
            amount *= 30000;
            funds -= amount;
            monthly_costs[last_month] += amount;
        }
        base++;
    }
    for (k = 0; k < SLOTS; k++) {
        if (location[k].kind == SLOT_CRAFT) {
            craft = location[k].unit;
            if (craftlist[craft].kind == CRAFT_SKYRANGER) {
                funds -= 500000;
                monthly_costs[last_month] += 500000;
            }
            if (craftlist[craft].kind == CRAFT_INTERCEPTOR) {
                funds -= 600000;
                monthly_costs[last_month] += 600000;
            }
        }
    }
    amount = 0;
    soldier = soldierlist;
    for (m = 0; m < SOLDIERS; m++) {
        if (soldier->rank != -1) {
            amount++;
        }
        soldier++;
    }
    amount *= 20000;
    funds -= amount;
    monthly_costs[last_month] += amount;
    monthly_purchases[last_month] += monthly_costs[last_month];
    monthly_purchases[game_month] = 0;
    month_end_funds[game_month] = funds;

    if (game_year != FIRST_YEAR || game_month != 0) {
        total_own_score += own_score;
        for (k = FIRST_REGION_CELL; k < CELLS; k++) {
            alien_region_total += alien_stats[last_month][k];
        }
        amount = own_score - alien_score;
        amount += 400;

        draw_box(0, 0, 200, 320, TITLE_COLOUR);
        translated = settings.language != 0;
        draw_text(game_text[705], TITLE_COLOUR, 8, 16, translated);
        draw_text(game_text[706], TITLE_COLOUR, 24, 16, 1);
        draw_text(game_text[627 + last_month], TEXT_COLOUR, 32, -1, 1);
        text_x += 6;
        print_decimal(game_year, TEXT_COLOUR, text_x, 1);
        draw_text(game_text[719], TITLE_COLOUR, 24, 125, 1);
        print_decimal(amount, TEXT_COLOUR, text_x, 1);

        limit = difficulty * 100 - 900;
        n = 0;
        if (amount > limit - 300) {
            n = 1;
        }
        if (amount > limit) {
            n = 2;
        }
        if (amount > 0) {
            n = 3;
        }
        if (amount > 500) {
            n = 4;
        }
        text_x += 4;
        draw_text(game_text[699 + n], TITLE_COLOUR, 24, -1, 1);

        n = 709;
        if (amount > limit) {
            n = 707;
        }
        if (amount > 500) {
            n = 708;
        }
        if (was_below_limit != 0 && amount <= limit) {
            n = 710;
            leaving = pleased = displeased = 0;
            main_loop_done = 1;
        }
        was_below_limit = amount <= limit;
        text_end_y = 40;
        text_wrap_width = TEXT_WIDTH;
        draw_text(game_text[n], TEXT_COLOUR, 40, 16, 1);
        if (main_loop_done == 0) {
            if (funds < -1000000) {
                n = 721;
                if (debt_warned != 0) {
                    n = 710;
                    leaving = pleased = displeased = 0;
                    main_loop_done = 1;
                }
                text_end_y += LINE_GAP;
                text_wrap_width = TEXT_WIDTH;
                draw_text(game_text[n], TEXT_COLOUR, text_end_y, 16, 1);
                debt_warned = 1;
            } else {
                debt_warned = 0;
            }
        }

        module = 0;
        text_end_y += LINE_GAP;
        text[0] = 0;
        if (pleased != 0) {
            for (i = 0; i < COUNTRIES; i++) {
                if (diplom_table[i].funding_change > 0) {
                    strcat(text, game_text[diplom_table[i].name]);
                    module++;
                    if (module < pleased - 1) {
                        strcat(text, ", ");
                    }
                    if (module == pleased - 1) {
                        strcat(text, game_text[713]);
                    }
                }
            }
            if (pleased > 1) {
                strcat(text, game_text[712]);
            } else {
                strcat(text, game_text[711]);
            }
            text_wrap_width = TEXT_WIDTH;
            draw_text(text, TEXT_COLOUR, text_end_y, 16, 1);
        }

        text_end_y += LINE_GAP;
        written = 0;
        text[0] = 0;
        if (displeased != 0) {
            for (i = 0; i < COUNTRIES; i++) {
                if (diplom_table[i].is_leaving == 0
                    && diplom_table[i].funding_change < 0) {
                    strcat(text, game_text[diplom_table[i].name]);
                    written++;
                    if (written < displeased - 1) {
                        strcat(text, ", ");
                    }
                    if (written == displeased - 1) {
                        strcat(text, game_text[713]);
                    }
                }
            }
            if (displeased > 1) {
                strcat(text, game_text[715]);
            } else {
                strcat(text, game_text[714]);
            }
            text_wrap_width = TEXT_WIDTH;
            draw_text(text, TEXT_COLOUR, text_end_y, 16, 1);
        }

        text_end_y += LINE_GAP;
        written = 0;
        text[0] = 0;
        if (leaving != 0) {
            for (n = 0; n < COUNTRIES; n++) {
                if (diplom_table[n].is_leaving != 0) {
                    strcat(text, game_text[diplom_table[n].name]);
                    written++;
                    if (written < leaving - 1) {
                        strcat(text, ", ");
                    }
                    if (written == leaving - 1) {
                        strcat(text, game_text[713]);
                    }
                }
            }
            if (leaving > 1) {
                strcat(text, game_text[718]);
            } else {
                strcat(text, game_text[717]);
            }
            text_wrap_width = TEXT_WIDTH;
            draw_text(text, TEXT_COLOUR, text_end_y, 16, 1);
        }

        change = 0;
        for (n = 0; n < COUNTRIES; n++) {
            change += diplom_table[n].funding_change;
        }
        change *= 1000;
        draw_text(game_text[720], TITLE_COLOUR, 32, 16, 1);
        if (change > 0) {
            draw_text("+", TEXT_COLOUR, 32, -1, 1);
        }
        print_decimal(change, TEXT_COLOUR, text_x, 1);
        draw_button(180, 135, 12, 50, TEXT_COLOUR, game_text[77]);
        copy_to_screen(1);
        wait_for_flag();
        while (poll_button_click() == 0) {
        }
        if (main_loop_done == 1) {
            show_screen_set(1);
        }
        if (main_loop_done == 0) {
            psi_lab_screen();
        }

        if (random_upto(100) <= 20 && main_loop_done == 0) {
            for (j = 0; j < SLOTS; j++) {
                if (location[j].kind == SLOT_ALIEN_BASE
                    && location[j].is_hidden) {
                    location[j].is_hidden = 0;
                    hidden_site_count--;
                    draw_box(0, 0, 200, 320, TITLE_COLOUR);
                    text_centre_x = 160;
                    text_wrap_width = 300;
                    strcpy(message, game_text[919]);
                    place = find_place(location[j].longitude,
                                       location[j].latitude);
                    region = find_region(location[j].longitude,
                                         location[j].latitude);
                    if (place != -1) {
                        strcat(message, game_text[602 + place]);
                        strcat(message, ",");
                        strcat(message, game_text[544 + region]);
                    } else {
                        text_centre_x = 160;
                        strcat(message, game_text[544 + region]);
                    }
                    if (settings.language == 1) {
                        strcat(message, " entdeckt");
                    }
                    text_centre_x = 160;
                    text_wrap_width = 300;
                    draw_text(message, TITLE_COLOUR, 60, 16, 0);
                    draw_button(180, 135, 12, 50, TEXT_COLOUR, game_text[77]);
                    copy_to_screen(1);
                    wait_for_flag();
                    while (poll_button_click() == 0) {
                    }
                    break;
                }
            }
        }
        if (main_loop_done == 0) {
            redraw_needed = 1;
        }
    }
    for (module = 0; module < COUNTRIES; module++) {
        diplom_table[module].is_leaving = 0;
    }
    time_steps_left = 1;
    months_elapsed++;
    time_scale = 1;
}
