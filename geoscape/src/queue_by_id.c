#include "game.h"

/*
 * @0002f2b0: find the first of the 35 records of 18 bytes at product_table
 * whose byte at +0x0e is id (when none matches, the record after the last is
 * used). If the byte at +0x10 of that record is not zero, id is put into the
 * first free of four slots at queue_ids (0xff is free).
 */
void queue_by_id(short id)
{
    struct item_rec *rec;
    short n;
    short slot;

    for (n = 0, rec = product_table; n < 35; n++, rec++) {
        if (rec->graphic_id == id) {
            break;
        }
    }
    if (rec->flag_10 != 0) {
        for (slot = 0; slot < 4; slot++) {
            if (queue_ids[slot] == 0xff) {
                queue_ids[slot] = id;
                return;
            }
        }
    }
}
