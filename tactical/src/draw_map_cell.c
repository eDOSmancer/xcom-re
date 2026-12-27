#include "game.h"

#define LINE_BYTES 320
#define SPRITE_WIDTH 32
#define NO_ENTRY 0xff
#define FULL_DARK 16
#define WEST_WALL 1          /* layers of a cell; 0 is the floor */
#define NORTH_WALL 2
#define OBJECT 3
#define DOOR_FRAMES 4
#define CELL_SIZE 16         /* steps across a cell */
#define LEVEL_HEIGHT 24
#define NUMBER_COLOUR 0x10

/*
 * @00040b40: look up the sprite's offset in table[index], add base to it
 * and draw the sprite at (x, y).
 */
void draw_indexed_sprite(short index, int base, unsigned short *table,
    short y, short x, short flags)
{
    int data;

    data = table[index];
    data += base;
    draw_tile_clipped(x, y, data, flags);
}


/* inferred: one picture of the cursor, expanded in place */
static void draw_cursor_part(short index, short y, short x)
{
    unsigned short offset;

    offset = cursor_table[index];
    draw_picture_clipped(x, y, cursor_pictures + offset, SPRITE_WIDTH);
}


/*
 * @000401b0: draw one map cell with all that lies or stands on it at (row,
 * col) of the screen: the four layers of terrain from first_layer on, with
 * the doors that are opening, the back of the cursor, the item, the unit,
 * the hit, the marks of the shot, fire or smoke, the front of the cursor and
 * the numbers of the planned path. mark_plane to map_at_cell point at the
 * cell in the maps. Outside the map only the picture outside_picture is drawn,
 * on the lowest level. No layer sets `light` there. An item, a unit or smoke
 * on such a cell would have a chance brightness, in the original too; the view
 * planes are empty outside the map, so it does not come to that.
 */
