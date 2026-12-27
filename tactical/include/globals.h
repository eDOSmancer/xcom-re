/* Shared variables: one extern per line, followed by a comment with @ and its address. */
extern unsigned char *outside_picture; /* @00072718: the picture for a cell outside the map */
extern struct cell_mark *drawn_mark; /* @0008ca98: the mark that is drawn */
extern struct key_slot *drawn_item; /* @0008ca9c: the item that is drawn */
extern struct mission_state mission_state; /* @0008cb1c: missdat/mission.dat, 170 bytes; comes from the geoscape and goes back */
extern volatile int mouse_off; /* @00070ca0 */
extern int cursor_hidden; /* @00070ca4 */
extern volatile int cursor_ack; /* @00070ca8 */
extern volatile int last_mouse_x; /* @00070c8c */
extern volatile int last_mouse_y; /* @00070c90 */
extern volatile int mouse_button; /* @00070c7c: busy-wait flag, changed outside the waiting code */
extern unsigned char *small_font; /* @0008caf4 */
extern unsigned char char_width[256]; /* @0007343a */
extern unsigned char *text_x; /* @0008caf0 */
extern RMC_BLK Regs; /* @00093758 */
extern char *Music; /* @000936e0 */
extern short NumBuffers; /* @00074e30 */
extern long Counters[8]; /* @000936a4 */
extern short BufferPriorities[8]; /* @00093634 */
extern short left_clicks_taken; /* @0008d0dc: cleared by init_counters */
extern short right_clicks_taken; /* @0008d0da: cleared by init_counters */
extern short MaxSoundBuffers; /* @00074c5e */
extern short SamplePlaying[50]; /* @00093644 */
extern char *Pointers[8]; /* @00093684 */
extern short AUTOINITDMA; /* @00074e1e */
extern struct CONFIG *Config; /* @00093750 */
extern short DMALOAD; /* @00074e22 */
extern short SampleAge[50]; /* @00074d64 */
extern unsigned short BufferPlaying[8]; /* @000936c4 */
extern short SampleResident[50]; /* @00074d24 */
extern int DAT_00070cb0; /* @00070cb0: high half of what init_mouse returns in edx */
extern struct mouse_setup active_mouse_setup; /* @00070cb4: the record given to start_mouse */
extern short max_edge; /* @0008d48a: cleared by glyph_width */
extern long *map; /* @0008cac0: base address of the 4-byte cells */
extern signed char light_table[][11]; /* @00072f28: level left after a kind of terrain, by level and kind */
extern short action_index; /* @000723dc: set to 1 when a cell is asked for outside the grid */
extern short level_cells; /* @0008d0f6: step between z planes of the grid */
extern short grid_levels; /* @0008d0f8: limit for z (z must be below it) */
extern short grid_height; /* @0008d0fa: limit for y (y must be below it) */
extern short grid_width; /* @0008d0fc: limit for x, and the step between rows */
extern char grid_base[]; /* @0008f644: first cell of the grid */
extern short ramp_countdown; /* @0008d0e2: countdown, reloaded from ramp_count_max */
extern short ramp_count_min; /* @0008d0ec */
extern short ramp_count_max; /* @0008d0de */
extern unsigned short DAT_000723d0; /* @000723d0 */
extern long ramp_error; /* @00073a68 */
extern long ramp_value; /* @00073a64 */
extern long ramp_full; /* @00073a60 */
extern short ramp_step; /* @00073a58: step counter, 0 to 8 */
extern long ramp_level; /* @00073a5c: level */
extern short ramp_rate; /* @00073a6c */
extern short unit_load_limit; /* @00073a6e */
extern short ramp_direction; /* @000723ca: step direction, -1, 0 or 1 */
extern short level_direction; /* @000723cc: direction at level 0 */
extern short major_is_longer; /* @000723ce */
extern char data_dir[]; /* @00092307: directory prefix put before file names */
extern long last_file_size; /* @00072704: length of the file last read by load_data_file */
extern short view_y; /* @000723aa: first map row shown, stored as y - 10 */
extern short view_x; /* @000723ac: first map column shown, stored as x - 1 */
extern short view_z; /* @000723ae: the third value, stored as given */
extern short line_major_dist; /* @0008d0e0: twice the major step count */
extern short line_minor_dist; /* @0008d0ee: twice the minor step count */
extern struct entry14 entries[80]; /* @00086914 */
extern char *currentbuffer; /* @00074c58: the DMA buffer */
extern short BuffXor; /* @00074e20: cleared with the DMA flags */
extern unsigned short Stereo; /* @00074e1c: 1 when the stereo play mode is on */
extern short SampleVol[8]; /* @000932f4 */
extern short LeftVols[8]; /* @000932d4 */
extern short RightVols[8]; /* @000932e4 */
extern short Surround[8]; /* @00093494 */
extern char number_text[]; /* @0007395c: "123456" in the original; digits are written here */
extern unsigned char *DAT_0008ca7c; /* @0008ca7c */
extern struct key_slot key_slots[170]; /* @00085e74: slots, after the mark records */
extern unsigned char *seemap; /* @0008cab4: one flag byte per cell of the grid, bit 2 is tested */
extern long last_file_length; /* @0007f74c: length of the last file size stored, rounded up to 16 */
extern struct battle_unit battle_units[80]; /* @00086d74: all units */
extern short scroll_speed; /* @00073e0e: option word, copied to option_words[0] */
extern short move_speed; /* @000922da: option word, copied to option_words[1] */
extern short xcom_move_speed; /* @00073e10: option word, copied to option_words[2] */
extern short alien_move_speed; /* @00073e12: option word, copied to option_words[3] */
extern short fire_speed; /* @00073e14: option word, copied to option_words[4] */
extern short scroll_type; /* @00073e18: option word, copied to option_words[5] */
extern short reserve_mode; /* @00073e1a: display mode, 0 to 2 (other values too) */
extern short option_words[6]; /* @0008d2c0: the six option words, written as one block */
extern struct battle_unit *current_unit; /* @0008b028 */
extern struct battle_item_kind *item_kinds; /* @0008afe4 */
extern struct entry14 *current_entry; /* @0008b02c */
extern unsigned char *screen; /* @0008b024: first pixel of the screen, 320 per line */
extern unsigned char frame_styles[][9]; /* @00073938: nine colours a style: 8 ring colours, then the fill (at offset 8) */
extern int SoundInitted; /* @00074c60: set by SoundInit when the sound is up */
extern short TimerCounter; /* @00074c56: counts down by TICK_AMOUNT on each timer tick */
extern unsigned short FootCount; /* @00074c54: steps counted by the timer */
extern short *Semaphore; /* @00074e24: the driver's semaphore */
extern SNDSTRUC *Sound; /* @0009374c: the sound structure given to the driver */
extern char *scang_tiles; /* @0008caa8: pointer to the tile table, 16 bytes per 4x4 tile */
extern short screen_mode; /* @000723b8: non-zero while the marker may be drawn */
extern unsigned char blink_phase; /* @00072d4c: blink phase, 0 or 1, flipped on every call */
extern unsigned char marker_draw_script[]; /* @000747d4: draw script of the marker */
extern unsigned char sample_priority[50]; /* @000936e8: priority of each sample id */
extern unsigned short new_priority; /* @000937c0: priority of the sample being loaded */
extern short play_buffer; /* @000937bc: buffer chosen for the sample */
extern short sample_slot; /* @000937be: slot the sample is loaded into */
extern long sample_offset[50]; /* @00093304: offset of each sample in sound\sample.cat */
extern short buffer_priority[50]; /* @00074ce4: priority of each loaded slot */
extern long sample_length[50]; /* @000934a4: length of each sample */
extern int load_length; /* @00074e2c: length of the sample being loaded, at most 40000 */
extern char *sample_buffers[50]; /* @00074c64: data buffer of each slot */
extern unsigned short buffer_length[50]; /* @00074da4: length of each loaded slot */
extern short line_error; /* @0008d0e4: error term of the line, reduced by the minor count each step */
extern short line_step_y; /* @0008d0e8: step of the minor coordinate when the error is not positive */
extern short line_step_x; /* @0008d0ea: step of the major coordinate when the error is not positive */
extern short line_points; /* @0008d0f0: points written so far, 2 or 3 per step */
extern short DAT_0008d0f2; /* @0008d0f2: step of the minor coordinate when the error is positive */
extern short DAT_0008d0f4; /* @0008d0f4: step of the major coordinate when the error is positive */
extern int handob_pck; /* @0008cb04 */
extern unsigned short *handob_tab; /* @0008cb14 */
extern short raised_item_dy[8]; /* @00074bcc */
extern short raised_item_dx[8]; /* @00074bdc */
extern short pose_dy[8]; /* @00074c34 */
extern short pose_dx[8]; /* @00074c44 */
extern char prev_char_edges[]; /* @000722f8: four bytes cleared before each print, just before number_text */
extern unsigned char glyph_edges[]; /* @000734db: 8 bytes a glyph, from ' ' */
extern struct entry14 *cursor_entry; /* @00091fe4: current unit position entry */
extern short attack_side; /* @000922d8: turn code written by set_facing_code */
extern short DAT_00073a46; /* @00073a46 */
extern unsigned char smoke_bitmap[]; /* @0008cbc6: bitmap, one bit per cell */
extern unsigned char block_buffer[]; /* @0008d544: bytes copied to the block, row by row */
extern short block_valid; /* @000922ce: zero means nothing is copied */
extern short block_x_end; /* @000922d0: x limit of the block, not included */
extern short block_x_start; /* @000922d2: x of the first column of the block */
extern short block_y_end; /* @000922d4: y limit of the block, not included */
extern short block_y_start; /* @000922d6: y of the first row of the block */
extern struct cell_mark cell_marks[400]; /* @00085064 */
extern unsigned char *source_map; /* @0008cabc: first byte plane, cells indexed as cell_address */
extern unsigned char *source_map_2; /* @0008cab8: second byte plane, same indexing */
extern int cursor_hotspot_x; /* @00070c94 */
extern int cursor_hotspot_y; /* @00070c98 */
extern volatile long left_clicks; /* @00070ea8: left click not yet read */
extern volatile long right_clicks; /* @00070eac: right click not yet read */
extern volatile int click_x; /* @00070eb0: mouse x at the last click */
extern volatile int click_y; /* @00070eb4: mouse y at the last click */
extern volatile int mouse_x; /* @00070c80: mouse x */
extern volatile int mouse_y; /* @00070c84: mouse y */
extern volatile unsigned int tick_count; /* @00070cd0: tick counter */
extern short cursor_x; /* @00073a36: cursor x, stepped by the mode */
extern short cursor_y; /* @00073a38: cursor y, stepped by the mode */
extern short cursor_z; /* @00073a3a: cursor z */
extern short cursor_tile_type; /* @000922f8: the mode of the step */
extern unsigned char DAT_00081285[][62]; /* @00081285: 62-byte records, flag in byte 0 */
extern short start_x; /* @00073a26: x of the first point, in 1/16 cells */
extern short start_y; /* @00073a28: y of the first point, in 1/16 cells */
extern short loaded_mode; /* @000726de: the mode of the loaded files */
extern unsigned char file_name_digit; /* @0007263c: 0 to 2: the digit of a file name */
extern short tactical_screen_loaded; /* @00072d52: 1 once the tactical screen file is loaded */
extern short title_loaded; /* @000738e4 */
extern char file_buffer[]; /* @0007574c: the file buffer */
extern char *load_buffer; /* @0008afe0 */
extern char *man_picture; /* @0008ca78 */
extern char *detbord2_pck; /* @0008ca80 */
extern char *medibord_picture; /* @0008ca88 */
extern char *detbord_pck; /* @0008ca8c */
extern char *unibord_pck; /* @0008ca90 */
extern char *scanbord_picture; /* @0008ca94 */
extern char *bigobs_table; /* @0008cae4 */
extern char *bigobs_pictures; /* @0008cae8 */
extern char *medibits; /* @0008caec */
extern char *smoke_pictures; /* @0008cafc */
extern unsigned short *smoke_table; /* @0008cb0c: offsets into the pictures at smoke_pictures */
extern unsigned char active_side; /* @000723a0 */
extern struct mcd_rec mcd_records[]; /* @00081264: the terrain records in use */
extern short current_z; /* @000723c0: word stored at both ends of the path block */
extern short start_z; /* @00073a2a: current_z is copied here */
extern short DAT_00073a2c; /* @00073a2c: set to 9 by set_path_points */
extern short point_x; /* @00073a2e: x of the second point */
extern short point_y; /* @00073a30: y of the second point */
extern short point_z; /* @00073a32: current_z is copied here */
extern char *detblob_tiles; /* @0008caa4: tile table, 16x16 tiles of 256 bytes one after another */
extern short window_origin_y; /* @00073a1e: y of the origin of the window */
extern short window_origin_x; /* @00073a20: x of the origin of the window */
extern short step_cost; /* @00073a50: running total that the cell costs are added to */
extern short window_left; /* @0007fa1a: first x of the window, set by mark_window_cells */
extern short window_top; /* @0007fa1c: first y of the window, set by mark_window_cells */
extern short window_bottom; /* @0007fa1e: y limit of the window, not included */
extern short window_right; /* @0007fa20: x limit of the window, not included */
extern short DAT_000922f0; /* @000922f0 */
extern char dir_arg[]; /* @00092304: the directory name, copied into data_dir */

