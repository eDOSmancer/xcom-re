#include "game.h"

/*
 * @00034460: score of a soldier from its abilities and its missions: a
 * weighted sum of the initial and gained values (weights 40, 3, 2, 2, 1, 4,
 * 6, 1, 1 for the terms listed below, and 2 for initial[9] and its partner),
 * plus ten times the missions and kills. initial[10] counts down from 10.
 * The score is a 16-bit value: the original's multiplications are 16-bit.
 */
short soldier_score(short soldier)
{
    struct soldier_rec *s;
    short score;
    unsigned short missions_kills;

    s = &soldierlist[soldier];
    score = (10 - s->initial[10] - s->gained[8]) * 40;
    score += (s->initial[0] + s->gained[0]) * 3;
    score += (s->initial[1] + s->gained[1]) * 2;
    score += (s->initial[2] + s->gained[2]) * 2;
    score += s->initial[4] + s->gained[4];
    score += (s->initial[3] + s->gained[3]) << 2;
    score += (s->initial[5] + s->gained[5]) * 6;
    score += s->initial[6] + s->gained[6];
    score += s->initial[7] + s->gained[7];
    if (s->initial[9] != 0) {
        score += s->initial[8];
        score += s->initial[9] * 2;
    }
    missions_kills = s->missions + s->kills;
    score += missions_kills * 10;
    return score;
}
