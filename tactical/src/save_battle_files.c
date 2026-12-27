#include <string.h>
#include "game.h"

/*
 * @0002cbe0: write the battle state into the save folder `name`
 * (for example "game_3"). First the 26 geoscape files are copied from the
 * folder missdat through the screen buffer; then the battle's own blocks are
 * written one by one: terrain, smoke, routes, units and the globals.
 */
void save_battle_files(char *name)
{
    char path[28];
    char file[25];
    char dir[25] = "missdat";

    char names[26][14] = {
        "/loc.dat",
        "/craft.dat",
        "/soldier.dat",
        "/base.dat",
        "/project.dat",
        "/research.dat",
        "/product.dat",
        "/lease.dat",
        "/bprod.dat",
        "/transfer.dat",
        "/purchase.dat",
        "/missions.dat",
        "/diplom.dat",
        "/alien.dat",
        "/xcom.dat",
        "/up.dat",
        "/facil.dat",
        "/astore.dat",
        "/aknow.dat",
        "/xbases.dat",
        "/zonal.dat",
        "/acts.dat",
        "/uiglob.dat",
        "/liglob.dat",
        "/iglob.dat",
        "/inter.dat"
    };
    long size;
    short i;

    for (i = 0; i < 26; i++) {
        strcpy(file, dir);
        strcat(file, names[i]);
        size = read_data_file(screen, file);
        strcpy(path, name);
        strcat(path, names[i]);
        save_block_to_file(path, screen, size);
    }
    clear_screen(1);
    strcpy(path, name);
    strcat(path, "/geodata.dat");
    save_block_to_file(path, geodata_block, 92);
    strcpy(path, name);
    strcat(path, "/smokbit.dat");
    save_block_to_file(path, smoke_bitmap, 1250);
    strcpy(path, name);
    strcat(path, "/smokref.dat");
    save_block_to_file(path, cell_marks, 3600);
    strcpy(path, name);
    strcat(path, "/misdata.dat");
    save_block_to_file(path, &mission_state, sizeof(mission_state));
    strcpy(path, name);
    strcat(path, "/map.dat");
    save_block_to_file(path, map, level_cells * grid_levels * 4);
    strcpy(path, name);
    strcat(path, "/sourcemp.dat");
    save_block_to_file(path, source_map, level_cells * grid_levels + 4);
    strcpy(path, name);
    strcat(path, "/termp.dat");
    save_block_to_file(path, source_map_2, level_cells * grid_levels + 4);
    strcpy(path, name);
    strcat(path, "/seemap.dat");
    save_block_to_file(path, seemap, level_cells * grid_levels);
    strcpy(path, name);
    strcat(path, "/routes.dat");
    save_block_to_file(path, route_records, route_count * 24);
    strcpy(path, name);
    strcat(path, "/unitpos.dat");
    save_block_to_file(path, entries, 80 * sizeof(struct entry14));
    strcpy(path, name);
    strcat(path, "/unitref.dat");
    save_block_to_file(path, battle_units, 80 * 124);
    strcpy(path, name);
    strcat(path, "/obpos.dat");
    save_block_to_file(path, key_slots, 170 * sizeof(struct key_slot));
    bglob_header[0] = light_open;
    bglob_header[1] = light_roofed;
    wglob_header[0] = turn_count;
    wglob_header[1] = turn_number;
    wglob_header[2] = grid_height;
    wglob_header[3] = grid_width;
    wglob_header[4] = grid_levels;
    wglob_header[5] = level_cells;
    wglob_header[6] = floor_level;
    wglob_header[7] = route_count;
    wglob_header[8] = next_mcd_index;
    wglob_header[9] = lost_side1_count;
    wglob_header[10] = lost_side0_count;
    wglob_header[11] = lost_side0_group_count;
    wglob_header[12] = lost_side1_points;
    wglob_header[13] = lost_side0_points;
    wglob_header[14] = others_lost_count;
    wglob_header[15] = DAT_00073a8a;
    wglob_header[16] = scroll_speed;
    wglob_header[17] = move_speed;
    wglob_header[18] = xcom_move_speed;
    wglob_header[19] = alien_move_speed;
    wglob_header[20] = fire_speed;
    wglob_header[21] = scroll_type;
    strcpy(path, name);
    strcat(path, "/bglob.dat");
    save_block_to_file(path, bglob_header, 2);
    strcpy(path, name);
    strcat(path, "/wglob.dat");
    save_block_to_file(path, wglob_header, 44);
}
