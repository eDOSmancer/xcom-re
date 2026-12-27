#include "game.h"

/*
 * @00023e70: a hit on the entry cursor_entry on the side `side` (0 to 4) of
 * its unit, of the kind attack_table_kind and strength attack_damage. The
 * damage is rolled, scaled by the unit's percentage for that kind and taken
 * off the armour of the side first; what goes through hurts the unit (health),
 * may raise its stun, and may add to its wound counters (wounds). The
 * attacker's morale (morale of current_unit) is moved by the result. A unit
 * left at 0 is killed (a zombie or a Chryssalid for kind 0x11); `notify` is
 * passed to draw_map_entry first. Percentage 0xff means the kind has no
 * effect.
 */
void apply_damage(short side, short notify)
{
    short armour;
    short other_level;
    struct entry14 *entry;
    short level;
    short value;
    short morale;
    int shared;
    short percent;
    unsigned short roll;
    short damage;
    struct battle_unit *unit;

    entry = cursor_entry;
    unit = entry->source;
    entry->bit_7 = 1;
    switch (side) {
    case 0:
        armour = unit->front_armour;
        break;
    case 1:
        armour = unit->left_armour;
        break;
    case 2:
        armour = unit->right_armour;
        break;
    case 3:
        armour = unit->rear_armour;
        break;
    case 4:
        armour = unit->under_armour;
        break;
    }
    percent = kind_percent[attack_table_kind][unit->armour_kind];
    if (percent != 0xff) {
        if (attack_table_kind == 2) {
            damage = random_upto(attack_damage) + attack_damage / 2;
        } else {
            value = attack_damage;
            damage = random_upto(value * 2);
        }
        damage = damage * percent / 100;
        if (armour < damage) {
            damage -= armour;
            if (attack_table_kind == 5) {
                if (unit->has_turret == 0) {
                    unit->stun += damage;
                }
            } else {
                armour -= damage * 10 / 100 + 1;
                if (armour < 0) {
                    armour = 0;
                }
                if ((int)unit->health <= damage) {
                    unit->health = 0;
                    if (sounds_off == 0) {
                        if (cursor_entry->side == 2) {
                            shared = highest_active_level_value();
                            level = shared;
                            if (current_entry->side == 0) {
                                if (current_unit->morale < 1000 / level) {
                                    current_unit->morale = 0;
                                } else {
                                    current_unit->morale -= 1000 / level;
                                }
                            } else {
                                current_unit->morale += 10;
                                if (current_unit->morale > 100) {
                                    current_unit->morale = 100;
                                }
                            }
                        } else {
                            if (current_entry->side == 0) {
                                shared = highest_active_level_value();
                                other_level = shared;
                            } else {
                                other_level = 100;
                            }
                            entry = cursor_entry;
                            if (entry->side != current_entry->side) {
                                current_unit->morale += other_level * 20 / 100;
                                if (current_unit->morale > 100) {
                                    current_unit->morale = 100;
                                }
                            } else {
                                if (current_unit->morale
                                        < 2000 / other_level) {
                                    current_unit->morale = 0;
                                } else {
                                    current_unit->morale -= 2000 / other_level;
                                }
                            }
                        }
                    }
                } else {
                    unit->health -= damage;
                    if (unit->has_turret == 0) {
                        unit->stun += random_upto(damage / 4);
                    }
                    if (cursor_entry->side == 0) {
                        level = highest_active_level_value();
                    } else {
                        level = 100;
                    }
                    morale = damage * unit->morale_loss_rate / 10;
                    morale = morale * 100 / level;
                    if (unit->morale < morale) {
                        unit->morale = 0;
                    } else {
                        unit->morale -= morale;
                    }
                    if (cursor_entry->side == 0) {
                        roll = random_upto(10);
                        if (roll < damage && unit->has_turret == 0) {
                            if (hit_zone == 1) {
                                unit->wounds[0] += random_upto(2) + 1;
                            } else if (hit_zone == 2) {
                                if (side == 0 || side == 3) {
                                    unit->wounds[1] += random_upto(2) + 1;
                                }
                                if (side == 2) {
                                    unit->wounds[2] += random_upto(2) + 1;
                                }
                                if (side == 1) {
                                    unit->wounds[3] += random_upto(2) + 1;
                                }
                            } else if (hit_zone == 3) {
                                if (side == 2) {
                                    unit->wounds[4] += random_upto(2) + 1;
                                } else if (side == 1) {
                                    unit->wounds[5] += random_upto(2) + 1;
                                } else {
                                    unit->wounds[4 + random_upto(1)]
                                            += random_upto(2) + 1;
                                }
                            }
                        }
                    }
                }
            }
            if (unit->health == 0) {
                if (notify != 0) {
                    draw_map_entry(marked_index);
                }
                if (unit->unit_kind == KIND_ZOMBIE) {
                    init_monster_entry(marked_index, 0);
                } else {
                    turn_entry_into_slots(marked_index);
                }
            } else if (unit->health <= unit->stun) {
                if (unit->unit_kind == KIND_ZOMBIE) {
                    if (notify != 0) {
                        draw_map_entry(marked_index);
                    }
                    init_monster_entry(marked_index, 0);
                } else {
                    if (notify != 0) {
                        draw_map_entry(marked_index);
                    }
                    drop_entry_as_item(marked_index);
                }
            } else {
                if (cursor_entry->side == 1 && DAT_00073a48 == 1
                        && cursor_entry->side == unit->plan) {
                    unit->plan = 0xff;
                }
            }
            switch (side) {
            case 0:
                unit->front_armour = armour;
                break;
            case 1:
                unit->left_armour = armour;
                break;
            case 2:
                unit->right_armour = armour;
                break;
            case 3:
                unit->rear_armour = armour;
                break;
            case 4:
                unit->under_armour = armour;
                break;
            }
        }
    }
    if (sounds_off == 0) {
        entry = cursor_entry;
        if (entry->side == 1 && DAT_00073a48 == 1 && entry->is_active) {
            current_entry->turns_counted = 0;
            current_entry->taken_over = 1;
        }
        if (current_entry->side == 0 && cursor_entry->side == 1) {
            if (screen_mode == 4) {
                unit = current_unit;
                unit->melee_xp++;
            } else {
                unit = current_unit;
                unit->firing_xp++;
            }
        }
    }
}
