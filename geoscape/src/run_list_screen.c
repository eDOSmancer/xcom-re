#include "game.h"

#define MARK_WIDTH 11  /* pixels of one mark image (mark_images) */
#define MARK_HEIGHT 8
#define MARK_BYTES 88
#define SCREEN_WIDTH 320
#define SCROLL_DELAY 25 /* retraces to wait before a held arrow repeats */

/* Waits `count` retraces, or until the button is released. */
static void wait_busy(short count)
{
    short waited;

    for (waited = 0; waited < count; waited++) {
        if (mouse_button == 0) {
            return;
        }
        wait_retraces(1);
    }
}


/* Draws the images of all marks on the current row. */
static void draw_marks(void)
{
    short j;
    unsigned char *pixel;
    unsigned char *image;
    short row;
    short col;

    for (j = 0; j < mark_count; j++) {
        image = mark_images + mark_pos[j].y * MARK_BYTES;
        pixel = shadow_screen + list_row_y * SCREEN_WIDTH + mark_pos[j].x;
        for (row = 0; row < MARK_HEIGHT; row++) {
            for (col = 0; col < MARK_WIDTH; col++) {
                *pixel = *image + list_shade;
                pixel++;
                image++;
            }
            pixel += SCREEN_WIDTH - MARK_WIDTH;
        }
    }
}


/* Marks image j on the row at `line` as clicked and turns its shades round. */
static void invert_mark(short left, short line, short j)
{
    unsigned char *pixel;
    short row;
    short col;
    short value;

    pixel = shadow_screen + line * SCREEN_WIDTH + left;
    mark_clicked = j + 1;
    for (row = 0; row < MARK_HEIGHT; row++) {
        for (col = 0; col < MARK_WIDTH; col++) {
            value = *pixel;
            value = list_shade + list_shade + 4 - value;
            *pixel = value;
            pixel++;
        }
        pixel += SCREEN_WIDTH - MARK_WIDTH;
    }
}


/*
 * @00025750: run a scrolling list screen until a row or a button is picked.
 * `draw` is the screen's callback: it is called with event 1 to set the
 * layout globals and fill list_items, with 2 to draw the frame and titles,
 * and with 3 once for every visible row (list_item, list_row_y). The list
 * starts at row first_row; the picked entry goes to picked_item (-1 if
 * none), the button to picked_button.
 * Built with inline expansion; the three helpers above are inferred from it,
 * and so are the start values of has_scrollbar, i, mark_x and x.
 */
void run_list_screen(void (*draw)(short event, short arg_2), short arg_2,
                     short first_row)
{
    short has_scrollbar = 0;
    short i = 0;
    short visible_rows;
    short mark_x = 0;
    short click;
    short done;
    short j;
    short y;
    short repeating;
    short scrolled_down;
    short selected;
    short scrolled_up;
    short x = 0;

    selected = -1;
    done = 0;
    list_first_row = first_row;
    has_scrollbar = 0;
    repeating = 0;
    scrolled_up = 0;
    list_count = 0;
    mark_clicked = 0;
    mark_count = 0;
    draw(1, arg_2);
    scrolled_down = 0;
    if (list_frame_flag != 0) {
        animate_box(box_top, box_left, box_height, box_width,
                     window_top, window_left, window_height, window_width,
                     anim_steps, list_shade);
    }
    visible_rows = (list_button_y - list_first_row_y - 16) / list_row_height;
    if (list_count > visible_rows) {
        has_scrollbar = 1;
    }
    while (done == 0) {
        draw_box(window_top, window_left, window_height, window_width,
                 (unsigned char)list_shade);
        draw(2, arg_2);
        list_row_y = window_top + 8 + list_first_row_y;
        for (i = list_first_row;
             i < list_count && i < visible_rows + list_first_row; i++) {
            list_item = list_items[i];
            draw(3, arg_2);
            if (mark_count != 0) {
                draw_marks();
            }
            list_row_y += list_row_height;
        }
        if (has_scrollbar) {
            if (list_first_row > 0) {
                draw_shaded_block(arrow_up_shades, list_shade,
                                  window_top + 9 + list_first_row_y,
                                  window_left + window_width - 20,
                                  scrolled_up);
            }
            if (list_first_row + visible_rows < list_count) {
                draw_shaded_block(arrow_down_shades, list_shade,
                                  window_top + list_button_y - 19,
                                  window_left + window_width - 20,
                                  scrolled_down);
            }
        }
        click = mouse_button;
        y = mouse_y;
        x = mouse_x;
        selected = -1;
        if (x > window_left && x < window_left + window_width - 24
            && y > window_top + list_first_row_y + 8
            && y < visible_rows * list_row_height + window_top + 8
                   + list_first_row_y
            && y < list_count * list_row_height + window_top + 8
                   + list_first_row_y) {
            selected = (y - list_first_row_y - 8 - window_top)
                    / list_row_height
                + list_first_row;
            darken_rect(selected - list_first_row, list_row_height,
                        window_top + list_first_row_y + 8, window_left + 8,
                        window_width - 32);
        }
        if (click == 1 && mark_count != 0) {
            for (j = 0; j < mark_count; j++) {
                if (selected != -1) {
                    mark_x = mark_pos[j].x;
                    if (mark_x < x && x < mark_x + MARK_WIDTH) {
                        invert_mark(mark_x,
                            window_top + list_first_row_y + 8
                                + (selected - list_first_row)
                                    * list_row_height,
                            j);
                    }
                }
            }
        }
        copy_to_screen(1);
        if (mark_clicked != 0) {
            if (mark_was_clicked != 0) {
                wait_retraces(1);
            } else {
                wait_busy(SCROLL_DELAY);
            }
            mark_was_clicked = 1;
        } else {
            mark_was_clicked = 0;
        }
        picked_button = poll_button_click();
        if (picked_button != 0) {
            selected = -1;
            done = 1;
        }
        box_count = 0;
        scrolled_up = 0;
        scrolled_down = 0;
        if (has_scrollbar) {
            if (click != 0) {
                if (x > window_left + window_width - 20
                    && x < window_left + window_width - 4) {
                    if (y > window_top + 8 + list_first_row_y
                        && y < window_top + 24 + list_first_row_y
                        && list_first_row > 0) {
                        list_first_row--;
                        scrolled_up = 1;
                        if (repeating != 0) {
                            wait_retraces(1);
                        } else {
                            wait_busy(SCROLL_DELAY);
                        }
                        repeating = 1;
                    }
                    if (y > window_top + list_button_y - 20
                        && y < window_top + list_button_y - 4
                        && list_first_row + visible_rows < list_count) {
                        list_first_row++;
                        scrolled_down = 1;
                        if (repeating != 0) {
                            wait_retraces(1);
                        } else {
                            wait_busy(SCROLL_DELAY);
                        }
                        repeating = 1;
                    }
                }
            } else {
                repeating = 0;
            }
        }
        if (click == 1 && selected != -1
            && x < window_left + window_width - 8) {
            break;
        }
    }
    box_count = 0;
    if (selected != -1) {
        picked_item = list_items[selected];
    } else {
        picked_item = -1;
    }
}
