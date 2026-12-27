#include "game.h"

/* Links shown on the screen, and zones inside the window of one link. */
#define LINK_COUNT 4
#define ZONE_COUNT 7

/*
 * @00030870: handle a click on the windows of the links. A closed link is a
 * box at the left edge, 24 columns apart, and a click opens it. In an open
 * window the click is looked up in the table of zones.
 */
void click_links(void)
{
    struct link_rec *link;
    short k;
    short y0;
    short x0;
    short i;
    int top; /* upper edge of the box of a closed link */

    if (left_clicks_taken == 0 || link_count == 0) {
        return;
    }
    for (i = 0, link = interdata; i < LINK_COUNT; i++, link++) {
        if (link->flag == 0) {
            if (link->is_expanded == 0) {
                top = i * 24;
                if (pick_y >= top + 4 && pick_y < top + 24
                    && pick_x >= 4 && pick_x < 0x24) {
                    link_screen_on = 0;
                    link->is_expanded = 1;
                    return;
                }
            } else if (link->field_6e == 0) {
                y0 = link->win_top;
                x0 = link->win_left;
                if (pick_y >= y0 && pick_y < y0 + 0x60
                    && pick_x >= x0 && pick_x < x0 + 0xa0) {
                    if (link->field_70 == 0) {
                        for (k = 0; k < ZONE_COUNT; k++) {
                            if (pick_y >= y0 + link_hit_zones[k].line_from
                                && pick_y < y0 + link_hit_zones[k].line_to
                                && pick_x >= link_hit_zones[k].column_from + x0
                                && pick_x < x0 + link_hit_zones[k].column_to) {
                                break;
                            }
                        }
                        switch (k) {
                        case 0:
                            if (link->anim_frame == 0 && link->field_6e == 0) {
                                if (link->distance >= 0x230) {
                                    link_screen_on = 0;
                                    link->is_expanded = 0;
                                } else {
                                    link->text_id = 9;
                                    link->text_steps_left = 0x32;
                                }
                            }
                            break;
                        case 1:
                            link->field_1a = 0;
                            break;
                        case 2:
                            link->field_1a = 1;
                            break;
                        case 3:
                            link->field_1a = 2;
                            break;
                        case 4:
                            link->field_1a = 3;
                            break;
                        case 5:
                            link->field_1a = 4;
                            break;
                        case 6:
                            link->field_70 = 1;
                            break;
                        }
                        if (k > 0 && k < 6) {
                            link->text_steps_left = 0x32;
                            link->text_id = k;
                        }
                    } else {
                        link->field_70 = 0;
                    }
                }
            }
        }
    }
}
