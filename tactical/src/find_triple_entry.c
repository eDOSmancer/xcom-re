#include "game.h"

#define TRIPLE_ENTRIES 49  /* entries of DAT_00091d58 */
#define ENTRY_BYTES 4
#define UNUSED_ENTRY 0xff

/*
 * @0003b720: looks for an entry of DAT_00091d58 whose first three bytes are
 * a, b and c. Unused entries (first byte 0xff) are skipped. Returns 1 when
 * one is found, 0 otherwise.
 */
short find_triple_entry(short a, short b, short c)
{
    short found;
    short i;
    unsigned char *entry;

    found = 0;
    entry = &DAT_00091d58[0][0];
    for (i = 0; i < TRIPLE_ENTRIES; i++, entry += ENTRY_BYTES) {
        if (entry[0] != UNUSED_ENTRY && a == entry[0] && b == entry[1]
            && c == entry[2]) {
            found = 1;
            break;
        }
    }
    return found;
}
