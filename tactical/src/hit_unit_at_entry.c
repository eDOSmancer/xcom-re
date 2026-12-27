#include "game.h"

/*
 * @00019630: an attack on the unit that entry `index` stands for, from the
 * origin (current_x, current_y). The attacker's time_units loses 25.
 * The roll is random_upto(55) + aim_skill less half the line sum to the
 * entry; the target's psi_strength + 10, plus psi_skill / 5 when psi_skill is
 * at least 5, must be below it for the hit to land. On a hit the target's
 * morale drops by 10 * morale_loss_rate (to 0 if that is more), and its state
 * is rolled. Then the view is moved to the entry and redrawn: four times, and
 * once more at the end.
 */
void hit_unit_at_entry(short index)
{
    struct entry14 *entry;
    struct battle_unit *target;
    short roll;
    short chance;
    short distance;

    entry = &entries[index];
    target = entry->source;
    current_unit->time_units -= 25;
    distance = setup_line_and_sum(current_x, current_y,
                                  entry->x, entry->y);
    roll = aim_skill + random_upto(55) - distance / 2;
    chance = target->psi_strength + 10;
    if (target->psi_skill >= 5) {
        chance += target->psi_skill / 5;
    }
    if (chance < roll) {
        if (target->morale_loss_rate * 10 > target->morale) {
            target->morale = 0;
        } else {
            target->morale -= target->morale_loss_rate * 10;
        }
        roll_unit_state(entry);
        visible_count = 0;
    }
    target_y = entry->y;
    target_x = entry->x;
    target_z = entry->level;
    set_origin(entry->y, entry->x,
               entry->level);
    hit_anim_left = 4;
    do {
        draw_view_window();
        copy_screen_range(1, screen, screen + 0xb400);
        hit_anim_left--;
    } while (hit_anim_left > 0);
    draw_view_window();
    copy_screen_range(1, screen, screen + 0xb400);
}
