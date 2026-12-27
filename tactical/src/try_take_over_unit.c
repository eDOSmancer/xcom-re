#include "game.h"

/*
 * @00019420: an action on the unit of entry `index` that costs the
 * active unit 25 points: the roll is aim_skill + random(55) minus half
 * the distance from the origin; the unit resists with psi_strength + 30 (plus
 * a fifth of psi_skill when that is at least 5). If the roll is higher the
 * unit is taken over: its points are regained, its fields 70, 4a, 49 and 2c
 * are set, and a message is shown for a short while.
 */
void try_take_over_unit(short index)
{
    struct entry14 *entry = &entries[index];
    struct battle_unit *unit = entry->source;
    short roll;
    short resist;
    int i;
    short dist;

    current_unit->time_units -= 25;
    dist = setup_line_and_sum(current_x, current_y, entry->x,
                              entry->y);
    roll = aim_skill + (unsigned short)random_upto(55) - dist / 2;
    resist = unit->psi_strength + 30;
    if (unit->psi_skill >= 5) {
        resist += unit->psi_skill / 5;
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
    if (resist < roll) {
        regain_unit_points(entry);
        unit->move_done = 0;
        unit->plan = 1;
        unit->memory_turns = 2;
        unit->aggression = 2;
        visible_count = 0;
        entry->taken_over = 1;
        draw_nested_frame(12, 30, 120, 260, 0);
        text_centre_x = 160;
        draw_text(unit->name + 1, 1, 60, 60, 0);
        text_centre_x = 160;
        text_wrap_width = 200;
        draw_text(game_text[75], 1, 80, 60, 0);
        copy_screen_range(1, screen, screen + 0xb400);
        i = 150;
        while (i) {
            i--;
            call_with_low_word(1);
        }
    }
}
