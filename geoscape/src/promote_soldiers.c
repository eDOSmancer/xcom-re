#include "game.h"

#define SOLDIER_COUNT 250    /* records of the soldier table soldierlist */
#define EMPTY_SLOT (-1)      /* rank of a record without a soldier */
#define COMMANDER_TOTAL 30   /* soldiers needed to make a rank-5 soldier */
#define SHARE_RANK2 5        /* at most one soldier of rank 2 per 5 soldiers */
#define SHARE_RANK3 11       /* rank 3: one per 11 soldiers */
#define SHARE_RANK4 23       /* rank 4: one per 23 soldiers */

/*
 * @00034160: promotes soldiers when there are too few of a rank for the
 * number of soldiers in the base. The best-scoring soldier of the lower rank
 * moves up one rank: the rank-5 soldier once there is none and there are
 * COMMANDER_TOTAL soldiers; the others while the share of their rank is
 * below its limit. A promoted soldier gets the flag at +0x41 and a value
 * bonus equal to its new rank minus one. show_picture_until_flag runs when
 * anyone was promoted. Nothing happens when promotions_on is 0.
 */
void promote_soldiers(void)
{
    short n5 = 0;
    short n4 = 0;
    struct soldier_rec *s;
    short i;
    short n3 = 0;
    short promoted;
    short n2;
    short best;
    short total;
    short pick;
    short score;

    total = 0;
    n2 = 0;
    promoted = 0;
    if (promotions_on == 0) {
        return;
    }
    s = soldierlist;
    for (i = 0; i < SOLDIER_COUNT; i++, s++) {
        if (s->rank == EMPTY_SLOT) {
            continue;
        }
        s->promoted = 0;
        total++;
        if (s->rank == 2) {
            n2++;
        }
        if (s->rank == 3) {
            n3++;
        }
        if (s->rank == 4) {
            n4++;
        }
        if (s->rank == 5) {
            n5++;
        }
    }
    if (n5 == 0 && total >= COMMANDER_TOTAL) {
        best = -1;
        pick = -1;
        s = soldierlist;
        for (i = 0; i < SOLDIER_COUNT; i++, s++) {
            if (s->rank == 4) {
                score = soldier_score(i);
                if (score > best) {
                    best = score;
                    pick = i;
                }
            }
        }
        if (pick != -1) {
            s = &soldierlist[pick];
            s->rank = 5;
            s->promoted = 1;
            s->value += 4;
            n4--;
            promoted++;
        }
    }
    while (total / SHARE_RANK4 > n4) {
        best = -1;
        pick = -1;
        s = soldierlist;
        for (i = 0; i < SOLDIER_COUNT; i++, s++) {
            if (s->rank == 3) {
                score = soldier_score(i);
                if (score > best) {
                    best = score;
                    pick = i;
                }
            }
        }
        if (pick == -1) {
            break;
        }
        s = &soldierlist[pick];
        s->rank = 4;
        s->promoted = 1;
        s->value += 3;
        n4++;
        n3--;
        promoted++;
    }
    while (total / SHARE_RANK3 > n3) {
        best = -1;
        pick = -1;
        s = soldierlist;
        for (i = 0; i < SOLDIER_COUNT; i++, s++) {
            if (s->rank == 2) {
                score = soldier_score(i);
                if (score > best) {
                    best = score;
                    pick = i;
                }
            }
        }
        if (pick == -1) {
            break;
        }
        s = &soldierlist[pick];
        s->rank = 3;
        s->promoted = 1;
        s->value += 2;
        n3++;
        n2--;
        promoted++;
    }
    while (total / SHARE_RANK2 > n2) {
        best = -1;
        pick = -1;
        s = soldierlist;
        for (i = 0; i < SOLDIER_COUNT; i++, s++) {
            if (s->rank == 1) {
                score = soldier_score(i);
                if (score > best) {
                    best = score;
                    pick = i;
                }
            }
        }
        if (pick == -1) {
            break;
        }
        s = &soldierlist[pick];
        s->rank = 2;
        s->promoted = 1;
        s->value += 1;
        n2++;
        promoted++;
    }
    if (promoted != 0) {
        show_picture_until_flag();
    }
}
