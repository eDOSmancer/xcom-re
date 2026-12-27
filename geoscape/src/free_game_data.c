#include <malloc.h>
#include "game.h"

/*
 * @00022bc0: frees the data loaded or allocated for the game: the files and
 * the tables. The pointers are not set to NULL afterwards.
 */
void free_game_data(void)
{
    _nfree(small_font);
    _nfree(big_glyphs);
    _nfree(geobord_picture);
    _nfree(graphs_pictures);
    _nfree(basebits_pictures);
    _nfree(basebits_table);
    _nfree(world_recs);
    _nfree(kind_table);
    _nfree(cos_table);
    _nfree(sine_table);
    _nfree(location);
    _nfree(craftlist);
    _nfree(soldierlist);
    _nfree(baselist);
    _nfree(baseprojects);
    _nfree(baseproduct);
    _nfree(transfer);
    _nfree(picture_buffer);
}