extern char *game_text[183]; /* @00092fec: the strings of the language file */
extern short text_centre_x; /* @000726e8: x of the text origin, set before each text */
extern short text_wrap_width; /* @000726ea: lines wrap at this width, set before each text */
extern char *icons_picture; /* @0008caac: packed picture of the panel */
extern short layer_view_mode; /* @000723b0 */
extern short current_y; /* @000723bc: map row of the current unit */
extern short current_x; /* @000723be: map column of the current unit */
extern char *Buffer; /* @00093754: the 3 KB DMA buffer */
extern short step_result; /* @000723c4: result code of the last step: 0, 1, 2, or 12 + display mode */
extern short snap_reserve; /* @00073e1c */
extern short auto_reserve; /* @00073e1e */
extern short aimed_reserve; /* @00073e20 */
extern short neighbour_cells[40]; /* @00089434: rows of three shorts (y, x, direction) from set_neighbour_cells, of four (y, x, z, ring number) from list_cell_neighbours */
extern short DAT_00073a48; /* @00073a48: 1 or 2 selects a mode, tested in refresh_unit_view */

extern struct screen_rect click_boxes[]; /* @0008d2f4: table of 10-byte screen rectangles, indexed by the caller */
extern short box_count; /* @00073e16: number of rectangles in click_boxes */
extern char *spicon_bitmaps; /* @0008cadc: base of the 24 x 32 tile bitmaps, 0x300 bytes each */
extern int master_volume; /* @00074b84: volume given to SetMasterVolume */
extern int data_offset; /* @00074e28: offset of the tune data in the file */
extern unsigned char tune_header_skip; /* @00074e38: one header byte, used as a seek offset */
extern short armour_roll_limit[]; /* @00074710: per unit kind, the limit of its roll: 100, 100, 80, 0, 40, 70, 70, 100 ... */
extern int SegMent; /* @00074e32: selector of the last DOS block, passed to AllocDosMem */
extern short EffectsInCatFile; /* @00074c5c: number of entries in sample.cat */
extern unsigned short probe_dx[]; /* @00074b8e: x offsets of the nine probe points: 0, 7, 0, -7, 0, 7, -7, 7 ... */
extern short probe_dy[]; /* @00074ba0: y offsets of the nine probe points: 0, 0, 7, 0, -7, 7, 7, -7 ... */
extern struct PATCH Patches[]; /* @00074e3b: effect to play for each sound effect number */
extern unsigned char step_foot; /* @00074f99: foot of the next step, 0 or 1 */
extern unsigned char floor_step_effect[]; /* @00074f9a: first of the two step effects for each kind of floor, 1 to 7 */
extern int walked_floor_kind; /* @00072d4e: kind of floor under the walking unit; really a short, `language` lies behind it */
extern struct font font_table[]; /* @00070cd4: the fonts of load_font_files */
extern unsigned char glyph_of_char[]; /* @00070d94: the glyph number of each character, 0xff = none */
extern unsigned short quote_is_open; /* @00070e94: the last quotation mark was an opening one */
extern short cached_item_kind; /* @00074afc: item kind whose sprite is in kind_sprite_buf */
extern short cached_item_frame; /* @00074afe: frame whose sprite is in frame_sprite_buf */
extern char kind_sprite_buf[]; /* @000923e8: sprite buffer of the first panel cache */
extern char frame_sprite_buf[]; /* @000929e8: sprite buffer of the second panel cache */
extern short cell_scores[10]; /* @0008d0a8: one score per cell */
extern short DAT_000723c8; /* @000723c8: set to 1 for the entries that need a redraw */
extern short DAT_000723de; /* @000723de: display mode of the turn: 1 shows it with collect_sector_entries */
extern unsigned char DAT_000726f0; /* @000726f0 */
extern unsigned char path_shown; /* @000726f1 */
extern short DAT_000726f2; /* @000726f2 */
extern short hit_terrain; /* @000922fa */
extern short hit_unit; /* @000922fc */
extern short current_index; /* @000723c2: the index of the entry that is current */

