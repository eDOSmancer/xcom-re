#include <string.h>
#include "game.h"

#define SOLDIER_COUNT 250 /* records of soldierlist */
#define NAMES_PER_GROUP 20 /* names of one language group in each table */
#define MALE_NAMES 15 /* the first names of a group; the rest are female */
#define NAME_TRIES 10 /* attempts to find a name nobody has yet */

/*
 * @0001d600: make a new soldier in the first free record of soldierlist:
 * a random first and last name, unique if possible, and random stats.
 * Returns the record index, or -1 when the table is full.
 */
short make_soldier(void)
{
    short name_index;
    struct soldier_rec *rec = soldierlist;
    char sep[] = " ";
    short found;
    short i;
    short unique;
    short index;
    char name[28];
    short attempt;
    short first;

    found = 0;
    for (index = 0; index < SOLDIER_COUNT; index++, rec++) {
        if (rec->rank == -1) {
            found = 1;
            break;
        }
    }
    if (found != 0) {
        attempt = 0;
        unique = 0;
        while (unique == 0) {
            first = random_upto(5);
            first *= NAMES_PER_GROUP;
            name_index = random_upto(NAMES_PER_GROUP - 1);
            if (name_index < MALE_NAMES) {
                rec->female = 0;
            } else {
                rec->female = 1;
            }
            rec->look = random_upto(3);
            strcpy(name, soldier_name_list[name_index + first]);
            strcat(name, sep);
            strcat(name,
                last_names[random_upto(NAMES_PER_GROUP - 1) + first]);
            unique = 1;
            for (i = 0; i < SOLDIER_COUNT; i++) {
                if (strcmp(soldierlist[i].name, name) == 0) {
                    unique = 0;
                    break;
                }
            }
            attempt++;
            if (attempt == NAME_TRIES) {
                break;
            }
        }
        strcpy(rec->name, name);
        rec->rank = 0;
        rec->base = -1;
        rec->craft = -1;
        rec->craft_before = -1;
        rec->transfer_base = 0;
        rec->missions = 0;
        rec->kills = 0;
        rec->recovery_days = 0;
        rec->initial[0] = random_upto(10) + 50;
        rec->initial[1] = random_upto(15) + 25;
        rec->initial[2] = random_upto(30) + 40;
        rec->initial[3] = random_upto(30) + 30;
        rec->initial[4] = random_upto(20) + 20;
        rec->initial[5] = random_upto(30) + 40;
        rec->initial[6] = random_upto(30) + 50;
        rec->initial[7] = random_upto(20) + 20;
        rec->initial[8] = random_upto(100);
        rec->initial[9] = 0;
        rec->initial[10] = random_upto(5) + 5;
        rec->armour = 0;
        rec->value = 20;
        rec->gained[0] = 0;
        rec->gained[1] = 0;
        rec->gained[2] = 0;
        rec->gained[3] = 0;
        rec->gained[4] = 0;
        rec->gained[5] = 0;
        rec->gained[6] = 0;
        rec->gained[7] = 0;
        rec->gained[8] = 0;
        rec->psi_gain = 0;
        rec->in_psi_lab = 0;
    } else {
        index = -1;
    }
    return index;
}
