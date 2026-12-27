#include "game.h"

/* effect numbers and limits of the sound effect table */
#define PATCH_COUNT      100     /* entries looked at in Patches */
#define FLOOR_KINDS      7       /* highest index of floor_step_effect */
#define PLAIN_STEP       24      /* step effect when the floor has none */
#define STEP_SILENCE     40      /* timer steps without a footstep */

/* sound effect numbers that are treated specially */
#define FX_STEP          0
#define FX_STEP_END_A    4
#define FX_STEP_END_B    5
#define FX_7             7
#define FX_8             8
#define FX_9             9
#define FX_13            13
#define FX_32            32
#define FX_50            50

/* walked_floor_kind is read as an int here, but only two bytes belong to it:
 * the upper half is the variable behind it, `language`. In German and French
 * the value is therefore above FLOOR_KINDS, and every floor sounds plain. A
 * fault of the original. */

/*
 * @0004c96c: map sound effect Num through the Patches table to the effect
 * to play. Looks Num up in Patches (up to PATCH_COUNT entries; -1 ends
 * the table) and then varies some effects: a step (0) alternates between
 * the two feet and depends on the floor, 13, 32 and 50 are picked at
 * random from 2 or 3 sounds, 4 and 5 are dropped while FootCount is below
 * STEP_SILENCE. Returns -1 when nothing is to be played.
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
    switch (OrigNum) {
    case FX_STEP:
        FootCount = 0;
        step_foot ^= 1;
        if (walked_floor_kind <= FLOOR_KINDS && walked_floor_kind != 0) {
            p.Num = floor_step_effect[walked_floor_kind] + step_foot;
        } else {
            p.Num = step_foot + PLAIN_STEP;
        }
        break;
    case FX_STEP_END_A:
    case FX_STEP_END_B:
        if (FootCount < STEP_SILENCE) {
            return -1;
        }
        FootCount = 0;
        break;
    case FX_7:
    case FX_8:
    case FX_9:
        FootCount = 0;
        break;
    case FX_13:
        p.Num = (rand() & 1) + 20;       /* 20 or 21 */
        break;
    case FX_32:
        p.Num = rand() % 3 + 41;         /* 41 to 43 */
        break;
    case FX_50:
        p.Num = rand() % 3 + 44;         /* 44 to 46 */
        break;
    }
    Num = p.Num;
    return Num;
}