extern unsigned char DAT_00091d58[49][4]; /* @00091d58: 49 entries of four bytes, the first byte 0xff for an unused one */
extern short aim_skill; /* @00073a72 */
extern signed char flagged_slot_list[50]; /* @000756ee: list of up to 50 slot numbers, -1 when unused */

extern char open_mode_rb[]; /* @00070004: "rb" */
extern FILE *fopen(const char *name, const char *mode); /* @0004b1a1 */
extern char msg_open_failed[]; /* @00070008: "Couldn't open file %s" */
extern char iff_form_id[]; /* @00070020: "FORM" */
extern char iff_ilbm_id[]; /* @00070028: "ILBM" */
extern char msg_use_iffconv[]; /* @000700c8: "Use IFFCONV to fix ILBM(Amiga...)" */
extern char iff_bmhd_id[]; /* @00070064: "BMHD" */
extern char iff_body_id[]; /* @000700fc: "BODY" */
extern char msg_no_body_chunk[]; /* @00070104: "ILBM/PBM file doesn't seem to ..." */
extern char msg_not_ilbm[]; /* @000700ac: "%s is not an ILBM/PBM file" */
extern short testing_line; /* @00074b8c: 1 while a position is being tested */


extern unsigned char shade_phase; /* @000726e4: added to the shade colour of each cell */
extern unsigned char mouse_check_due; /* @000722fd: cleared after build_action_rows */
extern unsigned char reselecting; /* @00073a12 */

