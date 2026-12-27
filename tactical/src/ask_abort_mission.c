#include <string.h>
#include "game.h"

/* The original expands strcpy in place. */
#pragma intrinsic(strcpy)

#define ENTRY_COUNT 80
#define PANEL_HEIGHT 0x90
#define PANEL_WIDTH 0x140    /* the width of the screen */
#define PANEL_COLOUR 6
#define TARGET_ENTRY 1       /* where the units came in */
#define TARGET_EXIT 13       /* the way out of a mission of kind 4 */
#define EXIT_MISSION 4

/*
 * @0002df80: ask whether the player wants to leave the battle. Counts the
 * living units of side 0 that stand on a way out (terrain of target type 1,
 * or 13 in a mission of kind 4) and those that do not, shows both numbers
 * unless the mission is of kind 2, and waits for a click on one of the two
 * buttons. The first one ends the battle: mission_aborted is set and the
 * result is worked out. An entry that is part of a large unit counts only
 * once. value is first the terrain number of a cell, then the button. In
 * languages other than 0 the small letters are used.
 */
void ask_abort_mission(void)
{
    struct entry14 *entry;
    short value;
    short is_small;
    short text_colour;
    short count_b = 0;
    short count_a = 0;
    short i;
    struct mcd_rec *floor;

    text_colour = 1;
    for (i = 0, entry = entries; i < ENTRY_COUNT; i++, entry++) {
        if (entry->is_active != 0 && entry->side == 0
            && (entry->in_group == 0 || entry->part == 0)) {
            value = *cell_address(entry->x, entry->y,
                    entry->level);
            floor = &mcd_records[value];
            if ((floor->target_type == TARGET_ENTRY
                 && mission_state.mission_mode != EXIT_MISSION)
                || (floor->target_type == TARGET_EXIT
                    && mission_state.mission_mode == EXIT_MISSION)) {
                count_a++;
            } else {
                count_b++;
            }
        }
    }
    wait_for_flag();
    value = 0;
    if (title_loaded == 0) {
        strcpy(data_dir, dir_arg);
        load_data_file(load_buffer, "ufograph/tac00.scr");
        title_loaded = 1;
    }
    draw_box(0, 0, PANEL_HEIGHT, PANEL_WIDTH, PANEL_COLOUR);
    is_small = language != 0;
    if (mission_state.mission_mode != 2) {
        print_number_at(count_a, text_colour, 25, 60, is_small);
        draw_text(game_text[120], text_colour, 25, -1, is_small);
        print_number_at(count_b, text_colour, 50, 60, is_small);
        draw_text(game_text[121], text_colour, 50, -1, is_small);
    }
    text_centre_x = PANEL_WIDTH / 2;
    draw_text(game_text[122], text_colour, 75, 0, 0);
    box_count = 0;
    draw_button(110, 16, 16, 120, text_colour, game_text[77]);
    draw_button(110, 184, 16, 120, text_colour, game_text[88]);
    copy_to_screen(1);
    while (value == 0) {
        value = click_box_under_mouse();
    }
    if (value == 1) {
        mission_aborted = 1;
        tally_battle_result();
    }
    mouse_check_due = 0;
}
