#include <string.h>
#include "game.h"

#pragma intrinsic(strcpy, strcat)

/*
 * @0001ed90: when the mode changes, load the files of the new mode into the
 * file buffer at file_buffer and remember where each one starts. The file
 * names are built from the prefix in data_dir; the last name is built
 * from the mode of the current unit. Sets loaded_mode to the mode.
 */
void load_mode_files(short mode)
{
    char *buf;
    char *next;

    strcpy(data_dir, dir_arg);
    if (loaded_mode == mode) {
        return;
    }
    /* The original has a jump table for the old mode with no code in it. */
    switch (loaded_mode) {
    case 6:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    default:
        break;
    }
    switch (mode) {
    case 1:
        store_padded_file_length("ufograph/icons.pck");
        load_data_file(file_buffer, "ufograph/icons.pck");
        buf = file_buffer;
        icons_picture = buf;
        next = last_file_length + buf;
        store_padded_file_length("ufograph/smoke.pck");
        load_data_file(next, "ufograph/smoke.pck");
        smoke_pictures = next;
        next += last_file_length;
        store_padded_file_length("ufograph/smoke.tab");
        load_data_file(next, "ufograph/smoke.tab");
        smoke_table = next;
        break;
    case 2:
        store_padded_file_length("ufograph/scanbord.pck");
        load_data_file(file_buffer, "ufograph/scanbord.pck");
        buf = file_buffer;
        scanbord_picture = buf;
        next = buf + last_file_length;
        store_padded_file_length("geodata/scang.dat");
        load_data_file(next, "geodata/scang.dat");
        scang_tiles = next;
        break;
    case 3:
        load_data_file(load_buffer, "ufograph/unibord.pck");
        unibord_pck = load_buffer;
        title_loaded = 0;
        break;
    case 4:
        load_data_file(load_buffer, "ufograph/detbord2.pck");
        detbord2_pck = load_buffer;
        title_loaded = 0;
        store_padded_file_length("ufograph/detbord.pck");
        load_data_file(file_buffer, "ufograph/detbord.pck");
        buf = file_buffer;
        detbord_pck = buf;
        next = last_file_length + buf;
        store_padded_file_length("ufograph/detblob.dat");
        load_data_file(next, "ufograph/detblob.dat");
        detblob_tiles = next;
        break;
    case 5:
        load_data_file(load_buffer, "ufograph/medibord.pck");
        title_loaded = 0;
        medibord_picture = load_buffer;
        load_data_file(file_buffer, "ufograph/medibits.dat");
        medibits = file_buffer;
        break;
    case 6: {
        char name[35] = "ufograph/man_";
        char digit[2] = "0";

        digit[0] = '0' + file_name_digit;
        strcat(name, digit);
        if (file_name_digit < 2) {
            if (current_unit->is_female != 0) {
                strcat(name, "f");
            } else {
                strcat(name, "m");
            }
            digit[0] = '0' + current_unit->sprite_no;
            strcat(name, digit);
        }
        strcat(name, ".spk");
        if (tactical_screen_loaded == 0) {
            load_data_file(load_buffer, "ufograph/tac01.scr");
            tactical_screen_loaded = 1;
            title_loaded = 0;
        }
        store_padded_file_length("units/bigobs.pck");
        load_data_file(file_buffer, "units/bigobs.pck");
        buf = file_buffer;
        bigobs_pictures = buf;
        next = buf + last_file_length;
        store_padded_file_length("units/bigobs.tab");
        load_data_file(next, "units/bigobs.tab");
        bigobs_table = next;
        next += last_file_length;
        store_padded_file_length(name);
        load_data_file(next, name);
        man_picture = next;
        break;
    }
    }
    loaded_mode = mode;
}
