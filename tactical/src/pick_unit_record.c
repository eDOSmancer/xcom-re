#include "game.h"

/* flags in byte 0x13 of a 24-byte record of route_records */
#define REC_NEEDS_BIT_1   0x01   /* the unit's bit_1 must be set */
#define REC_NEEDS_NO_GROUP 0x02  /* the entry must not be in a group */
#define REC_NEEDS_KIND_2  0x04   /* the unit's move_mode must be 2 */
#define REC_NEEDS_MODE_2  0x10   /* active_side must be 2 */
#define REC_EXCLUDED      0x20

/*
 * Leaves no code, but the original starts a new block of instructions where
 * it is called. Inferred: a debugging aid that was empty in the shipped game,
 * like do_nothing.
 */
static void debug_hook(void)
{
}


/*
 * @000162f0: picks one of the 24-byte records of route_records for the unit
 * of entry number `index`. Records the unit already uses (route_pos,
 * route_index) are left out. The candidates are the records whose type byte
 * suits the unit; one is chosen at random. When there are none, the test is
 * widened (the second round clears the MODE_2 requirement of the records that
 * qualified by type). Returns the record number, or 0xff if none.
 */
unsigned char pick_unit_record(short index)
{
    struct entry14 *entry;
    struct battle_unit *unit;
    unsigned char pick;
    int count;
    unsigned char candidate[252];
    unsigned char *rec;
    short ok;
    short widen;
    short strict;
    short kind;
    short ok2;
    short found = 0;
    short round = 0;

    entry = &entries[index];
    pick = 0xff;
    debug_hook();
    unit = entry->source;
    candidate_count = 0;
    if (unit->field_2b != 0) {
        strict = 1;
        widen = 1;
    } else {
        strict = 0;
        kind = kinds_by_unit_type[unit->rank][0];
        widen = 0;
    }
    for (;;) {
        if (found != 0 || (round >= 2 && widen)) {
            break;
        }
        rec = route_records;
        for (pick = 0; pick < route_count; pick++, rec += 24) {
            if (pick != unit->route_index && pick != unit->route_pos) {
                ok = 0;
                if (mission_state.mission_mode == 2) {
                    if (rec[0x15] != 0 || rec[0x16] != 0
                            || turn_number > 30) {
                        ok = 1;
                    }
                } else if ((rec[0x14] == kind && !strict && !widen)
                        || (rec[0x14] > 1 && !strict && widen)
                        || (rec[0x14] == 0 && strict)) {
                    ok = 1;
                }
                if (ok
                        && !(rec[0x13] & REC_EXCLUDED)
                        && (!(rec[0x13] & REC_NEEDS_MODE_2)
                            || active_side == 2)
                        && (!(rec[0x13] & REC_NEEDS_BIT_1) || unit->bit_1)
                        && (!(rec[0x13] & REC_NEEDS_NO_GROUP)
                            || !entry->in_group)
                        && (!(rec[0x13] & REC_NEEDS_KIND_2)
                            || unit->move_mode == 2)) {
                    candidate[candidate_count] = pick;
                    candidate_count++;
                    found = 1;
                }
            }
        }
        if (found != 0) {
            count = candidate_count;
            pick = candidate[random_upto(count - 1)];
            continue;
        }
        round++;
        if (round == 2) {
            if (!widen) {
                widen = 1;
                round = 0;
            }
        } else {
            rec = route_records;
            for (pick = 0; pick < route_count; pick++, rec += 24) {
                ok2 = 0;
                if (mission_state.mission_mode == 2) {
                    if (rec[0x15] != 0 || rec[0x16] != 0
                            || turn_number > 30) {
                        ok2 = 1;
                    }
                } else if ((rec[0x14] == kind && !strict && !widen)
                        || (rec[0x14] > 1 && !strict && widen)
                        || (rec[0x14] == 0 && strict)) {
                    ok2 = 1;
                }
                if (ok2) {
                    rec[0x13] &= ~REC_NEEDS_MODE_2;
                }
            }
        }
    }
    if (found == 0) {
        pick = 0xff;
    }
    return pick;
}
