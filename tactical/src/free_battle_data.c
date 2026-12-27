#include <malloc.h>
#include "game.h"

/*
 * @0001eca0: frees the battle data loaded or allocated by the tactical
 * phase: the files and the tables. The pointers are not set to NULL.
 */
void free_battle_data(void)
{
    _nfree(unit_sprite_sets[0].pck);
    _nfree(unit_sprite_sets[0].tab);
    _nfree(unit_sprite_sets[1].pck);
    _nfree(unit_sprite_sets[1].tab);
    _nfree(unit_sprite_sets[2].pck);
    _nfree(unit_sprite_sets[2].tab);
    _nfree(cursor_pictures);
    _nfree(cursor_table);
    _nfree(DAT_0008cac4);
    _nfree(DAT_0008cac8);
    _nfree(DAT_0008cad4);
    _nfree(DAT_0008cad8);
    _nfree(small_font);
    _nfree(big_glyphs);
    _nfree(hit_pictures);
    _nfree(hit_table);
    _nfree(map);
    _nfree(source_map);
    _nfree(seemap);
}
