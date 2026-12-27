#include <stdio.h>
#include <stdlib.h>
#include "game.h"

/*
 * @000125d9: map sound effect Num through the Patches table to the
 * effect to play. Bigfoot steps (Num 0, 4, 5, 7-9, 13, 32, 50) are
 * varied at random, or counted in FootCount. Returns -1 when the step
 * must not be played yet. The original returns Num at once after saving
 * it in OrigNum; the rest of the function follows that return and is
 * never reached, but its loop and switch are in the program.
 */
int SoundFilter(int Num)
{
    int i;
    struct PATCH p;
    int OrigNum;

    OrigNum = Num;
    return Num;
    for (i = 0; i < 100; i++) { /* the original runs past the 50 entries */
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
    case 0:
        if (FootCount < 20) {
            return -1;
        }
        FootCount = 0;
        FootXor ^= 1;
        if (FootStep <= 7 && FootStep != 0) {
            p.Num = Feet[FootStep - 1] + FootXor;
        } else {
            p.Num = FootXor + 0x18;
        }
        break;
    case 4:
    case 5:
        if (FootCount < 40) {
            return -1;
        }
        FootCount = 0;
        break;
    case 7:
    case 8:
    case 9:
        printf(BigFootFormat, OrigNum);
        if (FootCount < 20) {
            return -1;
        }
        FootCount = 0;
        break;
    case 13:
        p.Num = (rand() & 1) + 0x14;
        break;
    case 32:
        p.Num = rand() % 3 + 0x29;
        break;
    case 50:
        p.Num = rand() % 3 + 0x2c;
        break;
    }
    Num = p.Num;
    return Num;
}
