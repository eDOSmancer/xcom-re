#include "game.h"

#define LIST_LEFT 0x50         /* left edge of the button and list lines */
#define SOLDIER_COUNT 250      /* records of soldier.dat */
#define BASE_COUNT 8           /* records of base.dat */
#define BASE_SIDE 6            /* squares of a base in each direction */
#define SLOT_COUNT 50          /* records of the slot table */
#define PSI_LAB_FACILITY 14    /* facility code in base.module (psi lab) */
#define LAB_POINTS_EACH 10     /* points for each built facility */

/* the unit or base number of a slot */
static short location_unit(int slot)
{
    return location[slot].unit;
}


/*
 * @00024e10: the psi lab turn. Each soldier in a psi lab of a base that has
 * a built psi lab gains psi strength (initial[9]), with a smaller gain once
 * the strength is high. Then the screen lists the bases with a lab and lets
 * the player put soldiers into the lab or take them out. Nothing is done
 * when no base has a built lab. `n` counts the labs, then the soldiers and
 * the slots, and holds the first line of the list; `value` is the small print
 * flag and then the button.
 */
void psi_lab_screen(void)
{
    short lab_points[BASE_COUNT];
    short list_slot[BASE_COUNT];
    short count;
    struct base_rec *base;
    short col;
    short done;
    struct soldier_rec *soldier;
    struct slot_entry *slot;
    short row;
    short n;
    short y;
    short value;

    base = baselist;
    soldier = soldierlist;
    n = done = 0;
    for (count = 0; count < BASE_COUNT; base++, count++) {
        lab_points[count] = 0;
        if (!base->unused) {
            for (row = 0; row < BASE_SIDE; row++) {
                for (col = 0; col < BASE_SIDE; col++) {
                    if (base->module[row][col] == PSI_LAB_FACILITY
                        && base->days_left[row][col] == 0) {
                        n++;
                        lab_points[count] += LAB_POINTS_EACH;
                    }
                }
            }
        }
    }
    if (n != 0) {
        for (n = 0; n < SOLDIER_COUNT; n++, soldier++) {
            if (soldier->rank != -1) {
                soldier->psi_gain = 0;
                if (soldier->in_psi_lab != 0) {
                    if (lab_points[location[soldier->base].unit] != 0) {
                        if (soldier->initial[9] > 0x32) {
                            soldier->psi_gain = random_upto(2) + 1;
                        } else if (soldier->initial[9] > 0x10) {
                            soldier->psi_gain = random_upto(7) + 5;
                        } else {
                            soldier->psi_gain = random_upto(8) + 0x10;
                        }
                        soldier->initial[9] += soldier->psi_gain;
                    } else {
                        soldier->in_psi_lab = 0;
                    }
                }
            }
        }
        clear_screen(1);
        clear_screen(0);
        set_palette_set(2);
        do {
            load_background_picture(1);
            load_palette_set(8);
            draw_box(0, 0, 200, 320, 0xf7);
            text_centre_x = 160;
            value = settings.language != 0;
            draw_text(game_text[793], 0xdb, 16, 0, value);
            y = 40;
            draw_button(174, LIST_LEFT, 14, 160, 0xdb, game_text[77]);
            count = 0;
            for (n = 0, slot = location; n < SLOT_COUNT; n++) {
                if (slot->kind == 3) {
                    shown_base = slot->unit;
                    if (lab_points[shown_base] != 0) {
                        draw_button(y, LIST_LEFT, 14, 160, 0xf7,
                            baselist[shown_base].name);
                        list_slot[count++] = n;
                        y += 16;
                    }
                }
                slot++;
            }
            copy_to_screen(1);
            wait_for_flag();
            do {
                value = poll_button_click();
            } while (value == 0);
            if (value <= 1) {
                break;
            }
            selected_base = list_slot[value - 2];
            n = 0;
            shown_base = location_unit(selected_base);
            for (;;) {
                run_list_screen(soldier_panel, lab_points[shown_base], n);
                n = list_first_row;
                if (picked_button != 0) {
                    break;
                }
                if (picked_item != -1) {
                    if (soldierlist[picked_item].in_psi_lab != 0) {
                        soldierlist[picked_item].in_psi_lab = 0;
                    } else if (psi_lab_count < lab_points[shown_base]) {
                        soldierlist[picked_item].in_psi_lab = 1;
                    }
                    wait_for_flag();
                }
            }
        } while (done == 0);
        clear_screen(1);
        clear_screen(0);
        set_palette_set(1);
    }
}
