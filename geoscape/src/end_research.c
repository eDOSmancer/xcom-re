#include "game.h"

#define FREE 0xff                /* nothing in this slot */
#define TEXT_COLOUR 0x8b

/*
 * @0002e840: research project `project` is done; base `base` did it. Adds
 * its points to the month, makes the entries of the encyclopaedia known that
 * belong to it, and works out which projects, products and facility it opens.
 * Shows the new projects, then the new products and the new facility, each
 * list with a button that goes to the screen for them. show is 2 when the
 * entries are to be shown at once. The counters race, id, k and wanted do
 * several jobs one after the other.
 */
void end_research(short project, short show, short base)
{
    short k;
    short race;           /* race of the alien; later an entry number */
    short i;
    char *name;
    short any;
    short id;             /* small font?; later the button pressed */
    struct table22 *rec;
    char *label;
    short small;
    short button;
    struct slot_entry *slot;
    short facility;
    struct info_entry *entry;
    short y;
    struct item_rec *item;
    short wanted;         /* value of the race's entry; later a product */

    rec = &research_table[project];
    facility = FREE;
    slot = location;
    shown_base = base;

    for (k = 0; k < 50; k++, slot++) {
        if (slot->kind == 3 && slot->unit == base ) {
            selected_base = k;
            break;
        }
    }
    monthly_research_points[game_month] += rec->points;
    for (i = 0; i < 4; i++) {
        research_queue[i] = FREE;
        queue_ids[i] = FREE;
    }
    if (rec->first_03 != 0) {
        /* a live alien */
        race = rec->first_03;
        race--;
        switch (rec->second_04) {
        case 1:
        case 2:
            break;
        case 4:
            pick_random_entry(5, show);
            break;
        case 3:
            pick_random_entry(8, show);
            break;
        case 5:
            pick_random_entry(6, show);
            queue_record(41);
            break;
        case 6:
        case 7:
            break;
        }
        if (research_table[56].bit_12 == 0) {
            queue_record(56);
        }
        if (rec->second_04 < 3 && research_table[56].bit_0a != 0
            && research_table[57].bit_12 == 0) {
            queue_record(57);
        }
        if (rec->second_04 == 1 && research_table[57].bit_0a != 0
            && research_table[58].bit_12 == 0) {
            queue_record(58);
        }
        if (race == 2) {
            queue_record(40);
        }
        if (race == 0 && rec->second_04 < 3) {
            queue_record(40);
        }
    }
    if (rec->first_03 != 0) {
        wanted = (rec->id_07 - 1) * 2;
        for (i = 0, entry = up_table; i < 116; i++, entry++) {
            if (entry->group == 5 && entry->value == wanted) {
                if (show == 2 && entry->listed == 0) {
                    show_info_entry(i);
                }
                if (entry->listed == 0) {
                    monthly_research_points[game_month] += 50;
                }
                entry->listed = 1;
                break;
            }
        }
    }
    for (race = 0, entry = up_table; race < 116; race++, entry++) {
        if (entry->group == rec->kind_06 && entry->value == rec->id_07
            && (rec->first_03 == 0 || entry->rank == rec->second_04)) {
            break;
        }
    }
    if (race != 116) {
        entry->listed = 1;
        if (show == 2) {
            show_info_entry(race);
        }
    }

    if (project == 15 || project == 17 || project == 18 || project == 25) {
        if (research_table[15].bit_0a != 0
            && research_table[17].bit_0a != 0
            && research_table[18].bit_0a != 0
            && research_table[25].bit_0a != 0) {
            queue_record(19);
        }
    }
    if (project == 25) {
        queue_by_id(88);
        queue_record(59);
    }
    if (project == 17) {
        queue_by_id(80);
    }
    if (project == 18) {
        queue_by_id(81);
    }
    if (project == 59) {
        queue_by_id(90);
    }
    if (project == 60) {
        queue_by_id(91);
    }
    if (project == 61) {
        queue_by_id(92);
    }
    if (research_table[60].bit_12 == 0
        && research_table[17].bit_0a != 0
        && research_table[15].bit_0a != 0
        && research_table[59].bit_0a != 0) {
        queue_record(60);
    }
    if (research_table[61].bit_12 == 0
        && research_table[60].bit_0a != 0
        && research_table[18].bit_0a != 0) {
        queue_record(61);
    }
    if (project == 19) {
        queue_record(26);
    }
    if (project == 26) {
        queue_record(27);
        queue_by_id(204);
    }
    if (project == 27) {
        queue_record(28);
        queue_record(38);
        queue_by_id(201);
    }
    if (project == 38) {
        facility = 12;
    }
    if (project == 28) {
        queue_by_id(202);
    }
    if (project == 0) {
        queue_record(29);
    }
    if (project == 29) {
        queue_record(30);
        queue_by_id(31);
    }
    if (project == 30) {
        queue_record(31);
        queue_by_id(32);
    }
    if (project == 31) {
        queue_record(32);
        queue_by_id(33);
    }
    if (project == 32) {
        queue_record(35);
        queue_by_id(4);
        queue_by_id(12);
        up_table[13].listed = 1;
    }
    if (project == 35) {
        facility = 9;
    }
    if (project == 1) {
        queue_by_id(38);
    }
    if (project == 2) {
        queue_by_id(39);
    }
    if (project == 14) {
        queue_by_id(59);
    }
    if (project == 16) {
        queue_by_id(61);
    }
    if (research_table[10].bit_0a != 0
        && research_table[11].bit_0a != 0) {
        queue_by_id(55);
        queue_by_id(56);
        queue_record(34);
    }
    if (project == 34) {
        queue_record(37);
        queue_by_id(3);
        queue_by_id(9);
    }
    if (project == 37) {
        facility = 11;
    }
    if (research_table[12].bit_0a != 0
        && research_table[13].bit_0a != 0) {
        queue_by_id(57);
        queue_by_id(58);
    }
    if (research_table[10].bit_0a != 0
        && research_table[11].bit_0a != 0
        && research_table[26].bit_0a != 0) {
        queue_by_id(14);
        queue_by_id(95);
        up_table[15].listed = 1;
    }
    if (research_table[4].bit_0a != 0
        && research_table[5].bit_0a != 0) {
        queue_record(33);
        queue_by_id(49);
        queue_by_id(50);
    }
    if (research_table[6].bit_0a != 0
        && research_table[7].bit_0a != 0) {
        queue_record(33);
        queue_by_id(51);
        queue_by_id(52);
    }
    if (research_table[8].bit_0a != 0
        && research_table[9].bit_0a != 0) {
        queue_by_id(53);
        queue_by_id(54);
    }
    if (project == 33) {
        queue_record(36);
        queue_by_id(5);
    }
    if (project == 36) {
        facility = 10;
    }
    if (research_table[33].bit_0a != 0
        && research_table[26].bit_0a != 0) {
        queue_by_id(13);
        up_table[14].listed = 1;
    }
    if (project == 41) {
        facility = 15;
    }
    if (project == 40) {
        facility = 14;
        queue_record(39);
        queue_record(3);
    }
    if (project == 39) {
        facility = 13;
    }
    if (project == 3) {
        queue_by_id(40);
    }

    show_index_box(project);
    load_background_picture(5);
    load_palette_set(2);
    draw_box(10, 16, 180, 288, 240);
    if (research_queue[0] != FREE) {
        text_centre_x = 160;
        text_wrap_width = 270;

        draw_text(game_text[184], 240, 20, 0, 0);
        y = 56;
        for (k = 0; k < 4; k++) {
            if (research_queue[k] != FREE) {
                text_centre_x = 160;
                name = get_entry_label(research_queue[k]);
                if (settings.language == 1) {
                    small = 1;
                } else {
                    small = 0;
                }
                draw_text(name, TEXT_COLOUR, y, 0, small);
                research_table[research_queue[k]]. flags_12 |= 1;
                y += 16;
            }
        }
    }
    draw_button(148, 80, 14, 160, 134, game_text[77]);
    draw_button(164, 80, 14, 160, 134, game_text[727]);
    copy_to_screen(1);
    wait_for_flag();
    do {
        button = poll_button_click();
    } while (button == 0);
    if (button == 2) {
        set_palette_set(2);
        wait_for_flag();
        project_screen(base);
        set_palette_set(1);
        init_counters();
    }

    if (queue_ids[0] != FREE || facility != FREE) {
        load_background_picture(17);
        load_palette_set(7);
        draw_box(10, 16, 180, 288, 240);
        any = 0;
        text_centre_x = 160;
        text_wrap_width = 270;

        label = game_text[185];
        draw_text(label, 240, 20, 0, 0);

        for (y = 56, i = 0; i < 4; i++) {
            if (queue_ids[i] != FREE) {
                any = 1;
                text_centre_x = 160;

                label = lookup_graphic(queue_ids[i]);
                if (settings.language == 1) {
                    id = 1;
                } else {
                    id = 0;
                }
                draw_text(label, TEXT_COLOUR, y, 0, id);
                for (wanted = 0, item = product_table; wanted < 35;
                    wanted++, item++) {
                    if (item->graphic_id == queue_ids[i]) {
                        item->flag_10 = 0;
                        break;
                    }
                }
                y += 16;
            }
        }
        if (facility != FREE) {
            text_centre_x = 160;
            draw_text(game_text[facility_table[facility].text_index],
                TEXT_COLOUR, y, 0, 0);
            facility_table[facility].buildable = 1;
        }
        draw_button(148, 80, 14, 160, 134, game_text[77]);
        if (any != 0) {
            draw_button(164, 80, 14, 160, 134, game_text[728]);
        }
        copy_to_screen(1);
        wait_for_flag();
        do {
            id = poll_button_click();
        } while (id == 0);
        if (id == 2) {
            set_palette_set(2);
            wait_for_flag();
            base_screen_loop(base);
            set_palette_set(1);
            init_counters();
        }
    }
    mark_records_by_code();
}
