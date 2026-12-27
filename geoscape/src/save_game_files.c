#include <string.h>
#include "game.h"

/*
 * @000147b0: write the game's data files into the folder dir, one file per
 * table, named dir + "/" + table name. Each table is copied from its global
 * into the save list, and the record at lease gets three words first.
 * The inter.dat file is written twice; the original does the same.
 */
void save_game_files(char *dir)
{
    char path[24]; /* folder name plus the longest file name */
    short i;

    strcpy(path, dir);
    strcat(path, "/loc.dat");
    save_block_to_file(path, location, 0x3e8);

    strcpy(path, dir);
    strcat(path, "/craft.dat");
    save_block_to_file(path, craftlist, 0x1450);

    strcpy(path, dir);
    strcat(path, "/soldier.dat");
    save_block_to_file(path, soldierlist, 0x4268);

    strcpy(path, dir);
    strcat(path, "/base.dat");
    save_block_to_file(path, baselist, 0x920);

    strcpy(path, dir);
    strcat(path, "/project.dat");
    save_block_to_file(path, baseprojects, 0x900);

    strcpy(path, dir);
    strcat(path, "/research.dat");
    save_block_to_file(path, research_table, 0x840);

    strcpy(path, dir);
    strcat(path, "/product.dat");
    save_block_to_file(path, product_table, 0x276);

    lease[0].field_00 = globe_tilt;
    lease[1].field_00 = globe_rotation;
    lease[2].field_00 = globe_radius;

    strcpy(path, dir);
    strcat(path, "/lease.dat");
    save_block_to_file(path, lease, 0xb4);

    strcpy(path, dir);
    strcat(path, "/bprod.dat");
    save_block_to_file(path, baseproduct, 0xaf0);

    strcpy(path, dir);
    strcat(path, "/transfer.dat");
    save_block_to_file(path, transfer, 0x320);

    strcpy(path, dir);
    strcat(path, "/purchase.dat");
    save_block_to_file(path, purchase_table, 0x71c);

    strcpy(path, dir);
    strcat(path, "/missions.dat");
    save_block_to_file(path, alien_missions, 0x2a0);

    strcpy(path, dir);
    strcat(path, "/diplom.dat");
    save_block_to_file(path, diplom_table, 0x240);

    strcpy(path, dir);
    strcat(path, "/alien.dat");
    save_block_to_file(path, alien_stats, 0x5d0);

    strcpy(path, dir);
    strcat(path, "/xcom.dat");
    save_block_to_file(path, xcom_stats, 0x5d0);

    strcpy(path, dir);
    strcat(path, "/up.dat");
    save_block_to_file(path, up_table, 0x570);

    strcpy(path, dir);
    strcat(path, "/facil.dat");
    save_block_to_file(path, facility_table, 0x110);

    strcpy(path, dir);
    strcat(path, "/astore.dat");
    save_block_to_file(path, alienstore, 0x258);

    strcpy(path, dir);
    strcat(path, "/aknow.dat");
    save_block_to_file(path, alienknowledge, 0x1ef);

    strcpy(path, dir);
    strcat(path, "/xbases.dat");
    save_block_to_file(path, xbase_marks, 0x30);

    strcpy(path, dir);
    strcat(path, "/zonal.dat");
    save_block_to_file(path, zonal_data, 0xc);

    strcpy(path, dir);
    strcat(path, "/acts.dat");
    save_block_to_file(path, acts_data, 0x54);

    strcpy(path, dir);
    strcat(path, "/inter.dat");
    save_block_to_file(path, interdata, 0x238);

    strcpy(path, dir);
    strcat(path, "/inter.dat");
    save_block_to_file(path, interdata, 0x238);

    uiglob_data[0] = next_detect_id;
    uiglob_data[1] = next_terror_site_id;
    uiglob_data[2] = next_serial;
    uiglob_data[3] = link_count;
    uiglob_data[4] = months_elapsed;
    uiglob_data[5] = next_location_value;
    uiglob_data[6] = next_unit_id[0];
    uiglob_data[7] = DAT_00061dfe;
    uiglob_data[8] = DAT_00061e00;
    uiglob_data[9] = DAT_00061e02;
    uiglob_data[10] = DAT_00061e04;
    uiglob_data[11] = game_year;

    for (i = 0; i < 12; i++) {
        saved_research[i] = monthly_research_points[i];
    }
    saved_funds = funds;
    for (i = 0; i < 12; i++) {
        saved_purchases[i] = monthly_purchases[i];
    }
    for (i = 0; i < 12; i++) {
        DAT_0006b954[i] = monthly_costs[i];
    }
    for (i = 0; i < 12; i++) {
        DAT_0006b984[i] = month_end_funds[i];
    }
    count_slot_kinds();
    iglob_data[0] = game_month;
    iglob_data[1] = week_day;
    iglob_data[2] = game_day;
    iglob_data[3] = game_hour;
    iglob_data[4] = minutes;
    iglob_data[5] = seconds;
    iglob_data[6] = hidden_flying;
    iglob_data[7] = slots_at_work;
    iglob_data[8] = units_timed_out;
    iglob_data[9] = units_timing;
    iglob_data[10] = units_to_restock;
    iglob_data[11] = slots_flying;
    iglob_data[12] = slots_on_mission;
    iglob_data[13] = hidden_site_count;
    iglob_data[14] = geoscape_music;
    iglob_data[15] = difficulty;

    strcpy(path, dir);
    strcat(path, "/uiglob.dat");
    save_block_to_file(path, uiglob_data, 0x30);

    strcpy(path, dir);
    strcat(path, "/liglob.dat");
    save_block_to_file(path, &saved_funds, 0x94);

    strcpy(path, dir);
    strcat(path, "/iglob.dat");
    save_block_to_file(path, iglob_data, 0x3c);
}
