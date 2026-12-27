#include <string.h>
#include "game.h"

/*
 * @00015550: read the game's data files from the folder dir, one file per
 * table, named dir + "/" + table name (the mirror of save_game_files), then
 * copy the values of uiglob.dat, liglob.dat and iglob.dat back to the
 * globals and mark the records by their code.
 */
void load_game_files(char *dir)
{
    char path[24]; /* folder name plus the longest file name */
    short i;

    data_dir[0] = 0;
    strcpy(path, dir);
    strcat(path, "/loc.dat");
    load_data_file(location, path);

    strcpy(path, dir);
    strcat(path, "/craft.dat");
    load_data_file(craftlist, path);

    strcpy(path, dir);
    strcat(path, "/soldier.dat");
    load_data_file(soldierlist, path);

    strcpy(path, dir);
    strcat(path, "/base.dat");
    load_data_file(baselist, path);

    strcpy(path, dir);
    strcat(path, "/project.dat");
    load_data_file(baseprojects, path);

    strcpy(path, dir);
    strcat(path, "/research.dat");
    load_data_file(research_table, path);

    strcpy(path, dir);
    strcat(path, "/product.dat");
    load_data_file(product_table, path);

    strcpy(path, dir);
    strcat(path, "/bprod.dat");
    load_data_file(baseproduct, path);

    strcpy(path, dir);
    strcat(path, "/transfer.dat");
    load_data_file(transfer, path);

    strcpy(path, dir);
    strcat(path, "/purchase.dat");
    load_data_file(purchase_table, path);

    strcpy(path, dir);
    strcat(path, "/lease.dat");
    load_data_file(lease, path);
    globe_tilt = lease[0].field_00;
    globe_rotation = lease[1].field_00;
    globe_radius = lease[2].field_00;
    if (globe_radius != 90 && globe_radius != 120 && globe_radius != 180
        && globe_radius != 270 && globe_radius != 450
        && globe_radius != 720) {
        globe_radius = 90;
        globe_tilt = 0;
        globe_rotation = 0;
    }

    strcpy(path, dir);
    strcat(path, "/missions.dat");
    load_data_file(alien_missions, path);

    strcpy(path, dir);
    strcat(path, "/diplom.dat");
    load_data_file(diplom_table, path);

    strcpy(path, dir);
    strcat(path, "/alien.dat");
    load_data_file(alien_stats, path);

    strcpy(path, dir);
    strcat(path, "/xcom.dat");
    load_data_file(xcom_stats, path);

    strcpy(path, dir);
    strcat(path, "/up.dat");
    load_data_file(up_table, path);

    strcpy(path, dir);
    strcat(path, "/facil.dat");
    load_data_file(facility_table, path);

    strcpy(path, dir);
    strcat(path, "/astore.dat");
    load_data_file(alienstore, path);

    strcpy(path, dir);
    strcat(path, "/aknow.dat");
    load_data_file(alienknowledge, path);

    strcpy(path, dir);
    strcat(path, "/xbases.dat");
    load_data_file(xbase_marks, path);

    strcpy(path, dir);
    strcat(path, "/zonal.dat");
    load_data_file(zonal_data, path);

    strcpy(path, dir);
    strcat(path, "/acts.dat");
    load_data_file(acts_data, path);

    strcpy(path, dir);
    strcat(path, "/uiglob.dat");
    load_data_file(uiglob_data, path);

    strcpy(path, dir);
    strcat(path, "/liglob.dat");
    load_data_file(&saved_funds, path);

    strcpy(path, dir);
    strcat(path, "/iglob.dat");
    load_data_file(iglob_data, path);

    strcpy(path, dir);
    strcat(path, "/inter.dat");
    load_data_file(interdata, path);

    next_detect_id = uiglob_data[0];
    next_terror_site_id = uiglob_data[1];
    next_serial = uiglob_data[2];
    link_count = uiglob_data[3];
    months_elapsed = uiglob_data[4];
    next_location_value = uiglob_data[5];
    next_unit_id[0] = uiglob_data[6];
    DAT_00061dfe = uiglob_data[7];
    DAT_00061e00 = uiglob_data[8];
    DAT_00061e02 = uiglob_data[9];
    DAT_00061e04 = uiglob_data[10];
    game_year = uiglob_data[11];

    for (i = 0; i < 12; i++) {
        monthly_research_points[i] = saved_research[i];
    }
    funds = saved_funds;
    for (i = 0; i < 12; i++) {
        monthly_purchases[i] = saved_purchases[i];
    }
    for (i = 0; i < 12; i++) {
        monthly_costs[i] = DAT_0006b954[i];
    }
    for (i = 0; i < 12; i++) {
        month_end_funds[i] = DAT_0006b984[i];
    }
    game_month = iglob_data[0];
    week_day = iglob_data[1];
    game_day = iglob_data[2];
    game_hour = iglob_data[3];
    minutes = iglob_data[4];
    seconds = iglob_data[5];
    hidden_flying = iglob_data[6];
    slots_at_work = iglob_data[7];
    units_timed_out = iglob_data[8];
    units_timing = iglob_data[9];
    units_to_restock = iglob_data[10];
    slots_flying = iglob_data[11];
    slots_on_mission = iglob_data[12];
    hidden_site_count = iglob_data[13];
    geoscape_music = iglob_data[14];
    difficulty = iglob_data[15];
    mark_records_by_code();
}
