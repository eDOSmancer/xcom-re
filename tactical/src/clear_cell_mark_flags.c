#include "game.h"

#define MARK_COUNT 400

/*
 * @0002f980: clear blast_kind of every cell mark, so that no mark is tested
 * until it is set again.
 */
void clear_cell_mark_flags(void)
{
    struct cell_mark *mark;
    short i;

    for (i = 0, mark = cell_marks; i < MARK_COUNT; i++, mark++) {
        mark->blast_kind = 0;
    }
}
