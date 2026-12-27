#include "game.h"

#define MONTHS 12
#define DAYS 31
#define BASES 8
#define RESEARCH_PROJECTS 96
#define PRODUCTS 35
#define ARTICLES 116
#define COUNTRIES 16
#define SLOTS 50
#define SOLDIERS 250
#define LEASES 30
#define TRANSFERS 100
#define RACES 5
#define ACTIVITIES 7
#define LINKS 4
#define START_SOLDIERS 8

/*
 * @00022340: puts all data of the campaign into the state of a new game:
 * 1 January 1999, 12 o'clock, empty tables, one base with one transport
 * craft, two interceptors and eight soldiers.
 */
void start_new_game(void)
{
    short k;
    short i;
    short b;
    short n;
    short j;

    link_sound_on = 0;
    DAT_0006a958 = 0;
    text_centre_x = 0;
    text_wrap_width = 0;
    text_centre_y = 0;
    pending_action = 4;
    next_detect_id = 1;
    next_terror_site_id = 1;
    next_serial = 1;
    next_location_value = 1;
    next_unit_id[0] = 1;
    DAT_00061dfe = 1;
    DAT_00061e00 = 1;
    DAT_00061e02 = 1;
    DAT_00061e04 = 1;
    box_count = 0;
    game_year = 1999;
    game_month = 0;
    week_day = 5;
    game_day = 1;
    game_hour = 12;
    minutes = 0;
    seconds = 0;
    thousands_gap = 1;
    for (i = 0; i < MONTHS; i++) {
        monthly_research_points[i] = 0;
    }
    for (i = 0; i < MONTHS; i++) {
        monthly_purchases[i] = 0;
    }
    for (i = 0; i < MONTHS; i++) {
        monthly_costs[i] = 0;
    }
    for (i = 0; i < MONTHS; i++) {
        month_end_funds[i] = 0;
    }
    hidden_flying = 0;
    slots_at_work = 0;
    units_timed_out = 0;
    units_timing = 0;
    units_to_restock = 0;
    slots_flying = 0;
    slots_on_mission = 0;
    hidden_site_count = 0;
    for (i = 0; i < RESEARCH_PROJECTS; i++) {
        research_table[i].bit_12 = research_table[i].bit_0e;
        research_table[i].bit_0a = 0;
    }
    for (i = 0; i < 16; i++) {
        mission_state.item_known[i] = 0;
    }
    for (i = 0; i < PRODUCTS; i++) {
        product_table[i].flag_10 = product_table[i].unk_0f;
    }
    for (i = 0; i < 17; i++) {
        facility_table[i].buildable = 1 - facility_table[i].bit_3;
    }
    for (i = 0; i < COUNTRIES; i++) {
        diplom_table[i].in_project = 3;
        diplom_table[i].is_leaving = 0;
        diplom_table[i].funding_change = 0;
        for (j = 0; j < MONTHS; j++) {
            diplom_table[i].month[j] = 0;
        }
    }
    for (i = 0; i < MONTHS; i++) {
        for (j = 0; j < DAYS; j++) {
            alien_stats[i][j] = 0;
            xcom_stats[i][j] = 0;
        }
    }
    for (i = 0; i < ARTICLES; i++) {
        up_table[i].listed = up_table[i].bit_0;
    }
    for (i = 0; i < BASES; i++) {
        xbase_marks[i].found = 0;
        xbase_marks[i].slot = 0;
    }
    links_waiting = 0;
    link_count = 0;
    total_own_score = 0;
    alien_region_total = 0;
    time_scale = 1;
    was_below_limit = 0;
    funds = 0;
    debt_warned = 0;
    main_loop_done = 0;
    months_elapsed = 0;
    for (b = 0; b < SLOTS; b++) {
        location[b].kind = 0;
        location[b].transfer_state = 0;
    }
    for (i = 0; i < SLOTS; i++) {
        craftlist[i].kind = -1;
    }
    for (i = 0; i < SOLDIERS; i++) {
        soldierlist[i].rank = -1;
        soldierlist[i].transfer_base = 0;
    }
    for (i = 0; i < BASES; i++) {
        baselist[i].name[0] = '\0';
        baselist[i].unused = 1;
    }
    for (i = 0; i < LEASES; i++) {
        lease[i].field_00 = 0;
    }
    for (i = 0; i < MONTHS; i++) {
        for (j = 0; j < 7; j++) {
            alien_missions[i].part[j].claim_state = -1;
            alien_missions[i].part[j].units_spawned = 0;
            alien_missions[i].part[j].progress = 0;
        }
    }
    for (i = 0; i < BASES; i++) {
        for (j = 0; j < RESEARCH_PROJECTS; j++) {
            baseprojects[i].scientists[j] = 0;
            baseprojects[i].entry[j] = 0;
        }
    }
    for (i = 0; i < BASES; i++) {
        for (j = 0; j < PRODUCTS; j++) {
            baseproduct[i].hours_left[j] = 0;
            baseproduct[i].engineers[j] = 0;
            baseproduct[i].ordered[j] = 0;
            baseproduct[i].made[j] = 0;
        }
    }
    for (i = 0; i < TRANSFERS; i++) {
        transfer[i].quantity = 0;
    }
    for (i = 0; i < SLOTS; i++) {
        alienstore[i].first = 0;
        alienstore[i].field_0b = 0;
    }
    for (i = 0; i < RACES; i++) {
        for (j = 0; j < MONTHS; j++) {
            for (k = 0; k < ACTIVITIES; k++) {
                alienknowledge[i].field_00[j][k] = 0;
            }
        }
        for (j = 0; j < 7; j++) {
            alienknowledge[i].field_5c[j] = 0;
        }
        for (j = 0; j < 8; j++) {
            alienknowledge[i].field_54[j] = 0;
        }
    }
    for (i = 0; i < LINKS; i++) {
        interdata[i].flag = 1;
    }
    baselist[0] = first_base;
    screen_pick = 0;
    location->kind = 3;
    pending_action = 4;
    spawn_unit(0, 0);
    spawn_unit(3, 0);
    spawn_unit(3, 0);
    for (i = 0; i < 55; i++) {
        craftlist[0].carried_items[i] = first_craft_items[i];
        craftlist[1].carried_items[i] = 0;
        craftlist[2].carried_items[i] = 0;
    }
    location->kind = 0;
    location->unit = 0;
    craftlist[1].weapon_1 = 0;
    craftlist[1].rounds_1 = 6;
    craftlist[1].weapon_2 = 2;
    craftlist[1].rounds_2 = 200;
    units_timed_out = 0;
    craftlist[2].weapon_1 = 0;
    craftlist[2].rounds_1 = 6;
    craftlist[0].fuel = unit_kind_table[0].fuel_capacity;
    craftlist[0].work_state = 0;
    craftlist[2].weapon_2 = 2;
    craftlist[1].work_state = 0;
    craftlist[2].work_state = 0;
    craftlist[1].fuel = unit_kind_table[3].fuel_capacity;
    craftlist[2].fuel = unit_kind_table[3].fuel_capacity;
    craftlist[2].rounds_2 = 200;
    for (i = 0; i < START_SOLDIERS; i++) {
        n = make_soldier();
        soldierlist[n].base = 0;
        soldierlist[n].craft = 1;
    }
    for (i = 0; i < MONTHS; i++) {
        zonal_data[i] = initial_zonal_data[i];
        for (n = 0; n < 7; n++) {
            acts_data[i][n] = initial_acts_data[i][n];
        }
    }
}