extern short record_index[]; /* @000923a4: 21 entries cleared, then one per record of route_steps */
extern unsigned char route_steps[]; /* @00092350: 4-byte records, the first byte of each is copied */
extern short route_last_index; /* @000923d8: last index copied, -1 means none */
extern short best_route_cost; /* @000923da: set from route_cost */
extern short route_cost; /* @00074af4 */
extern short found_index; /* @0008d490: index of the entry found by find_entry_at */
extern struct entry14 *found_entry; /* @0008caa0: the entry found by find_entry_at, or the end of the table */
extern short walk_steps[60]; /* @0008d494: 20 slots of 6 bytes: a, b, c */
extern struct click_rect mouse_regions[21]; /* @00072d54: screen regions */
extern short mouse_cell_dy; /* @000723a2: cell under the mouse: rows from view_y */
extern short mouse_cell_dx; /* @000723a4: cell under the mouse: columns from view_x */
extern short mouse_on_map; /* @000723a6: mode flag, the search runs only when it is 1 */

extern short saved_click_x; /* @0008d0d6: x of the view, 48 to 267 is used */
extern short saved_click_y; /* @0008d0d8: y of the view, 16 to 179 is used */

extern short DAT_00075720; /* @00075720 */
extern short DAT_00075722; /* @00075722 */
extern short DAT_00075724; /* @00075724 */
extern short DAT_00075726; /* @00075726 */
extern short visible_count; /* @00075736 */
extern short DAT_00075738; /* @00075738 */
extern short has_current_slot; /* @0007573a */
extern short has_field33_slot; /* @0007573c */
extern short nearest_x; /* @0007573e */
extern short nearest_y; /* @00075740 */
extern short nearest_level; /* @00075742 */
extern short walk_result; /* @000726f4 */
extern short anim_phase; /* @0008d0d4: view step, cycles 0 to 3 while the view moves */
extern unsigned char redraw_view; /* @000722fc: non-zero while the mode files are shown */
extern unsigned char hit_anim_left; /* @000726b8: counts down to 0 */
extern unsigned char anim_frame_phase; /* @000726b9: counts 0 to 7 */
extern unsigned char result_steps_left; /* @000726ba: steps of the result code, 24 to 0 */
extern short frame_blink; /* @00072d48: toggles between 0 and 1 */
extern short marker_frame; /* @00072d4a: counts 0 to 3 */
extern short battle_ended; /* @00073a76: non-zero ends the loop */
extern short pattern_step; /* @000746f0: counts up to 11 */
extern short route_count; /* @000727d6: count of the 24-byte records */
extern short rect_entry_count; /* @000727d8: count of the 4-byte entries */
extern unsigned char route_records[]; /* @0007facc: records of 24 bytes; byte 3 is the record's id */
extern short marked_index; /* @00073a1a: index of the entry found by find_marked_entry, -1 if none */
extern unsigned char *loftemp_records; /* @0008ca84: base of the 64-byte unit records */
extern char *language_file; /* @0008d2d0: the text file read at start-up, split by the table below */
extern short language; /* @00072d50: language: 0 English, 1 German, 2 French */
extern struct sprite_set unit_sprite_sets[20]; /* @0008aed4: the sprite files of each kind of unit */
extern unsigned char *cursor_pictures; /* @0008caf8: pictures of cursor.pck */
extern unsigned short *cursor_table; /* @0008cb08: offsets of cursor.tab */
extern void *DAT_0008cac4; /* @0008cac4 */
extern void *DAT_0008cac8; /* @0008cac8 */
extern void *DAT_0008cad4; /* @0008cad4 */
extern void *DAT_0008cad8; /* @0008cad8 */
extern void *big_glyphs; /* @0008cacc */
extern unsigned char *hit_pictures; /* @0008cad0 */
extern unsigned short *hit_table; /* @0008cae0 */
extern short label_text_index[]; /* @00072598: 16-bit code per text index, read by draw_label_records */
extern void draw_large_glyph(void *glyph, void *target, int colour); /* @0001487c: like draw_small_glyph, for the large font */

