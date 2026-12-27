#include <string.h>
#include "game.h"

#define BASE_COUNT 8
#define SQUARES 6            /* a base is 6 x 6 squares */
#define FACILITY_KINDS 17    /* kinds above that are not announced */
#define NOT_BUILDING 0xff    /* days_left of a finished square */
#define PROJECT_COUNT 96
#define SOLDIER_COUNT 250
#define SLOT_COUNT 50
#define SLOT_KIND_BASE_RAID 4   /* slots of this kind are checked every day */
#define PICTURE_REPORT 0x11
#define PALETTE_REPORT 7
#define COLOUR_REPORT 0xf0
#define SHADE_BUTTON 0x86

/*
 * @0002b0a0: daily upkeep of the bases. Counts down the days of every
 * facility under construction and shows a report (once per kind in a row)
 * when one is finished. Finished projects are reported through
 * end_research after one two-button question; wounded soldiers heal by a
 * day; slots of kind 4 add to the totals and now and then call
 * attach_unit_to_slot for the region they are over.
 * Inferred from the register allocation: that n and j serve twice, the start
 * value of j, and the int text_no.
 */
void daily_base_update(void)
{
    short last_module = -1;
    short colour;
    short n;      /* number of the base, then the scientists of an order */
    struct base_rec *rec = baselist;
    short j = 0;  /* column of the grid, then the project */
    short owner;
    char text[140];
    short box = 0;
    struct slot_entry *slot;
    int text_no;
    short i;
    short kind;
    struct soldier_rec *soldier = soldierlist;
    short region;
    short row;
    short button;

    for (n = 0; n < BASE_COUNT; n++, rec++) {
        if (rec->unused) {
            continue;
        }
        for (row = 0; row < SQUARES; row++) {
            for (j = 0; j < SQUARES; j++) {
                if (rec->days_left[row][j] == 0
                    || rec->days_left[row][j] == NOT_BUILDING) {
                    continue;
                }
                rec->days_left[row][j]--;
                if (rec->days_left[row][j] != 0) {
                    continue;
                }
                update_base_detection(n);
                if (rec->module[row][j] >= FACILITY_KINDS) {
                    continue;
                }
                kind = rec->module[row][j];
                if (kind == last_module) {
                    continue;
                }
                strcpy(text, game_text[178]);
                text_no = facility_table[kind].text_index;
                strcat(text, game_text[text_no]);
                strcat(text, game_text[179]);
                strcat(text, rec->name);
                strcat(text, game_text[180]);
                colour = COLOUR_REPORT;
                load_background_picture(PICTURE_REPORT);
                load_palette_set(PALETTE_REPORT);
                animate_box(0x5a, 0x70, 0x14, 0x20, 0x14, 0x20, 0xa0, 0x100,
                    0x14, colour);
                text_centre_x = 0xa0;
                text_wrap_width = 0xf0;
                text_centre_y = 0x5a;
                draw_text(text, (unsigned char)colour, 0x40, 0x50, 0);
                draw_button(0x9a, 0x64, 0x12, 0x78, SHADE_BUTTON,
                    game_text[77]);
                last_module = kind;
                copy_to_screen(1);
                wait_for_flag();
                do {
                    button = poll_button_click();
                } while (button == 0);
                time_scale = 1;
                time_steps_left = 1;
                redraw_needed = 1;
            }
        }
    }
    /* Research and production orders count down by their step. */
    for (owner = 0; owner < BASE_COUNT; owner++) {
        for (j = 0; j < PROJECT_COUNT; j++) {
            if (baseprojects[owner].entry[j] == 0) {
                continue;
            }
            n = baseprojects[owner].scientists[j];
            if (n >= baseprojects[owner].entry[j]) {
                baseprojects[owner].entry[j] = 0;
                baseprojects[owner].scientists[j] = 0;
                if (research_table[j].first_03 == 0) {
                    research_table[j].bit_0a = 1;
                }
                if (box == 0) {
                    box = two_button_box();
                }
                end_research(j, box, owner);
                redraw_needed = 1;
            } else {
                baseprojects[owner].entry[j] -= n;
            }
        }
    }
    for (i = 0; i < SOLDIER_COUNT; i++, soldier++) {
        if (soldier->rank != -1 && soldier->recovery_days != 0) {
            soldier->recovery_days--;
        }
    }
    for (slot = location, i = 0; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind == SLOT_KIND_BASE_RAID) {
            add_to_second_totals(slot->longitude, slot->latitude, 5);
            if ((unsigned short)random_upto(100) < 6) {
                region = find_region(slot->longitude, slot->latitude);
                attach_unit_to_slot(region, 7, 0, i);
            }
        }
    }
}
