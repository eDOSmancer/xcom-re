#include "game.h"

/*
 * @000245f0: screen of toggle lists in six pages. Draws the list of the
 * current page (a button for each entry, marked when it is switched on)
 * and the page title, then waits for a click: a click on a button toggles
 * the entry, a click on the page tabs changes page, the last tab leaves.
 */
void toggle_pages_screen(void)
{
    short i;
    short shade;
    short small;
    short colour;
    short dim;
    short width;
    short y;
    short x;
    unsigned short rows;     /* labels on the vertical axis of the graph */

    dim = 6;
    colour = 137;
    clear_screen(1);
    box_count = 0;
    set_palette_set(3);
    width = 80;
    for (;;) {
        clear_screen(1);
        shade = 16;
        if (graph_page == 2 || graph_page == 4 || graph_page == 5) {
            y = 0;
            for (i = 0; i < 16; i++) {
                if (toggles_pages_2_4_5[i] != 0) {
                    draw_button(y, 0, 11, 70, shade,
                                 game_text[diplom_table[i].name]);
                    reverse_box_pixels(i);
                } else {
                    draw_button(y, 0, 11, 70, dim,
                                 game_text[diplom_table[i].name]);
                }
                y += 11;
                shade += 8;
            }
            if (toggles_pages_2_4_5[i] != 0) {
                draw_button(y, 0, 11, 70, shade, game_text[161]);
                reverse_box_pixels(16);
            } else {
                draw_button(y, 0, 11, 70, dim, game_text[161]);
            }
            box_count = 0;
        } else if (graph_page == 1 || graph_page == 3) {
            y = 0;
            for (i = 0; i < 15; i++) {
                if (toggles_pages_1_3[i] != 0) {
                    draw_button(y, 0, 11, width, shade,
                                 game_text[region_text_id[i]]);
                    reverse_box_pixels(i);
                } else {
                    draw_button(y, 0, 11, width, dim,
                                 game_text[region_text_id[i]]);
                }
                y += 11;
                shade += 8;
            }
            if (toggles_pages_1_3[15] != 0) {
                draw_button(y, 0, 11, width, shade, game_text[161]);
                reverse_box_pixels(15);
            } else {
                draw_button(y, 0, 11, width, dim, game_text[161]);
            }
            box_count = 0;
        } else if (graph_page == 6) {
            y = 0;
            if (toggles_page_6[0] != 0) {
                draw_button(y, 0, 11, width, shade, game_text[162]);
                reverse_box_pixels(0);
            } else {
                draw_button(y, 0, 11, width, dim, game_text[162]);
            }
            shade += 8;
            y += 11;
            if (toggles_page_6[1] != 0) {
                draw_button(y, 0, 11, width, shade, game_text[163]);
                reverse_box_pixels(1);
            } else {
                draw_button(y, 0, 11, width, dim, game_text[163]);
            }
            shade += 8;
            y += 11;
            if (toggles_page_6[2] != 0) {
                draw_button(y, 0, 11, width, shade, game_text[164]);
                reverse_box_pixels(2);
            } else {
                draw_button(y, 0, 11, width, dim, game_text[164]);
            }
            shade += 8;
            y += 11;
            if (toggles_page_6[3] != 0) {
                draw_button(y, 0, 11, width, shade, game_text[165]);
                reverse_box_pixels(3);
            } else {
                draw_button(y, 0, 11, width, dim, game_text[165]);
            }
            shade += 8;
            y += 11;
            if (toggles_pages_2_4_5[0] != 0) {
                draw_button(y, 0, 11, width, shade, game_text[704]);
                reverse_box_pixels(4);
            } else {
                draw_button(y, 0, 11, width, dim, game_text[704]);
            }
            box_count = 0;
        }

        /* page title */
        unpack_picture(graphs_pictures, shadow_screen);
        text_centre_x = 208;
        small = settings.language != 0;
        if (graph_page == 1) {
            draw_text(game_text[166], colour, 28, 0, (unsigned char)small);
        }
        if (graph_page == 2) {
            draw_text(game_text[167], colour, 28, 0, (unsigned char)small);
        }
        if (graph_page == 3) {
            draw_text(game_text[168], colour, 28, 0, (unsigned char)small);
        }
        if (graph_page == 4) {
            draw_text(game_text[169], colour, 28, 0, (unsigned char)small);
        }
        if (graph_page == 5) {
            draw_text(game_text[162], colour, 28, 0, 0);
            text_centre_x = 113;
            draw_text("$1000's", colour, 30, 0, 1);
        }
        if (graph_page == 6) {
            draw_text(game_text[170], colour, 28, 0, 0);
            text_centre_x = 113;
            draw_text("$1000's", colour, 30, 0, 1);
        }
        rows = 10;
        if (graph_page < 5) {
            x = rows;
        } else if (graph_page == 5) {
            x = 50;
        } else {
            x = 250;
        }
        draw_graph(x, 12, rows, 208, 145, 125, 175, graph_page);
        copy_to_screen(1);
        wait_for_flag();
        while (mouse_button == 0) {
            ; /* VOID */
        }

        pick_y = click_y;
        pick_x = click_x;
        left_clicks_taken = take_counter(1);
        right_clicks_taken = take_counter(2);
        if (graph_page == 2 || graph_page == 4 || graph_page == 5) {
            if (left_clicks_taken == 1 && pick_x < 70) {
                i = pick_y / 11;
                if (i < 17) {
                    if (toggles_pages_2_4_5[i] != 0) {
                        toggles_pages_2_4_5[i] = 0;
                    } else {
                        toggles_pages_2_4_5[i] = 1;
                    }
                }
            }
        } else if (graph_page == 1 || graph_page == 3) {
            if (left_clicks_taken == 1 && pick_x < 70) {
                i = pick_y / 11;
                if (i < 16) {
                    if (toggles_pages_1_3[i] != 0) {
                        toggles_pages_1_3[i] = 0;
                    } else {
                        toggles_pages_1_3[i] = 1;
                    }
                }
            }
        } else if (graph_page == 6) {
            if (left_clicks_taken == 1 && pick_x < 70) {
                i = pick_y / 11;
                if (i < 5) {
                    if (toggles_page_6[i] != 0) {
                        toggles_page_6[i] = 0;
                    } else {
                        toggles_page_6[i] = 1;
                    }
                }
            }
        }
        if (left_clicks_taken != 0 && pick_x > 96 && pick_y < 32) {
            i = (pick_x - 64) / 32;
            if (i == 7) {
                break;
            }
            graph_page = i;
        }
    }
    box_count = 0;
    clear_screen(1);
    set_palette_set(1);
}
