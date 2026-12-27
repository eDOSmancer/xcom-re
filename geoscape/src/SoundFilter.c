#include <stdlib.h>
#include "game.h"

#define PATCH_COUNT         100         /* entries looked at in Patches */
#define RANDOM_EFFECTS      3           /* effect 0 becomes 1 to 3 at random */

/*
 * @000491c2: map sound effect Num through the Patches table to the effect
 * to play. Looks Num up in Patches (up to PATCH_COUNT entries; -1 ends
 * the table). When Num is 0 the effect is picked at random from 1 to 3.
 * Returns -1 when the effect is not in the table. The original saves Num
 * in OrigNum and never reads it again.
 */
int SoundFilter(int Num)
{
    int i;
    struct PATCH p;
    int OrigNum;

    OrigNum = Num;
    for (i = 0; i < PATCH_COUNT; i++) {
        if (Patches[i].FxNum == -1) {
            return -1;
        }
        if (Patches[i].FxNum == Num) {
            Num = i;
            break;
        }
    }
    p = Patches[Num];
    if (Num == 0) {
        p.Num = rand() % RANDOM_EFFECTS + 1;
        return p.Num;
    }
    Num = p.Num;
    return Num;
}
