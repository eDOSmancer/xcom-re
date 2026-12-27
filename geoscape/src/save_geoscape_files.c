#include "game.h"

/* Bytes per record of each table written below. */
#define UNIPOS_RECORD 14
#define UNIREF_RECORD 124
#define OBPOSREF_RECORD 16
#define GEODATA_BYTES 0x5c

/*
 * @00036af0: write the geoscape state to the five files in missdat/.
 * The record counts are the shorts unipos_count, uniref_count and
 * obposref_count; the size of each file is its count times the record size.
 * saved_language gets a copy of settings.language before the last file.
 */
void save_geoscape_files(void)
{
    save_block_to_file("missdat/geodata.dat", geodata_block, GEODATA_BYTES);
    save_block_to_file("missdat/unipos.dat", unipos_recs,
                       unipos_count * UNIPOS_RECORD);
    save_block_to_file("missdat/uniref.dat", uniref_recs,
                       uniref_count * UNIREF_RECORD);
    save_block_to_file("missdat/obposref.dat", obposref_recs,
                       obposref_count * OBPOSREF_RECORD);
    mission_state.saved_language = settings.language;
    save_block_to_file("missdat/mission.dat", &mission_state,
                       sizeof(mission_state));
}
