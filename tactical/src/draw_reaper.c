#include "game.h"

/*
 * @00047ed0: draw one quarter of a reaper or a sectopod, which cover four
 * cells. Standing there is one picture per facing for each quarter. Walking,
 * there are 16 per facing from 32 on, four steps for each quarter.
 */
void draw_reaper(struct draw_record *rec, short y, short x,
                       short walk_frame, short flags, int quarter)
{
    int base = rec->base_02;
    unsigned short *table = rec->table_06;
    unsigned char count = rec->facing;
    short index;

    if (walk_frame != 0) {
        index = quarter * 4 + (count * 16 + 32) + walk_frame - 1;
    } else {
        index = quarter * 8 + count;
    }
    draw_indexed_sprite(index, base, table, y, x, flags);
}
