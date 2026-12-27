#include "game.h"

/* No object in a hand (fields 35 and 36 of a unit). */
#define NOT_SET 0xff

/* Percentages of the accuracy. */
#define KNEELING_RATE 115
#define ONE_HAND_RATE 80    /* two-handed weapon, both hands full */
#define HEALTH_RATE 25      /* share that is lost with the health */
#define BASE_RATE 75
#define WOUND_RATE 10       /* lost for each wound; also the minimum */
#define PERCENT 100

/* Indices into wounds, the wounds of each part of the body. */
#define HEAD 0
#define RIGHT_ARM 2
#define LEFT_ARM 3

/*
 * @00035660: the accuracy, in percent of base_accuracy, with which the unit
 * uses the item in its hand (0 left, 1 right). Kneeling (is_kneeling) raises
 * it; wounds of the head and of the arm, and lost health (health of
 * max_health), lower it. A two-handed weapon (is_two_handed) needs both arms.
 */
short unit_accuracy(struct battle_unit *unit, struct battle_item_kind *weapon,
                    short hand)
{
    short total;
    short wounds;
    short value;

    value = unit->base_accuracy;
    if (unit->is_kneeling != 0) {
        value *= KNEELING_RATE;
        value = value / PERCENT;
    }
    if (weapon->is_two_handed != 0 && unit->right_hand != NOT_SET
            && unit->left_hand != NOT_SET) {
        value *= ONE_HAND_RATE;
        value = value / PERCENT;
    }
    total = unit->health * HEALTH_RATE / unit->max_health + BASE_RATE;
    if (weapon->is_two_handed != 0) {
        wounds = unit->wounds[RIGHT_ARM] + unit->wounds[LEFT_ARM];
    } else {
        wounds = unit->wounds[LEFT_ARM - hand];
    }
    wounds += unit->wounds[HEAD];
    total -= wounds * WOUND_RATE;
    if (total < WOUND_RATE) {
        total = WOUND_RATE;
    }
    return value * total / PERCENT;
}