extern short focus_box_size; /* @000746f2 */
extern short attack_table_kind; /* @00073a18 */
extern short clip_right; /* @000922e0 */
extern short clip_left; /* @000922e2 */
extern short clip_bottom; /* @000922e4 */
extern short clip_top; /* @000922e6 */
extern struct cell_ref focus_box_cells[]; /* @00074696: 15 cells for draw_cell_list */
extern struct key_slot *current_key_slot; /* @000723d4 */
extern unsigned char *slot_rows[]; /* @00072590 */
extern short unit_kind_sprite[]; /* @00071f84 */
extern unsigned short DAT_00071fa8[]; /* @00071fa8 */
extern struct cell_ref DAT_00074150[]; /* @00074150: 9 cells for draw_cell_list */
extern short DAT_00071c48; /* @00071c48 */
extern short path_records[]; /* @00092310 */
extern int DAT_00091fe0; /* @00091fe0 */
extern int DAT_00091fdc; /* @00091fdc */
extern unsigned char path_step_count; /* @00074818 */
extern unsigned char DAT_00073a1c; /* @00073a1c */
extern unsigned char DAT_00073a34; /* @00073a34 */
extern unsigned char shot_running; /* @00073a74 */
extern short shot_accuracy; /* @00073a52 */
extern signed char *attack_kind_ptr; /* @000755f0 */
extern unsigned char panel_entries[]; /* @000723e0 */
extern short screen_dx_facing[8]; /* @00071efc */
extern short screen_dy_facing[8]; /* @00071edc */
extern short screen_dy_index[8]; /* @00071f1c */
extern short screen_dx_index[8]; /* @00071f3c */
extern unsigned char candidate_list[]; /* @000755f4 */
extern unsigned char candidate_count; /* @0007574a */
extern unsigned char DAT_0007fadf[]; /* @0007fadf */
extern unsigned char DAT_0007fae2[]; /* @0007fae2 */
extern short text_centre_y; /* @000726ec: y of the centre of the text */
extern unsigned long status_band_pattern[12]; /* @00073904 */
extern int random_seed; /* @00071f5c: seed of next_random */
extern signed char facing_dy[8]; /* @0007342c: y step for each facing */
extern signed char facing_dx[8]; /* @00073434: x step for each facing */
extern short action_costs[]; /* @0008afec */
extern unsigned short view_rects[10][4]; /* @00072dfc */
extern struct entry14 *box_entries[11]; /* @00081238 */
extern short cursor_kind; /* @000723a8 */
extern short origin_search_done; /* @00073a8c */
extern short origin_search_fwd_done; /* @00073a8e */
extern short saved_screen_mode; /* @000723ba */
extern short entry_just_opened; /* @000723d2 */
extern short reserve_time_units; /* @000726fc */
extern short sector_entries; /* @0007572c */
extern short attack_damage; /* @00073a16 */
extern short entry_list[]; /* @00091fe8 */
extern char small_digit_font[]; /* @00071c50: font of the digits 0-9, 15 bytes each: 3 columns, 5 rows, nonzero is ink */
extern unsigned char ring_shades[8]; /* @00073424: the eight ring colours, outermost first */

/* lane only */
extern struct pending_slot pending_hit_slots[20]; /* @00072640 */
extern unsigned char same_level_target; /* @0008d543: flag */
extern short turn_count; /* @000726dc */

/* lane only */
extern short hit_zone; /* @000922dc */