void draw_map_cell(short row, short col, short cell_y, short cell_x,
                   short level)
{
    short seen;
    short place_y;
    unsigned char *cell;
    short place_level;
    unsigned char has_west_wall;
    short place_x;
    unsigned char tile;
    short under_cursor;
    short old_clip_left;
    short layer;
    short step;
    short light;
    unsigned char phase;
    struct mcd_rec *rec;
    unsigned char number;
    short picture;
    short shade;

    old_clip_left = clip_left;
    under_cursor = 0;
    if (cell_x >= 0 && cell_x < grid_width && cell_y >= 0
            && cell_y < grid_height) {
        cell = (unsigned char *)map_at_cell + first_layer;
        seen = *seen_cell;
        if (seen > 3) {
            shade = *source_cell;
            if (*source_2_cell < shade) {
                shade = *source_2_cell;
            }
        } else {
            shade = FULL_DARK;
        }
        has_west_wall = 0;
        for (layer = first_layer; layer < 4; layer++, cell++) {
            clip_left = old_clip_left;
            if (layer == OBJECT && trace_active != 0) {
                draw_unit_marks(row, col, cell_y, cell_x, level, 1);
            }
            if (mouse_on_map != 0 && layer == OBJECT && level >= view_z) {
                if (screen_mode == 1 && current_entry->in_group != 0) {
                    if ((cell_y - view_y == mouse_cell_dy
                            || cell_y - view_y == mouse_cell_dy + 1)
                            && (cell_x - view_x == mouse_cell_dx
                            || cell_x - view_x == mouse_cell_dx + 1)) {
                        under_cursor = 1;
                    }
                } else if (cell_y - view_y == mouse_cell_dy
                        && cell_x - view_x == mouse_cell_dx) {
                    under_cursor = 1;
                }
                if (under_cursor != 0) {
                    if (level > view_z) {
                        picture = 2;
                        draw_cursor_part(picture, row, col);
                    } else if (cursor_kind != 4) {
                        if (*entry_plane == NO_ENTRY) {
                            picture = 0;
                        } else {
                            picture = frame_blink;
                        }
                        draw_cursor_part(picture, row, col);
                    }
                }
            }
            tile = *cell;
            rec = &mcd_records[tile];
            light = shade;
            if (rec->ufo_door || rec->door) {
                if (layer == WEST_WALL && (seen & 1) != 0 && light > 3) {
                    light = 3;
                }
                if (layer == NORTH_WALL && (seen & 2) != 0 && light > 3) {
                    light = 3;
                }
            }
            if (layer == WEST_WALL && tile != 0) {
                has_west_wall = 1;
            }
            if (layer == NORTH_WALL && has_west_wall != 0 && tile != 0) {
                clip_left = col + SPRITE_WIDTH / 2;
                if (old_clip_left > clip_left) {
                    clip_left = old_clip_left;
                }
            }
            phase = anim_frame_phase;
            if (rec->ufo_door != 0) {
                phase = 0;
            }
            if (opening_doors[0].layer != 0 && cell_y == opening_doors[0].y
                    && cell_x == opening_doors[0].x
                    && level == opening_doors[0].level
                    && layer == opening_doors[0].layer) {
                phase = opening_doors[0].frame;
                opening_doors[0].frame++;
                if (opening_doors[0].frame == DOOR_FRAMES) {
                    *cell = rec->alt_mcd;
                    if (rec->ufo_door != 0) {
                        mcd_records[rec->alt_mcd].is_open = 1;
                    }
                    opening_doors[0].layer = 0;
                }
            }
            if (opening_doors[1].layer != 0 && cell_y == opening_doors[1].y
                    && cell_x == opening_doors[1].x
                    && level == opening_doors[1].level
                    && layer == opening_doors[1].layer) {
                phase = opening_doors[1].frame;
                opening_doors[1].frame++;
                if (opening_doors[1].frame == DOOR_FRAMES) {
                    *cell = rec->alt_mcd;
                    if (rec->ufo_door != 0) {
                        mcd_records[rec->alt_mcd].is_open = 1;
                    }
                    opening_doors[1].layer = 0;
                }
            }
            if (opening_doors[2].layer != 0 && cell_y == opening_doors[2].y
                    && cell_x == opening_doors[2].x
                    && level == opening_doors[2].level
                    && layer == opening_doors[2].layer) {
                phase = opening_doors[2].frame;
                opening_doors[2].frame++;
                if (opening_doors[2].frame == DOOR_FRAMES) {
                    *cell = rec->alt_mcd;
                    if (rec->ufo_door != 0) {
                        mcd_records[rec->alt_mcd].is_open = 1;
                    }
                    opening_doors[2].layer = 0;
                }
            }
            number = rec->frame[phase];
            if (tile != 0) {
                draw_indexed_sprite(number, (int)rec->pictures,
                    rec->picture_offsets,
                                    row - rec->p_level, col, light);
            }
        }
    } else if (level == grid_levels - 1) {
        draw_picture_clipped(col, row, outside_picture, SPRITE_WIDTH);
    }
    if (*slot_plane != NO_ENTRY) {
        drawn_item = &key_slots[*slot_plane];
        phase = item_kinds[drawn_item->kind].floorob_index;
        draw_indexed_sprite(phase, (int)floorob_pictures, floorob_table,
                            row + drawn_item->field_09[2], col, light);
    }
    if (*entry_plane != NO_ENTRY) {
        found_entry = &entries[*entry_plane];
        if (found_entry->in_group != 0) {
            draw_unit_by_kind(found_entry->source, row, col, 0, light,
                              found_entry->part);
        } else {
            draw_unit_by_kind(found_entry->source, row, col, 0, light, 0);
        }
        if (found_entry == current_entry) {
            blink_selection(row, col);
        }
    }
    if (hit_anim_left != 0 && target_y == cell_y && target_x == cell_x
            && target_z == level && hit_anim_left < 5) {
        draw_indexed_sprite(4 - hit_anim_left, (int)hit_pictures, hit_table,
                            row, col, 0);
    }
    if (trace_active != 0) {
        draw_unit_marks(row, col, cell_y, cell_x, level, 0);
    }
    if (*mark_plane != -1) {
        drawn_mark = &cell_marks[*mark_plane];
        if (drawn_mark->blast_kind == 1) {
            number = marker_frame + drawn_mark->frame_offset;
            if (number > 3) {
                number -= 4;
            }
            draw_indexed_sprite(number, (int)smoke_pictures, smoke_table,
                                row, col, 0);
        } else {
            number = anim_phase + drawn_mark->frame_offset;
            if (number > 3) {
                number -= 4;
            }
            number += drawn_mark->count_03 / 6 + 8;
            draw_indexed_sprite(number, (int)smoke_pictures, smoke_table,
                                row, col, light);
        }
    }
    if (under_cursor != 0) {
        if (level > view_z) {
            draw_cursor_part(5, row, col);
        } else {
            if (cursor_kind != 4) {
                picture += 3;
            } else if (*entry_plane != NO_ENTRY) {
                picture = 7 + marker_frame;
            } else {
                picture = 6;
            }
            draw_cursor_part(picture, row, col);
            if (cursor_kind > 0 && cursor_kind < 4) {
                draw_picture_clipped(col, row, cursor_pictures
                        + *(cursor_table + 9 + cursor_kind * 2
                            + frame_blink), SPRITE_WIDTH);
            }
        }
    }
    if (path_shown != 0) {
        for (step = 1; step <= path_step_count; step++) {
            place_x = path_records[step * 3] / CELL_SIZE;
            place_y = path_records[step * 3 + 1] / CELL_SIZE;
            place_level = path_records[step * 3 + 2] / LEVEL_HEIGHT;
            if (place_y == cell_y && place_x == cell_x
                    && place_level == level) {
                draw_cursor_part(7, row, col);
                if (row > 0 && row < 136 && col > 0 && col < 305) {
                    draw_small_number(step, NUMBER_COLOUR, screen
                            + row * LINE_BYTES + col + 7);
                }
            }
        }
    }
}
