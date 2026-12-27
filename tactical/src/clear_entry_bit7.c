#include "game.h"

/*
 * @0002bce0: clear bit_7 in every entry of entries.
 * The bit is not named yet; only its clearing is seen here.
 */
void clear_entry_bit7(void)
{
    struct entry14 *entry;
    short i;

    for (i = 0, entry = entries; i < 80; i++, entry++) {
        entry->bit_7 = 0;
    }
}
