#include "game.h"

#define ENTRY_COUNT 80
#define LEVEL_MAX 100
#define PERCENT 100
#define SHARE_BASE 200 /* scale of byte 0x3b */
#define TENTH 10 /* a tenth: 10 out of PERCENT */

/*
 * @00038340: change the morale of the units in the entry table. Only
 * active entries count, only the first part of a group, and none of side 2.
 * A unit of the given side loses byte 0x3b in units of 1/200, divided by the
 * highest level, scaled by `scale`. One of the other side gains a tenth of
 * the highest level, up to LEVEL_MAX. The highest level is read for every
 * side, but nothing is done for side 2.
 */
void update_side_levels(short side, short scale)
{
    short i;
    short amount;
    int raised;
    int level;
    short limit_a;
    short limit_b;
    int total;
    struct entry14 *entry;
    struct battle_unit *unit;

    limit_a = limit_b = LEVEL_MAX;
    entry = entries;
    if (side == 1) {
        limit_a = highest_active_level_value();
    } else {
        level = highest_active_level_value();
        limit_b = level;
    }
    if (side != 2) {
        for (i = 0; i < ENTRY_COUNT; i++, entry++) {
            if (entry->is_active != 0
                && (entry->in_group == 0 || entry->part == 0)) {
                unit = entry->source;
                if (entry->side != 2) {
                    if (entry->side == side) {
                        /* the share is stored on its way */
                        amount = scale * (amount = unit->morale_loss_rate
                                * SHARE_BASE / limit_b) / PERCENT;
                        if (unit->morale < amount) {
                            unit->morale = 0;
                        } else {
                            unit->morale -= amount;
                        }
                    } else {
                        total = TENTH * limit_a / PERCENT + unit->morale;
                        if (total > LEVEL_MAX) {
                            unit->morale = LEVEL_MAX;
                        } else {
                            raised = total;
                            unit->morale = raised;
                        }
                    }
                }
            }
        }
    }
}
