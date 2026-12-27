#include "game.h"

/* Between half of count and one and a half times count, at random. */
static short pick_amount(short count)
{
    return count / 2 + random_upto(count);
}


/*
 * @00019b20: the project screen of base `base`. Shows the list
 * research_list_screen; in mode 1 it also shows list_table22_screen, and each
 * pick
 * that show_entry_screen accepts gets a value in the project record of the
 * base.
 * The astore entries that match the pick are cleared. Ends by clearing the
 * screen when mode 2 is set.
 */
void project_screen(short base)
{
    short second;
    short k;
    short first;
    short value;

    load_background_picture(5);
    first = 0;
    second = 0;
    load_palette_set(2);
    clear_screen(1);
    shown_base = base;
    for (;;) {
        run_list_screen(research_list_screen, 0, first);
        first = list_first_row;
        wait_for_flag();
        if (picked_button == 2) {
            break;
        }
        if (picked_button == 1) {
            for (;;) {
                run_list_screen(list_table22_screen, 0, second);
                wait_retraces(1);
                second = list_first_row;
                if (picked_button == 1) {
                    break;
                }
                if (picked_item != -1
                    && show_entry_screen(picked_item) != 0) {
                    value = pick_amount(research_table[picked_item].count);
                    baseprojects[base].entry[picked_item] = value;

                    if (research_table[picked_item].first_03 != 0) {
                        for (k = 0; k < 50; k++) {
                            if (alienstore[k].first
                                    == research_table[picked_item].first_03
                                && alienstore[k].second
                                    == research_table[picked_item].second_04
                                && alienstore[k].base == selected_base) {
                                alienstore[k].first = 0;
                                break;
                            }
                        }
                    }
                    assign_scientists(base, picked_item);
                }
            }
        } else if (picked_item != -1) {
            assign_scientists(base, picked_item);
        }
    }
    clear_screen(1);
}
