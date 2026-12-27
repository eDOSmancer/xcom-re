#include <string.h>
#include "game.h"

#define ENTRY_COUNT 116
#define PICKED 2             /* the bit "listed" of the flags */

/*
 * @000456a0: show the encyclopaedia entry `index` on its own screen: the
 * picture of the entry, then the page that its group needs, with buttons to
 * leave (1) and for the previous (2) and the next entry (3) that is listed.
 * height is the height of the three buttons.
 */
void show_info_entry(short index)
{
    short shade;
    short palette;
    struct info_entry *rec;
    char name[] = "geograph/up000.spk";
    short height;
    short button = 0;

    height = 14;
    for (;;) {
        button = 0;
        rec = up_table + index;
        clear_screen(1);
        if (rec->picture) {
            name[12] = rec->picture / 10 + '0';
            name[13] = rec->picture % 10 + '0';
            loaded_picture = -1;
            strcpy(data_dir, dir_arg);
            load_data_file(picture_buffer, name);
            unpack_picture(picture_buffer, shadow_screen);
        }
        switch (rec->group) {
        case 0:
            if (index < 5) {
                draw_kind_stats(index);
                shade = 0xf0;
                palette = 4;
            } else {
                shade = 0x10;
                palette = 5;
                draw_stat_row((short *)rec);
            }
            break;
        case 1:
            shade = 0x51;
            palette = 4;
            draw_sheet((struct sheet_rec *)rec);
            break;
        case 2:
        case 3:
            shade = 0x90;
            palette = 5;
            if (rec->value > 99) {
                show_man_picture((short *)rec);
            } else {
                draw_kind_sheet((struct request *)rec);
            }
            break;
        case 4:
            shade = 0x40;
            palette = 2;
            draw_info_page((struct info_ref *)rec);
            break;
        case 5:
            shade = 0x51;
            palette = 4;
            draw_two_line_label((short *)rec);
            break;
        case 6:
            shade = 0x51;
            draw_caption((struct caption_rec *)rec);
            palette = 4;
            break;
        case 7:
            shade = 0x51;
            palette = 4;
            draw_entry_lines((struct entry_08 *)rec);
            break;
        case 8:
            shade = 0x86;
            palette = 1;
            draw_craft_type_page((struct request *)rec);
            break;
        }
        draw_button(5, 5, 14, 30, shade, game_text[77]);
        draw_button(5, 40, 14, 30, shade, "<<");
        draw_button(5, 75, 14, 30, shade, ">>");
        set_palette_set(palette);
        copy_to_screen(1);
        while (button == 0) {
            button = poll_button_click();
        }
        switch (button) {
        case 2:
            do {
                index--;
                if (index == -1) {
                    index = ENTRY_COUNT - 1;
                }
            } while (up_table[index].listed == 0);
            break;
        case 3:
            do {
                index++;
                if (index == ENTRY_COUNT) {
                    index = 0;
                }
            } while (up_table[index].listed == 0);
            break;
        case 1:
            clear_screen(0);
            clear_screen(1);
            set_palette_set(1);
            return;
        }
    }
}


/*
 * @00045a40: make palette set `set` current. Set 0 is only recorded. A new
 * set other than 0 clears screen 0 and loads its 256 palette entries from
 * mode_palettes; set 1 starts at the table's first byte.
 */
void set_palette_set(short set)
{
    if (set != shown_palette_set) {
        if (set != 0) {
            clear_screen(0);
            set_palette_range(mode_palettes + (set - 1) * 774, 0, 0x100);
        }
        shown_palette_set = set;
    }
}
