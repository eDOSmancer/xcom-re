#include "game.h"

/*
 * @00017f20: map an id to a value of the dword table game_text. Ids from
 * 200 on take the first word of their 28-byte record; below 200 a kind byte
 * picks which word table gives the index.
 */
char *lookup_graphic(short id)
{
    unsigned char kind;

    if (id > 199) {
        return game_text[unit_kind_table[id - 200].text_index];
    }
    kind = graphic_kind[id];
    if (kind < 2) {
        return game_text[graphic_text_k01[id]];
    }
    if (kind == 2) {
        return game_text[graphic_text_k2[id]];
    }
    if (kind < 7) {
        return game_text[graphic_text_k36[id]];
    }
    return game_text[graphic_text_k7[id]];
}