/* lane only */
extern short number_box_count; /* @000723c6 */
extern short item_in_hand; /* @000733e8 */
extern short held_item_right; /* @000733ea */
extern short held_item_left; /* @000733ec */
extern short held_item_rounds; /* @000733ee */
extern struct battle_unit *shown_unit; /* @0008d2d4 */
extern unsigned char *shown_entry; /* @0008d2d8: list passed to place_entry_items */
extern short held_pair_slot; /* @0008d2dc */
extern short held_slot; /* @0008d2de */
extern short moved_entry; /* @0008d2ea */
extern unsigned char use_smoke; /* @0007fa22: a flag; when 0 the first attenuation is doubled */
extern unsigned short image_width; /* @000753e4: fields of the last BMHD chunk */
extern unsigned short image_height; /* @000753e6 */
extern unsigned short image_x; /* @000753e8 */
extern unsigned short image_y; /* @000753ea */
extern unsigned char image_planes; /* @000753ec */
extern unsigned char image_masking; /* @000753ed */
extern unsigned char image_compression; /* @000753ee */
extern struct save_info save_slots[10]; /* @0008d104: save slot records */
extern unsigned char *x1_pictures; /* @0008af7c: ufograph/x1.pck */
extern unsigned short *x1_table; /* @0008af80: ufograph/x1.tab */
extern unsigned char *floorob_pictures; /* @0008cb00 */
extern unsigned short *floorob_table; /* @0008cb10 */
extern unsigned char target_y; /* @0008d100 */
extern unsigned char target_x; /* @0008d0fe */
extern unsigned char target_z; /* @0008d0ff */
extern unsigned char *video_memory; /* @00074b88: video memory */
extern void __far *screen_buffers[2]; /* @0008d0c2: the two screens */
extern unsigned char DAT_00074b00[]; /* @00074b00 */
extern unsigned char *DAT_0008cb18; /* @0008cb18 */
extern struct mouse_setup mouse_init_setup; /* @000722b8: how the mouse starts */
extern unsigned char battle_palette[]; /* @00071fb2: palette, three bytes a colour */
extern unsigned char panel_label_records[][24]; /* @000725a8 */
extern short turn_number; /* @000726e2: number printed in the panel */
extern short floor_level; /* @000726e0: the floor the unit is on */
extern struct cell_ref DAT_00074186[]; /* @00074186: cells for draw_cell_list */
extern struct cell_ref DAT_00073f46[]; /* @00073f46: cells for draw_cell_list */
extern struct cell_ref DAT_000741f2[]; /* @000741f2: cells for draw_cell_list */
extern struct cell_ref DAT_00073f8e[]; /* @00073f8e: cells for draw_cell_list */
extern struct cell_ref DAT_00074270[]; /* @00074270: cells for draw_cell_list */
extern struct cell_ref DAT_00073fe8[]; /* @00073fe8: cells for draw_cell_list */
extern struct cell_ref DAT_000742dc[]; /* @000742dc: cells for draw_cell_list */
extern struct cell_ref DAT_00074030[]; /* @00074030: cells for draw_cell_list */
extern struct cell_ref DAT_00074336[]; /* @00074336: cells for draw_cell_list */
extern struct cell_ref DAT_00074066[]; /* @00074066: cells for draw_cell_list */
extern struct cell_ref DAT_000743a2[]; /* @000743a2: cells for draw_cell_list */
extern struct cell_ref DAT_000740ae[]; /* @000740ae: cells for draw_cell_list */
extern struct cell_ref DAT_00074420[]; /* @00074420: cells for draw_cell_list */
extern struct cell_ref DAT_00074108[]; /* @00074108: cells for draw_cell_list */
extern struct cell_ref DAT_0007448c[]; /* @0007448c: cells for draw_cell_list */
extern struct cell_ref lower_level_cells[]; /* @000744e6: cells for draw_cell_list */

extern short DAT_00073ec2; /* @00073ec2 */
extern short DAT_0008d53e; /* @0008d53e: cleared when a step is done */

extern short box_fill_colour; /* @00073934: colour of the box fill, moves between 32 and 44 */
extern short box_fill_step; /* @00073936: step of box_fill_colour: +1, or -2 at the top */
extern short ramp_distance; /* @000932ce */
extern short ramp_levels; /* @000932d0 */
extern short next_level_dir; /* @000932d2 */
extern short probe_layers[]; /* @00074bb2 */
extern short shot_countdown; /* @00073a3c: set to 3 together with fire_speed */
extern short show_unit_marks; /* @00073a70: set to 1 while the panel is set up */
extern unsigned char *floorob_picture; /* @00091e1c: the picture both drawers get */

