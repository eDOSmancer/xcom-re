#include <string.h>
#include "game.h"

/*
 * @0001a210: the label of entry `index` of research_table. A graphic id gives
 * the graphic's handle; otherwise the text is a table string, or two table
 * strings joined in label_buffer.
 */
char *get_entry_label(short index)
{
    struct table22 *rec;
    unsigned char graphic;

    rec = &research_table[index];
    graphic = rec->item_02;
    if (graphic != 0) {
        return lookup_graphic(graphic);
    }
    if (rec->first_03 != 0) {
        strcpy(label_buffer,
               game_text[kind_pair_text[rec->first_03 - 1]]);
        strcat(label_buffer,
               game_text[rank_text[rec->second_04 - 1]]);
        return label_buffer;
    }
    return game_text[DAT_000661dc[rec->second_04]];
}
