#include "game.h"

#define MAX_STEPS 50
#define SOUND_NEAR 0x18
#define SOUND_FAR 0x19
#define FAR_LIMIT 0x50
#define MODE_UNIT 5 /* the effect is a unit effect: ignite_cells_in_window */
#define MODE_FREE 6 /* the effect frees no slots first */

/*
 * @00020c80: play one effect: first the one described by the arguments,
 * then every step of the list effect_steps. Each is drawn, the sound is
 * played and the screen refreshed. The mode tells how the end is handled.
 */
void play_effect(short x, short y, short z, short range, short arg_5,
                 short arg_6, short mode)
{
     short i;
    short unit_effect;
    short keep_slots = 0;
    struct effect_step *step;
    short sound = SOUND_NEAR;

    no_op(12);
    effect_playing = 1;
    if (range > FAR_LIMIT) {
        sound = SOUND_FAR;
    }
    for (i = 0, effect_write_ptr = (short *)effect_steps; i < 350; i += 7) {
        *effect_write_ptr = -1;
        effect_write_ptr += 7;
    }
    *effect_write_ptr = -2; /* end marker */
    effect_write_ptr = (short *)effect_steps;

    use_smoke = 0;
    unit_effect = 0;
    if (mode == MODE_UNIT) {
        unit_effect = 1;
    } else if (mode == MODE_FREE) {
        keep_slots = 1;
    } else if (mode != 0) {
        use_smoke = 1;
    }
    if (sounds_off == 0) {
        set_origin(y, x, z);
        draw_view_window();
        copy_screen_range(1, screen, screen + 0xb400);
    }
    fan_effect(x, y, z, range, arg_5, arg_6);
    if (sounds_off == 0) {
        play_sound(sound, 0x3f, 0xa0);
        play_dimmed_sprite_anim(range);
        if (DAT_000922f0 != 0) {
            fill_byte_plane();
        }
        refresh_unit_view();
        draw_view_window();
        copy_screen_range(1, screen, screen + 0xb400);
        DAT_000922f0 = 0;
    }
    if (unit_effect != 0) {
        ignite_cells_in_window();
    } else if (use_smoke != 0) {
        smoke_cells_in_window();
    } else {
        if (keep_slots == 0) {
            free_slots_above_cell_threshold();
        }
        mark_entries_facing_point(keep_slots, x, y, z);
        if (keep_slots == 0) {
            start_spreads_in_window();
        }
    }
    step = effect_steps;
    i = 0;
    while (step->x != -1 && i < MAX_STEPS) {
        set_origin(step->y, step->x, step->z);
        if (sounds_off == 0) {
            if (DAT_000922f0 != 0) {
                fill_byte_plane();
            }
            draw_view_window();
            copy_screen_range(1, screen, screen + 0xb400);
            DAT_000922f0 = 0;
        }
        use_smoke = step->flag;
        fan_effect(step->x, step->y, step->z, step->arg_4, step->arg_5,
                     step->arg_6);
        if (sounds_off == 0) {
            play_sound(sound, 0x3f, 0xa0);
            play_dimmed_sprite_anim(range);
            if (DAT_000922f0 != 0) {
                fill_byte_plane();
            }
            refresh_unit_view();
            draw_view_window();
            copy_screen_range(1, screen, screen + 0xb400);
            DAT_000922f0 = 0;
        }
        if (use_smoke != 0) {
            smoke_cells_in_window();
        } else {
            if (keep_slots == 0) {
                free_slots_above_cell_threshold();
            }
            mark_entries_facing_point(keep_slots, x, y, z);
            if (keep_slots == 0) {
                start_spreads_in_window();
            }
        }
        step++;
        effect_playing = 0;
        i++;
    }
    if (sounds_off == 0) {
        mark_cells_with_bit2();
    }
    effect_playing = 0;
    no_op(13);
}
