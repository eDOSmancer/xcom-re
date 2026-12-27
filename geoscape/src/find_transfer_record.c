#include "game.h"

/* Records of the transfer table are looked at in order, 0 to 99. */
#define TRANSFER_RECORDS 100

/*
 * @0001d5c0: the first record of the transfer table whose quantity is
 * zero (an unused record), or NULL when all 100 are in use.
 */
struct transfer_rec *find_transfer_record(void)
{
    struct transfer_rec *rec;
    short index;
    short found;

    rec = transfer;
    found = 0;
    for (index = 0; index < TRANSFER_RECORDS; index++, rec++) {
        if (rec->quantity == 0) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return NULL;
    }
    return rec;
}
