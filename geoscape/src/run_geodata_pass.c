#include "game.h"

/*
 * @00036e10: clears the counts in value_count and runs the fill pass
 * number pass of the geodata: 0, 1, 2, 5, 6, 7 or 8. Passes 3 and 4 do
 * nothing. The pass is kept in geodata_block[0].pass.
 */
void run_geodata_pass(short pass)
{
    short value;

    for (value = 0; value < 20; value++) {
        value_count[value] = 0;
    }
    switch (pass) {
    case 0:
        fill_unset_geo_codes();
        break;
    case 1:
        fill_unset_cells();
        break;
    case 2:
        place_blocks_pass_2();
        break;
    case 5:
        place_blocks_pass_5();
        break;
    case 6:
        place_blocks_pass_6();
        break;
    case 7:
        place_blocks_pass_7();
        break;
    case 8:
        place_block_pass_8();
        break;
    }
    geodata_block[0].pass = pass;
}
