#include "game.h"

/*
 * @00023c40: applies the damage attack_damage to the part cursor_tile_type of
 * the cell under the cursor (cursor_x, cursor_y, cursor_z).
 * The damage is scaled by its percent in kind_percent, then the terrain
 * record is destroyed in steps: each one is replaced by its die_mcd record,
 * and the loop goes on while the damage reaches the armour. A record with
 * he_strength starts an explosion (play_effect). The final update_column_level
 * call redraws the cell, except when the percent is 0xff or the armour is
 * -2 (which a byte times two never is; the original tests it).
 */
void damage_cursor_cell(void)
{
    short row;
    unsigned char *cell;
    struct mcd_rec *mcd;
    struct mcd_rec *die;
    short percent;
    short roll;
    short threshold;

    cell = cell_address(cursor_x, cursor_y,
        cursor_z);
    mcd = &mcd_records[cell[cursor_tile_type]];
    row = mcd->material;
    percent = kind_percent[attack_table_kind][row];
    if (percent == 0xff) {
        return;
    }
    roll = random_upto(attack_damage) + attack_damage / 2;
    roll = roll * percent / 100;
    threshold = mcd->armour * 2;
    if (threshold == -2) {
        return;
    }
    if (roll >= threshold && mcd->light_source != 0) {
        DAT_000922f0 = 1;
    }
    while (roll >= threshold) {
        cell[cursor_tile_type] = 0;
        if (mcd->target_type == 0xe) {
            DAT_00073ec2 = 1;
        }
        if (mcd->he_strength != 0) {
            play_effect(cursor_x, cursor_y, cursor_z,
                mcd->he_strength, 2, mcd->he_strength / 10, mcd->he_type);
            break;
        }
        if (mcd->die_mcd != 0) {
            die = &mcd_records[mcd->die_mcd];
            cell[die->tile_type] = mcd->die_mcd;
        }
        if (cursor_tile_type == 0 && cursor_z == grid_levels - 1
            && cell[0] == 0) {
            cell[0] = 1;
            break;
        }
        if (mcd->die_mcd == 0) {
            break;
        }
        mcd = die;
        roll -= threshold;
        threshold = die->armour * 2;
        if (die->armour == 0xff) {
            break;
        }
        roll = roll * percent / 100;
        cursor_tile_type = die->tile_type;
    }
    update_column_level(cursor_y, cursor_x, cursor_z);
}
