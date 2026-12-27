#include <string.h>
#include "game.h"

#pragma intrinsic(strcpy, strcat)

/*
 * @0002d510: load the files of a battle map from the directory name:
 * the terrain tables, the unit and object records, the map itself with its
 * three byte planes and the geodata header, whose words are then copied into
 * the globals of the battle (map size, counts, options). The file names are
 * the directory, a slash and the name; the prefix data_dir is emptied
 * first.
 */
void load_battle_map_files(char *name)
{
    char path[24];

    data_dir[0] = 0;
    strcpy(path, name);
    strcat(path, "/smokbit.dat");
    load_data_file(smoke_bitmap, path);
    strcpy(path, name);
    strcat(path, "/smokref.dat");
    load_data_file(cell_marks, path);
    strcpy(path, name);
    strcat(path, "/misdata.dat");
    load_data_file(&mission_state, path);
    strcpy(path, name);
    strcat(path, "/map.dat");
    map = read_file_in_full(path);
    strcpy(path, name);
    strcat(path, "/sourcemp.dat");
    source_map = read_file_in_full(path);
    strcpy(path, name);
    strcat(path, "/termp.dat");
    source_map_2 = read_file_in_full(path);
    strcpy(path, name);
    strcat(path, "/seemap.dat");
    seemap = read_file_in_full(path);
    strcpy(path, name);
    strcat(path, "/routes.dat");
    load_data_file(route_records, path);
    strcpy(path, name);
    strcat(path, "/unitpos.dat");
    load_data_file(entries, path);
    strcpy(path, name);
    strcat(path, "/unitref.dat");
    load_data_file(battle_units, path);
    strcpy(path, name);
    strcat(path, "/obpos.dat");
    load_data_file(key_slots, path);
    strcpy(path, name);
    strcat(path, "/bglob.dat");
    load_data_file(bglob_header, path);
    strcpy(path, name);
    strcat(path, "/wglob.dat");
    load_data_file(wglob_header, path);
    strcpy(path, name);
    strcat(path, "/geodata.dat");
    load_data_file(geodata_block, path);
    light_open = bglob_header[0];
    light_roofed = bglob_header[1];
    turn_count = wglob_header[0];
    turn_number = wglob_header[1];
    grid_height = wglob_header[2];
    grid_width = wglob_header[3];
    grid_levels = wglob_header[4];
    level_cells = wglob_header[5];
    floor_level = wglob_header[6];
    route_count = wglob_header[7];
    next_mcd_index = wglob_header[8];
    lost_side1_count = wglob_header[9];
    lost_side0_count = wglob_header[10];
    lost_side0_group_count = wglob_header[11];
    lost_side1_points = wglob_header[12];
    lost_side0_points = wglob_header[13];
    others_lost_count = wglob_header[14];
    DAT_00073a8a = wglob_header[15];
    scroll_speed = wglob_header[16];
    move_speed = wglob_header[17];
    xcom_move_speed = wglob_header[18];
    alien_move_speed = wglob_header[19];
    fire_speed = wglob_header[20];
    scroll_type = wglob_header[21];
}