extern short step_up; /* @0008d53a */
extern short tile_level; /* @0008d540 */
extern unsigned char DAT_0008129e[]; /* @0008129e: records of 62 bytes by code, flag at byte 0 */
extern short DAT_00071c4c; /* @00071c4c */
extern struct unit_attack unit_attacks[]; /* @00073e22: indexed by battle_unit field_75 */
extern short mark_set_index; /* @00073a90 */
extern short impact_sound; /* @000922ea */
extern short shot_sound; /* @000922ec */
extern struct key_slot *loaded_ammo; /* @00091fd8: the linked slot found last, or NULL */
extern short target_cell[4]; /* @0007572e: column, row, ?, level */
extern unsigned char block_bounds[]; /* @0007fa3c: entries of 4 bytes */
extern short menu_text_ids[]; /* @00073964: text numbers */
extern short blocking_slot; /* @0008d2e6 */
extern short slot_kind; /* @0008d2e8 */
extern unsigned char *DAT_0008d534; /* @0008d534 */
extern unsigned char path_length; /* @0008d542 */
extern unsigned char path_nodes_2x2[50][4]; /* @00091d54 */
extern unsigned char path_nodes[50][6]; /* @00091eac */
extern short neighbour_cost; /* @000923ce */
extern short neighbour_x; /* @000923d0 */
extern short neighbour_y; /* @000923d2 */
extern signed char target_cell_y; /* @000726e5: row of the target cell */
extern signed char target_cell_x; /* @000726e6: column of the target cell */
extern short action_table[][5]; /* @0008afea: 10-byte rows by action action_index: chance, cost, two values */
extern short walking; /* @000726fe: set to 1 around the calls of walk_unit_path */
extern short walk_to_place; /* @000923d4 */
extern short restore_facing; /* @000923d6: facing direction to restore */
extern short place_x; /* @000923dc: column of the same place */
extern short place_y; /* @000923de: row of a place to go back to */
extern short place_z; /* @000923e0: z of the same place */
extern short visible_entry_count; /* @0007572a */
/* The five option sliders drawn by draw_option_box: word [1] of each is the value. */
extern short scroll_speed_box[]; /* @00072e4c */
extern short scroll_type_box[]; /* @00072e78 */
extern short fire_speed_box[]; /* @00072e8c */
extern short xcom_move_box[]; /* @00072ec0 */
extern short alien_move_box[]; /* @00072ef4 */
extern short walk_target_row; /* @000726f6 */
extern short walk_target_col; /* @000726f8 */
extern short walk_target_z; /* @000726fa */
extern unsigned char kinds_by_unit_type[][7]; /* @00072d09 */
extern short shot_params[][4]; /* @00073a92 */
extern short kind_percent[][14]; /* @000746f4 */
extern short fan_steps[]; /* @00072fe4: steps, 4 values for each direction */
extern short DAT_00073a54; /* @00073a54 */
extern short mission_aborted; /* @00073a78 */
extern struct entry14 *nearest_entry; /* @000755ec */
extern short DAT_00075728; /* @00075728 */
extern short time_reserve; /* @00075744 */
extern short nearest_index; /* @00075748 */
extern struct effect_step effect_steps[51]; /* @0007f75c */
extern short *effect_write_ptr; /* @0007f758: start of the step list */
extern unsigned char effect_playing; /* @00073a1d: 1 while an effect is played */
extern unsigned char sounds_off; /* @00071d18: non-zero turns the sounds and the counters off */
extern short node_entry_count[250]; /* @000753f8: filled with -1 at the start */
extern short late_battle; /* @00071c4a */
extern struct overlay_slot overlay_slots[6]; /* @00091e20 */
extern short overlay_head; /* @000922de: head of the overlay ring */
extern short moving_side; /* @00073e0c: the side that moves, copied from active_side */
extern short side_index; /* @00075746 */
extern short DAT_00073a22; /* @00073a22 */
extern unsigned char selected_wound; /* @0007f754: the stat shown, 0 to 5 */
extern unsigned char facing_on_map; /* @000726e7: non-zero when a target cell is chosen */
extern short stat_text_index[6]; /* @00071ce6: the text of each stat */
/* The nine click boxes of the screen: left, top, right, bottom. */
struct click_box_rect {
    unsigned char left;
    unsigned char top;
    unsigned char right;
    unsigned char bottom;
};
extern struct click_box_rect stat_click_boxes[9]; /* @00071cf2 */
extern short action_rows[][5]; /* @0008afe8: rows of 10 bytes: kind of action, two values, ... */
extern short DAT_00092302; /* @00092302 */
extern char *label_acc; /* @00093088 */
extern char *label_tus_cost; /* @0009308c */
extern unsigned char DAT_00073a13; /* @00073a13 */
extern unsigned char DAT_00073a24; /* @00073a24 */
extern short held_hand; /* @0008d2e4 */
extern int DAT_0008af2c; /* @0008af2c: the int stored in field_02 of a Chryssalid */
extern unsigned short *DAT_0008af30; /* @0008af30: the table stored in field_06 of a Chryssalid */
extern int zombie_pck; /* @0008af5c: the int stored in field_02 of a Zombie */
extern unsigned short *unit_tab_file; /* @0008af60: the table stored in field_06 of a Zombie */
extern void *DAT_0008aed8; /* @0008aed8 */
extern void *DAT_0008aedc; /* @0008aedc */
extern void *DAT_0008aee0; /* @0008aee0 */
extern void *DAT_0008aee4; /* @0008aee4 */
extern void *DAT_0008aee8; /* @0008aee8 */
extern short ramp_attempts; /* @000932cc */
extern unsigned char *entry_plane; /* @00091e94 */
extern unsigned char *source_2_cell; /* @00091e9c */
extern long *map_at_cell; /* @00091ea4 */
extern short face_search_active; /* @00071c4e */
extern short *path_record_next; /* @0009234c */
extern unsigned char drop_cost_table[][10]; /* @000725d8 */
extern short first_unshown_slot; /* @0008d2e0 */
extern short slot_search_start; /* @0008d2e2 */
extern short action_count; /* @0008d2f0 */
extern char *label_tus; /* @0009304c */
extern char *label_alien_artefact; /* @00093050 */
extern char *label_ammo; /* @00093054 */
extern short item_name_text[]; /* @00073ec4 */
extern short action_text_ids[]; /* @0007343c */
extern short DAT_00073a56; /* @00073a56 */
extern struct path_step path_steps[]; /* @00091eb2: steps of a path */
extern short DAT_000922ee; /* @000922ee */
extern short wglob_header[22]; /* @0008d294: header of the geodata.dat file, 22 words */
extern unsigned char bglob_header[]; /* @0008d2cc: first bytes of bglob.dat */
extern unsigned char light_roofed; /* @0009230a */
extern unsigned char light_open; /* @0009230b */
extern short next_mcd_index; /* @00072700 */
extern short lost_side1_count; /* @00073a7c */
extern short lost_side0_count; /* @00073a7e */
extern short lost_side0_group_count; /* @00073a80 */
extern short lost_side1_points; /* @00073a82 */
extern short lost_side0_points; /* @00073a84 */
extern short others_lost_count; /* @00073a88 */
extern short DAT_00073a8a; /* @00073a8a */
extern struct geodata geodata_block[]; /* @0008af84: the geodata.dat file, 92 bytes, written by the geoscape */
extern unsigned short path_headings[20]; /* @0008d50c: facing after each recorded step */
extern short walk_start_y; /* @000723b4: x of the origin, saved */
extern short walk_start_x; /* @000723b6: y of the origin, saved */
extern short path_index; /* @0008d538: number of recorded steps */
extern short step_heading; /* @00073a4e: direction of the step */
extern short DAT_000921fc[0x69]; /* @000921fc */
extern struct overlay_entry overlay_ring[0x23]; /* @00092012 */
extern short next_step_y; /* @00073a4a */
extern short next_step_x; /* @00073a4c */
extern short unit_step_sound[][2]; /* @000739c8: per unit kind, the sound of its steps in the first word */
extern short walk_dx_facing[]; /* @00073968: x step per facing */
extern short walk_dy_facing[]; /* @00073978: y step per facing */
extern short step_lift; /* @0008d53c */
extern short move_lift_px[]; /* @00074bfe: pixels a moving unit is lifted, by step */
extern short walk_shift_y[]; /* @00074c10 */
extern short walk_shift_x[]; /* @00074c22 */
extern short DAT_000726bc; /* @000726bc */
extern struct door_anim opening_doors[3]; /* @000726be: the doors that are opening */
extern volatile int mouse_polling; /* @00070cac */
extern volatile int previous_buttons; /* @00070c88: mouse_button of the previous poll; volatile like it */
extern short overlay_count; /* @000922e8 */
extern short DAT_000726c0; /* @000726c0 */
extern short DAT_000726c2; /* @000726c2 */
extern short DAT_000726c4; /* @000726c4 */
extern short DAT_000726c6; /* @000726c6 */
extern short DAT_000726c8; /* @000726c8 */
extern short DAT_000726ca; /* @000726ca */
extern short DAT_000726cc; /* @000726cc */
extern short DAT_000726ce; /* @000726ce */
extern short DAT_000726d0; /* @000726d0 */
extern short DAT_000726d2; /* @000726d2 */
extern short DAT_000726d4; /* @000726d4 */
extern short DAT_000726d6; /* @000726d6 */
extern short DAT_000726d8; /* @000726d8 */
extern short DAT_000726da; /* @000726da */
extern struct terrain_files terrain_file_table[]; /* @000727da */
extern struct file_list unit_file_lists[]; /* @00072a0a */
extern char unit_kind_names[][9]; /* @000722fe: names of the unit kinds, 9 bytes each */
extern unsigned char DAT_00091eb3; /* @00091eb3 */
extern unsigned char DAT_00091eb4; /* @00091eb4 */
extern struct key_slot *ammo_slot; /* @000723d8 */
extern short saved_point_x; /* @0007fa34: saved copy of point_x */
extern short saved_point_y; /* @0007fa36: saved copy of point_y */
extern short saved_point_z; /* @0007fa38: saved copy of point_z */
extern signed char mark_ring_table[]; /* @00074966, entries of 0x24 bytes, byte 1 used: one mask index per ring entry, -1 for none */
extern unsigned char mark_masks[]; /* @00074819: 5 masks of 9 bytes, 3x3 */
extern unsigned char plain_colours[]; /* @00070e96: colour table 0, 1, 2, ..., 15, used when a text gets none */
extern unsigned char vga_memory[]; /* @000a0000: screen memory, 320 bytes a row */
extern unsigned char stamp_pattern[]; /* @00073024: 31 x 31 table of cell values */
extern short unit_kind_sound[16]; /* @00071f60: sound number for each unit kind */
extern short lost_side0_group_points; /* @00073a86: sum, taken away for group entries */
extern short walk_bob_y[8]; /* @00074bec: vertical bob of a walking step, by frame */
extern short smallest_line_sum; /* @00075732: smallest line value found by count_sector_entries */
extern struct entry14 *DAT_0008123c[10]; /* @0008123c: the first ten counted entries */
extern char *DAT_000930e8; /* @000930e8: text shown for a unit whose field_3c is 3 */
extern char *DAT_000930ec; /* @000930ec: text shown for other units */
extern char *DAT_000930c8; /* @000930c8: text shown in the panel */
extern char *DAT_000931a0; /* @000931a0: text */
extern char *DAT_00093120; /* @00093120: text */
extern struct terrain_set terrain_sets[10]; /* @0007270c: the terrains loaded */
extern short picture_words_total; /* @00072702: running total of the pictures of the terrains loaded */
extern char *picture_data_ptr; /* @00072708: grows by the length of each picture file */
extern short terrain_count; /* @000727d4: number of terrains loaded */
extern unsigned short PanVals[8]; /* @00074de4: sample volume for each 16 steps of level */
extern unsigned short LeftVals[10]; /* @00074df4: left volume for each pan position */
extern unsigned short RightVals[10]; /* @00074e08: right volume for each pan position */
extern unsigned short PanTab[10]; /* @00074fa2: pan position for each 32 screen columns */
extern struct entry_20 DAT_00073e28[]; /* @00073e28: 20-byte entries */
extern short DAT_00073e24[][10]; /* @00073e24 */
extern struct text_line text_lines[25]; /* @0008d3bc: the lines draw_text cuts its text into */
extern unsigned char *wrap_pos; /* @0008d484: text position while laying out lines */
extern short text_line_count; /* @0008d48c: index of the line being laid out */
extern short text_end_y; /* @000726ee: y after the last text line */
extern short anim_slots[][5]; /* @00071d1a: animation slots: delay at the start, delay left, row, column, next picture */
extern unsigned char unit_plane[0xd24]; /* @0008b030: 4 levels of 29 x 29 cells */
extern short *mark_plane; /* @00091e8c */
extern unsigned char *slot_plane; /* @00091e90 */
extern unsigned char *seen_cell; /* @00091e98 */
extern unsigned char *source_cell; /* @00091ea0 */
extern short level_cell_table[]; /* @0008948c: 29 x 29 shorts for each level */
extern unsigned char item_plane[0xd24]; /* @0008bd54: 4 levels of 29 x 29 cells */
extern short first_layer; /* @00073f44 */
extern short DAT_00073a7a; /* @00073a7a */
extern struct key_slot *DAT_0008d2ec; /* @0008d2ec */
extern short trace_active; /* @00073e0a: 1 while a shot is followed */
extern short *DAT_00091ea8; /* @00091ea8: set to DAT_000921fc */
extern short DAT_000922f2; /* @000922f2 */
extern short mission_light_levels[]; /* @000733f0: light of the map by mission_state.field_4a */
