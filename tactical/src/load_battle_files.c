#include <string.h>

#include "game.h"

/* The original expands strcpy in place. */
#pragma intrinsic(strcpy)

#define SLOT_COUNT 170

/*
 * @0001e870: set up the file directory name, then read the data files of the
 * battle into their buffers and mark every key slot free.
 */
void load_battle_files(void)
{
    short i;

    strcpy(data_dir, dir_arg);
    load_buffer = read_file_in_full("ufograph/tac00.scr");
    title_loaded = 1;
    x1_pictures = read_file_in_full("ufograph/x1.pck");
    x1_table = read_file_in_full("ufograph/x1.tab");
    item_kinds = read_file_in_full("geodata/obdata.dat");
    for (i = 0; i < SLOT_COUNT; i++) {
        key_slots[i].kind = -1;
    }
    handob_pck = read_file_in_full("units/handob.pck");
    handob_tab = read_file_in_full("units/handob.tab");
    floorob_pictures = read_file_in_full("units/floorob.pck");
    floorob_table = read_file_in_full("units/floorob.tab");
    cursor_pictures = read_file_in_full("ufograph/cursor.pck");
    cursor_table = read_file_in_full("ufograph/cursor.tab");
    small_font = read_file_in_full("geodata/smallset.dat");
    big_glyphs = read_file_in_full("geodata/biglets.dat");
    hit_pictures = read_file_in_full("ufograph/hit.pck");
    hit_table = read_file_in_full("ufograph/hit.tab");
    loftemp_records = read_file_in_full("geodata/loftemps.dat");
    spicon_bitmaps = read_file_in_full("ufograph/spicons.dat");
}
