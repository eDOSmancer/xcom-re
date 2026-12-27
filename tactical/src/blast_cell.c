#include "game.h"

#define BITS_PER_BYTE 8
#define LOFT_LAYERS 12
#define NOT_BURNABLE 0xff
#define LIST_END (-2)       /* in the step after the last of effect_steps */
#define SMOKE_MARK 2        /* blast_kind of a cell with smoke */
#define FIRE_MARK 1         /* blast_kind of a burning cell */
#define MAX_FIRE 12
#define MAX_SMOKE 15

/*
 * @000213f0: let an explosion of `power` hit layer `layer` (0 floor, 1 west
 * wall, 2 north wall, 3 object) of the map cell `cell` at (x, y, z). As long
 * as the power exceeds twice the armour of the record there, the record is
 * destroyed, the power falls, and the record that takes its place is hit. A
 * record that explodes itself adds a step to the list at effect_write_ptr.
 * Then the cell burns or smokes.
 */
void blast_cell(unsigned char *cell, short layer, short power, short x,
                short y, short z)
{
    struct mcd_rec *terrain;
    struct mcd_rec *next;
    struct cell_mark *mark;
    unsigned char mask;
    unsigned char destroyed;
    short layers;
    short i;
    short byte_no;
    unsigned char bit;
    int index;
    short count;

    destroyed = 0;
    terrain = &mcd_records[cell[layer]];
    layers = 0;
    for (i = 0; i < LOFT_LAYERS; i++) {
        if (terrain->loft[i] != 0) {
            layers++;
        }
    }
    while ((short)terrain->armour * 2 <= power
            && terrain->armour != NOT_BURNABLE) {
        cell[layer] = 0;
        if (terrain->target_type == 14) {
            DAT_00073ec2 = 1;
        }
        power -= terrain->armour * 2;
        if (terrain->light_source != 0) {
            DAT_000922f0 = 1;
        }
        destroyed = 1;
        if (terrain->he_type != 0 && *effect_write_ptr != LIST_END) {
            *effect_write_ptr++ = x;
            *effect_write_ptr++ = y;
            *effect_write_ptr++ = z;
            *effect_write_ptr++ = terrain->he_strength;
            *effect_write_ptr++ = 2;
            *effect_write_ptr++ = terrain->he_strength / 10;
            *effect_write_ptr++ = terrain->he_type;
        }
        if (terrain->die_mcd != 0) {
            next = &mcd_records[terrain->die_mcd];
            cell[next->tile_type] = terrain->die_mcd;
        }
        if (layer == 0 && z == grid_levels - 1 && cell[0] == 0) {
            cell[0] = 1;
            break;
        }
        if (terrain->die_mcd == 0) {
            break;
        }
        layer = next->tile_type;
        terrain = next;
    }
    if (destroyed != 0) {
        update_column_level(y, x, z);
    }
    if ((short)terrain->flammable * 2 < power) {
        mark = find_or_free_mark(x, y, z);
        if (mark != NULL) {
            mark->blast_kind = FIRE_MARK;
            mark->y_00 = y;
            mark->x_01 = x;
            mark->z_02 = z;
            mark->fuel_left = terrain->fuel + 1;
            DAT_000922f0 = 1;
            mark->count_03 = 15 - terrain->flammable / 10;
            if (mark->count_03 <= 0) {
                mark->count_03 = 1;
            }
            if (mark->count_03 > MAX_FIRE) {
                mark->count_03 = MAX_FIRE;
            }
            mark->flag_07 = 0;
            mark->frame_offset = random_upto(3);
            mark->step_05 = 0;
            index = z * level_cells + y * grid_height + x;
            byte_no = index / BITS_PER_BYTE;
            bit = index % BITS_PER_BYTE;
            mask = 1;
            mask <<= bit;
            smoke_bitmap[byte_no] |= mask;
        }
    } else if (destroyed != 0) {
        DAT_000922f0 = 1;
        mark = find_or_free_mark(x, y, z);
        if (mark != NULL
                && (mark->blast_kind == 0 || mark->blast_kind == SMOKE_MARK)) {
            if (mark->blast_kind == 0) {
                mark->count_03 = 0;
            }
            mark->y_00 = y;
            mark->x_01 = x;
            mark->z_02 = z;
            mark->blast_kind = SMOKE_MARK;
            mark->fuel_left = 0;
            count = random_upto(layers / 2 + 2) + layers / 2 + 1;
            if (count > mark->count_03) {
                mark->count_03 = count;
            }
            if (mark->count_03 < 0) {
                mark->count_03 = 0;
            } else if (mark->count_03 > MAX_SMOKE) {
                mark->count_03 = MAX_SMOKE;
            }
            mark->flag_07 = 0;
            mark->frame_offset = random_upto(3);
            mark->step_05 = 0;
            index = z * level_cells + y * grid_height + x;
            byte_no = index / BITS_PER_BYTE;
            bit = index % BITS_PER_BYTE;
            mask = 1;
            mask <<= bit;
            smoke_bitmap[byte_no] |= mask;
        }
    }
}
