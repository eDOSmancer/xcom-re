#include "game.h"

#define SOUND_BASE 12
#define SOUND_VOLUME 0x3f
#define SOUND_PAN 0xa0
#define VIEW_BYTES 0xb400   /* 144 lines of 320 pixels */

/*
 * End the animation of one door at once: the wall becomes its other
 * record, which is marked in is_open.
 */
static void finish_door(struct door_anim *door)
{
    unsigned char *cell;
    struct mcd_rec *rec;

    cell = cell_address(door->x, door->y, door->level);
    cell += door->layer;
    rec = &mcd_records[*cell];
    *cell = rec->alt_mcd;
    mcd_records[rec->alt_mcd].is_open = 1;
    door->layer = 0;
}


/*
 * @0003a090: the current unit opens the door between its cell and the cell
 * (next_step_y, next_step_x). In mode 1 a UFO door slides: up to three
 * neighbouring door cells are entered in opening_doors and animated by four
 * redraws of the view, or finished at once when nobody sees them. In mode 2
 * a plain door swings: its record moves to the other wall of the cell.
 *
 * Inferred: the local 'level' in the first of the three equal blocks.
 */
void open_door(short mode)
{
    short side;
    short level;
    short i;
    unsigned char *cell;
    struct mcd_rec *rec;

    play_sound(mode + SOUND_BASE, SOUND_VOLUME, SOUND_PAN);
    if (mode == 1) {
        opening_doors[0].layer = 1;
        if (next_step_x == current_x) {
            opening_doors[0].layer = 2;
        }
        opening_doors[0].y = current_y;
        opening_doors[0].x = current_x;
        opening_doors[0].level = current_z;
        if (next_step_y > current_y || next_step_x > current_x) {
            opening_doors[0].y = next_step_y;
            opening_doors[0].x = next_step_x;
        }
        if (current_entry->in_group != 0) {
            cell = cell_address(opening_doors[0].x,
                    opening_doors[0].y, opening_doors[0].level);
            if (opening_doors[0].layer == 1) {
                rec = &mcd_records[cell[1]];
                if (rec->ufo_door == 0) {
                    opening_doors[0].x += 1;
                }
            } else {
                rec = &mcd_records[cell[2]];
                if (rec->ufo_door == 0) {
                    opening_doors[0].y++;
                }
            }
        }
        opening_doors[0].frame = 0;
        if (opening_doors[0].layer == 1) {
            opening_doors[1].y = opening_doors[0].y + 1;
            opening_doors[1].x = opening_doors[0].x;
        } else {
            opening_doors[1].x = opening_doors[0].x + 1;
            opening_doors[1].y = opening_doors[0].y;
        }
        cell = cell_address(opening_doors[1].x,
                opening_doors[1].y, opening_doors[0].level);
        rec = &mcd_records[cell[opening_doors[0].layer]];
        if (rec->ufo_door != 0) {
            side = 1;
            level = opening_doors[0].level;
            opening_doors[1].level = level;
            opening_doors[1].frame = 0;
            opening_doors[1].layer = opening_doors[0].layer;
        } else {
            if (opening_doors[0].layer == 1) {
                opening_doors[1].y -= 2;
            } else {
                opening_doors[1].x -= 2;
            }
            cell = cell_address(opening_doors[1].x,
                    opening_doors[1].y, opening_doors[0].level);
            rec = &mcd_records[cell[opening_doors[0].layer]];
            if (rec->ufo_door != 0) {
                opening_doors[1].level = opening_doors[0].level;
                opening_doors[1].frame = 0;
                side = -1;
                opening_doors[1].layer = opening_doors[0].layer;
            }
        }
        if (opening_doors[1].layer != 0) {
            if (opening_doors[0].layer == 1) {
                opening_doors[2].y = opening_doors[1].y + side;
                opening_doors[2].x = opening_doors[0].x;
            } else {
                opening_doors[2].x = opening_doors[1].x + side;
                opening_doors[2].y = opening_doors[0].y;
            }
            cell = cell_address(opening_doors[2].x,
                    opening_doors[2].y, opening_doors[0].level);
            rec = &mcd_records[cell[opening_doors[0].layer]];
            if (rec->ufo_door != 0) {
                opening_doors[2].level = opening_doors[0].level;
                opening_doors[2].frame = 0;
                opening_doors[2].layer = opening_doors[0].layer;
            } else {
                side *= 3;
                if (opening_doors[0].layer == 1) {
                    opening_doors[2].y -= side;
                } else {
                    opening_doors[2].x -= side;
                }
                cell = cell_address(opening_doors[2].x,
                        opening_doors[2].y, opening_doors[0].level);
                rec = &mcd_records[cell[opening_doors[0].layer]];
                if (rec->ufo_door != 0) {
                    opening_doors[2].level = opening_doors[0].level;
                    opening_doors[2].frame = 0;
                    opening_doors[2].layer = opening_doors[0].layer;
                }
            }
        }
        current_unit->bit_0 = 0;
        DAT_0008d53e = 0;
        if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
            clip_right = 0x140;
            for (i = 0; i < 4; i++) {
                clip_left = 0;
                clip_right = 0x140;
                clip_top = 0;
                clip_bottom = 0x90;
                draw_view_window();
                copy_screen_range(1, screen, screen + VIEW_BYTES);
            }
        } else {
            if (opening_doors[0].layer != 0) {
                finish_door(&opening_doors[0]);
            }
            if (opening_doors[1].layer != 0) {
                finish_door(&opening_doors[1]);
            }
            if (opening_doors[2].layer != 0) {
                finish_door(&opening_doors[2]);
            }
        }
        current_unit->bit_0 = 1;
    }
    if (mode == 2) {
        opening_doors[0].y = current_y;
        opening_doors[0].x = current_x;
        opening_doors[0].level = current_z;
        if (next_step_y > current_y || next_step_x > current_x) {
            opening_doors[0].y = next_step_y;
            opening_doors[0].x = next_step_x;
        }
        side = (unsigned char)(next_step_y != current_y);

        side++;
        cell = cell_address(opening_doors[0].x,
                opening_doors[0].y, opening_doors[0].level);
        rec = &mcd_records[cell[side]];
        if (side == 1) {
            cell[2] = rec->alt_mcd;
            cell[1] = 0;
        } else {
            cell[1] = rec->alt_mcd;
            cell[2] = 0;
        }
        current_unit->bit_0 = 0;
        DAT_0008d53e = 0;
        if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
            clip_left = 0;
            clip_right = 0x140;
            clip_top = 0;
            clip_bottom = 0x90;
            draw_view_window();
            copy_screen_range(1, screen, screen + VIEW_BYTES);
        }
        current_unit->bit_0 = 1;
    }
    DAT_00073a1c = 1;
    DAT_000726bc = 0;
}
