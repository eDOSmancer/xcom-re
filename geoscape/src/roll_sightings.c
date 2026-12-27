#include "game.h"

#define SLOT_COUNT 50        /* slot records of location */
#define KIND_UNIT 2          /* slot of a unit: it looks for contacts */
#define KIND_CONTACT 4       /* slot of a contact, see its flag */
#define BASE_CHANCE 50       /* chance in percent when the contact is close */
#define DISTANCE_STEP 20     /* distance that costs two percent */
#define ROLL_MAX 100         /* the roll is one of 100 */

/*
 * @00043cc0: for each unit that is free to look, every open contact in
 * range is rolled for: the nearer, the likelier. A contact that is found
 * closes its flag and hidden_site_count goes down by one. The original takes
 * one argument it never reads.
 */
void roll_sightings(void)
{
    struct slot_entry *slot;
    struct slot_entry *other;
    struct unit_rec *unit;
    short x;
    short m;
    short d;
    short y;
    short k;
    short chance;

    slot = location;
    for (k = 0; k < SLOT_COUNT; k++, slot++) {
        if (slot->kind != KIND_UNIT) {
            continue;
        }
        x = slot->longitude;
        y = slot->latitude;
        unit = &craftlist[slot->unit];
        if (unit->is_at_base != 0 || unit->active != 0) {
            continue;
        }
        other = location;
        for (m = 0; m < SLOT_COUNT; m++, other++) {
            if (other->kind != KIND_CONTACT
                || other->is_hidden == 0) {
                continue;
            }
            d = globe_distance(x, y, other->longitude, other->latitude);
            d = d / DISTANCE_STEP;
            chance = BASE_CHANCE - d * 2;
            if (chance <= 0) {
                continue;
            }
            if (random_upto(ROLL_MAX) < chance) {
                hidden_site_count--;
                other->is_hidden = 0;
                break;
            }
        }
    }
}
