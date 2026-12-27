/* Shared variables: one extern per line, followed by a comment with @ and its address. */
extern volatile int last_mouse_x; /* @00060df0 */
extern volatile int last_mouse_y; /* @00060df4 */
extern int cursor_hotspot_x; /* @00060df8 */
extern int cursor_hotspot_y; /* @00060dfc */
extern int cursor_hidden; /* @00060e08 */

extern char *game_text[973]; /* @0006a974: the strings of the language file */
extern char data_dir[]; /* @0006a96f: directory prefix put before file names */
extern long last_file_size; /* @0006ba14: size of the last file loaded */
extern FILE *fopen(const char *name, const char *mode); /* @000479fd */
extern void __CHP(void); /* @00049f38: runtime helper called after fsqrt, value in st(0) */

extern char number_text[7]; /* @00068119: buffer for format_decimal */
extern unsigned char *small_font; /* @0006a794 */
extern unsigned char *text_x; /* @0006a784 */
extern unsigned char char_width[256]; /* @00067c6c */
extern unsigned char graphic_kind[]; /* @0006527c: kind of each id below 200 */
extern short graphic_text_k01[]; /* @00066222 */
extern short cycle_phase; /* @00066312: a threshold, 127 */
extern short graphic_text_k2[]; /* @00066204 */
extern short graphic_text_k36[]; /* @0006624c */
extern short graphic_text_k7[]; /* @0006611c */
extern struct entry_1c unit_kind_table[]; /* @000620f6: ids from 200 on */
/* Read twice in a row with an interrupt in between: volatile. */
extern volatile int mouse_off; /* @00060e04 */
/* Changed outside the function that waits on it: volatile, so the loop reads it again. */
extern volatile int cursor_ack; /* @00060e0c */
extern struct table22 research_table[96]; /* @000622d0 */
extern unsigned char shade_offsets[]; /* @000679e4: 18 bytes per row of the shade block */
extern struct soldier_rec *soldierlist; /* @0006a578: data of soldier.dat */
extern struct base_rec *baselist; /* @0006a554: data of base.dat */
extern struct project_rec *baseprojects; /* @0006a558: data of project.dat */
extern struct production_rec *baseproduct; /* @0006a544: data of bprod.dat */
extern struct transfer_rec *transfer; /* @0006a54c: data of transfer.dat */
extern struct mission_rec *alien_missions; /* @0006a550: data of missions.dat */
extern struct astore_rec *alienstore; /* @0006a540: data of astore.dat */
extern struct know_rec *alienknowledge; /* @0006a4e0: data of aknow.dat */
extern struct lease_rec *lease; /* @0006a548: 30 records, lease.dat */
extern struct item_rec product_table[35]; /* @00062b10: data of product.dat */
extern struct kind_entry20 purchase_table[]; /* @00062e98 */
extern int xcom_stats[][31]; /* @000697f8: totals, one row of 31 per game_month */
extern struct info_entry up_table[116]; /* @00065c28 */
extern struct facility_rec facility_table[17]; /* @00062d88 */
extern struct base_mark xbase_marks[12]; /* @000697c8: one per entry of field_1e of unit_rec */
extern unsigned char zonal_data[12]; /* @0006a49c */
extern unsigned char acts_data[12][7]; /* @0006a440 */
extern short globe_radius; /* @000673d0 */
extern short globe_tilt; /* @000673d2 */
extern short globe_rotation; /* @000673d4 */
extern short next_detect_id; /* @00061df4 */
extern short next_serial; /* @00061df6 */
extern short next_location_value; /* @00061df8 */
extern short next_terror_site_id; /* @00061dfa */
extern short next_unit_id[]; /* @00061dfc: indexed by kind */
extern short DAT_00061dfe; /* @00061dfe */
extern short DAT_00061e00; /* @00061e00 */
extern short DAT_00061e02; /* @00061e02 */
extern short DAT_00061e04; /* @00061e04 */
extern short months_elapsed; /* @0006a89c */
extern short geoscape_music; /* @0006a89e */
extern short link_count; /* @0006a8a0 */
extern short difficulty; /* @0006a8a8 */
extern short hidden_flying; /* @0006a8c2 */
extern short slots_on_mission; /* @0006a8c4 */
extern short units_to_restock; /* @0006a8c6 */
extern short units_timing; /* @0006a8c8 */
extern short units_timed_out; /* @0006a8ca */
extern short slots_flying; /* @0006a8cc */
extern short slots_at_work; /* @0006a8ce */
extern short hidden_site_count; /* @0006a8d0 */
extern short game_hour; /* @0006a8d4 */
extern short minutes; /* @0006a8d6 */
extern short game_day; /* @0006a8d8 */
extern short seconds; /* @0006a8dc */
extern short week_day; /* @0006a8e4 */
extern short game_month; /* @0006a8e6 */
extern unsigned short game_year; /* @0006a8e8: year */
extern unsigned short monthly_research_points[12]; /* @0006a398 */
extern int funds; /* @0006a584 */
extern int monthly_purchases[12]; /* @0006a3b0 */
extern int monthly_costs[12]; /* @0006a410 */
extern int month_end_funds[12]; /* @0006a3e0 */
extern short uiglob_data[12]; /* @0006b8f0 */
extern short saved_research[12]; /* @0006b908 */
extern int iglob_data[16]; /* @0006b8b0 */
extern int saved_funds; /* @0006b920 */
extern int saved_purchases[12]; /* @0006b924 */
extern int DAT_0006b954[12]; /* @0006b954 */
extern int DAT_0006b984[12]; /* @0006b984 */
extern volatile int mouse_button; /* @00060de0: busy-wait flag, changed outside the waiting code */
/* Mouse buttons of the previous poll: set by the timer code only. */
extern volatile int previous_buttons; /* @00060dec: mouse_button of the previous poll; volatile like it */
/* -1 once the mouse may be polled by the timer. */
extern volatile int mouse_polling; /* @00060e10 */
extern int DAT_00060e14; /* @00060e14: high half of what init_mouse returns in edx */
extern struct mouse_setup cursor_target; /* @00060e18: the record given to start_mouse */
extern short palette_set; /* @0006886a: the palette set now loaded, 1-based */
extern struct palette_set *palette_sets; /* @0006a494 */
extern short shown_palette_set; /* @00068868: mode now shown, 0 for none */
extern unsigned char *mode_palettes; /* @0006a498: palette sets, one per mode */
extern char prev_chars[]; /* @00068115: four bytes cleared before each print, just before number_text */
extern struct slot_entry *location; /* @0006a560: 20-byte slot records */
extern struct unit_rec *craftlist; /* @0006a57c: 104-byte unit records */
extern struct link_rec *interdata; /* @0006a4c8: 142-byte link records */
extern short time_longitude; /* @0006c302: longitude of the last call, written back unchanged */
extern short right_clicks_taken; /* @0006a95a: cleared by init_counters */
extern short left_clicks_taken; /* @0006a95c: cleared by init_counters */
extern short line_error; /* @0006a94a: error term of the line stepper */
extern short line_minor2; /* @0006a956: subtracted from the error at each step */
extern short line_major2; /* @0006a960: added to the error when it is not above zero */
extern short step_y_lo; /* @0006a962: y step when the error was not above zero */
extern short step_x_lo; /* @0006a964: x step when the error was not above zero */
extern short step_y_hi; /* @0006a966: y step when the error stays above zero */
extern short step_x_hi; /* @0006a968: x step when the error stays above zero */
extern short max_char_gap; /* @0006c4e8: cleared by glyph_width */
extern struct geodata geodata_block[]; /* @0006a4e4: geodata block, 0x5c bytes */
extern struct entry_04 mark_pos[4]; /* @0006ba20: pairs, 4 bytes an entry, up to four */
extern short mark_count; /* @0006a8f2: number of pairs in mark_pos */
extern unsigned char cell_colour_rows[16]; /* @0006533c: codes for the cells, read from index 10 on */
extern unsigned char research_queue[4]; /* @0006c2e4: four slots of record numbers, 0xff when free */
extern unsigned char queue_ids[4]; /* @0006c2e0: four slots of ids, 0xff when free */
extern struct entry14 *unipos_recs; /* @0006a56c: unipos block, 14 bytes a record */
extern struct battle_unit *uniref_recs; /* @0006a564: uniref block, 124 bytes a record */
extern struct key_slot *obposref_recs; /* @0006a568: obposref block, 16 bytes a record */
extern struct settings settings; /* @0006638e: chosen at the first start */
extern short obposref_count; /* @0006c34c: count of the obposref records */
extern short uniref_count; /* @0006c34e: count of the uniref records */
extern short unipos_count; /* @0006c350: count of the unipos records */
extern char open_mode_rb[]; /* @00060004: "rb" */
extern char msg_open_failed[]; /* @00060008: "Couldn't open file %s" */
extern char iff_form_id[]; /* @00060020: "FORM" */
extern char iff_ilbm_id[]; /* @00060028: "ILBM" */
extern char iff_bmhd_id[]; /* @00060064: "BMHD" */
extern char msg_not_ilbm[]; /* @000600ac: "%s is not an ILBM/PBM file" */
extern char msg_use_iffconv[]; /* @000600c8: "Use IFFCONV to fix ILBM(Amiga...)" */
extern char iff_body_id[]; /* @000600fc: "BODY" */
extern char msg_no_body_chunk[]; /* @00060104: "ILBM/PBM file doesn't seem to ..." */
extern RMC_BLK Regs; /* @0006c990 */
extern char *Music; /* @0006c918 */
extern short AUTOINITDMA; /* @00069022 */
extern struct CONFIG *Config; /* @0006c988 */
extern short DMALOAD; /* @00069026 */
extern short NumBuffers; /* @00069034 */
extern long Counters[8]; /* @0006c8dc */
extern short BufferPriorities[8]; /* @0006c86c */
extern short MaxSoundBuffers; /* @00068e62 */
extern short SampleAge[50]; /* @00068f68 */
extern unsigned short BufferPlaying[8]; /* @0006c8fc */
extern short SampleResident[50]; /* @00068f28 */
extern short SamplePlaying[50]; /* @0006c87c */
extern char *Pointers[8]; /* @0006c8bc */
extern unsigned short Stereo; /* @00069020: 1 when the stereo play mode is on */
extern short BuffXor; /* @00069024: cleared with the DMA flags */
extern char *currentbuffer; /* @00068e5c: the DMA buffer */
extern short *Semaphore; /* @00069028: the driver's semaphore */
extern SNDSTRUC *Sound; /* @0006c984: the sound structure given to the driver */
extern int master_volume; /* @000673d8: volume given to SetMasterVolume */
extern int tune_offset; /* @0006902c: offset of the tune data in the file */
extern unsigned char tune_header_skip; /* @0006903c: one header byte, used as a seek offset */
extern unsigned char sample_priority[50]; /* @0006c920: priority of each sample id */
extern unsigned short load_priority; /* @0006c9f8: priority of the sample being loaded */
extern short sample_buffer; /* @0006c9f4: buffer chosen for the sample */
extern short sample_slot; /* @0006c9f6: slot the sample is loaded into */
extern long sample_offset[50]; /* @0006c53c: offset of each sample in sound\sample.cat */
extern long sample_length[50]; /* @0006c6dc: length of each sample */
extern char *sample_buffers[50]; /* @00068e68: data buffer of each slot */
extern short buffer_priority[50]; /* @00068ee8: priority of each loaded slot */
extern unsigned short buffer_length[50]; /* @00068fa8: length of each loaded slot */
extern int load_length; /* @00069030: length of the sample being loaded, at most 40000 */
extern int SegMent; /* @00069036: selector of the last DOS block, passed to AllocDosMem */
extern char *Buffer; /* @0006c98c: the 3 KB DMA buffer */
extern short EffectsInCatFile; /* @00068e60: number of entries in sample.cat */
extern int SoundInitted; /* @00068e64: set by SoundInit when the sound is up */
extern short Surround[8]; /* @0006c6cc */
extern short LeftVols[8]; /* @0006c50c */
extern short RightVols[8]; /* @0006c51c */
extern short SampleVol[8]; /* @0006c52c */
extern short TimerCounter; /* @00068e5a: counts down by TICK_AMOUNT on each timer tick */
extern unsigned short FootCount; /* @00068e58: steps counted by the timer */
extern struct PATCH Patches[100]; /* @0006903f: sound effect patches, 7 bytes a record */
extern struct unit_rec *cur_craft; /* @0006a4c4: the unit being formatted */
extern struct entry_1c *cur_craft_type; /* @0006a4c0: its entry in unit_kind_table */
extern char unit_text[]; /* @0006a4cc: text being built */
extern char label_separator[]; /* @00060998: text appended after the label */
extern short fuel_scaled; /* @0006a8b0 */
extern short weapon1_id; /* @0006a8b2 */
extern short weapon2_id; /* @0006a8b4 */
extern short damage_scaled; /* @0006a8b8 */
extern short DAT_0006a8ba; /* @0006a8ba */
extern short weapon1_rounds; /* @0006a8be */
extern short weapon2_rounds; /* @0006a8c0 */
extern struct weight_entry DAT_00062e9e[]; /* @00062e9e: 20-byte entries */
extern long alien_stats[][31]; /* @00069dc8: cell totals, a row of 31 cells each */
extern struct map_label map_labels[]; /* @0006846c */
extern short globe_lines[]; /* @00068148 */
extern short text_centre_x; /* @0006a942 */
extern unsigned char *shadow_cursor; /* @0006a780 */
extern struct kind_info *kind_table; /* @0006a580, a pointer */
extern short value_count[]; /* @0006c324: how many cells have each value */
extern unsigned char glyph_edges[]; /* @00067d0d: 8 bytes a glyph, from ' ' */
extern struct region_rec regions[]; /* @0006855c: 34 region records */
extern struct region_rec places[]; /* @000686b0: 37 places */
extern short rank_text[7]; /* @000661ae: text of a rank, by rank - 1 */
extern short DAT_0006a4e8; /* @0006a4e8 */
extern unsigned char block_cells[]; /* @0006a4f0: N by N bytes, N the first word of geodata_block */
extern short line2_step_y; /* @0006c2f8: y step of the second line, -1, 0 or 1 */
extern short line2_step_x; /* @0006c2fa: x step of the second line, -1, 0 or 1 */
extern short line2_minor2; /* @0006c2fe: twice the minor length of the second line */
extern short line2_major2; /* @0006c300: twice the major length of the second line */
extern short line2_error; /* @0006c304: error term of the second line stepper */
extern short line2_step_y_hi; /* @0006c30a: y step of the second line while the error is above zero */
extern short line2_step_x_hi; /* @0006c30c: x step of the second line while the error is above zero */
extern char thousands_gap; /* @0006a972: nonzero adds a gap after each group of three digits */
extern short part6_delay; /* @0006373a: table of words; the first, 100, is read by advance_mission */
extern short start_mode; /* @0006a8de: set when the game files are saved to missdat */
extern short pending_action; /* @0006a934: 3 when the saveinfo summary is written */
extern volatile unsigned int tick_count; /* @00060e34: tick counter */
extern void *interwin_data; /* @0006a4b8: loaded file, geodata/interwin.dat */
extern unsigned char *geobord_picture; /* @0006a7b0: loaded file, geograph/geobord.scr */
extern void *texture_data; /* @0006a4a8: loaded file, geograph/texture.dat */
extern void *graphs_pictures; /* @0006a7ac: loaded file, geograph/graphs.spk */
extern void *basebits_pictures; /* @0006a78c: loaded file, geograph/basebits.pck */
extern unsigned short *basebits_table; /* @0006a7a4: loaded file, geograph/basebits.tab */
extern void *bigobs_pictures; /* @0006a574: loaded file, units/bigobs.pck */
extern void *bigobs_table; /* @0006a570: loaded file, units/bigobs.tab */
extern void *inticon_data; /* @0006a4bc: loaded file, geograph/inticon.pck */
extern void *inticon_table; /* @0006a4ac: loaded file, geograph/inticon.tab */
extern void *big_glyphs; /* @0006a790: loaded file, geodata/biglets.dat */
extern struct world_rec *world_recs; /* @0006a798: loaded file, geodata/world.dat */
extern short *cos_table; /* @0006a7a0: cosines * 1024, 2880 to the turn (geodata/cos.dat) */
extern short *sine_table; /* @0006a79c: sines * 1024, 2880 to the turn (geodata/sine.dat) */
extern int random_seed; /* @000673c8: seed of next_random */
extern volatile long left_clicks; /* @0006100c: left click not yet read */
extern volatile long right_clicks; /* @00061010: right click not yet read */
extern volatile int click_x; /* @00061014: mouse x at the last click */
extern volatile int click_y; /* @00061018: mouse y at the last click */
extern volatile int mouse_x; /* @00060de4: mouse x */
extern volatile int mouse_y; /* @00060de8: mouse y */
extern void __far *screen_buffers[2]; /* @0006a888: the two screens */
extern unsigned char *shadow_screen; /* @0006a77c: shadow screen */
extern unsigned char *video_memory; /* @00068550: video memory */
extern unsigned char *DAT_0006a7bc; /* @0006a7bc */
extern unsigned char DAT_000684cc[]; /* @000684cc */
extern struct mouse_setup mouse_start; /* @00061db4: how the mouse starts */

extern short find_y; /* @0006c500: y of the point being looked for */
extern short hit_value; /* @0006c504: set to the polygon's value when that point is on it */
extern short find_x; /* @0006c508: x of the point being looked for */
extern short drawing_world; /* @00068554: 1 while the world records are drawn, 0 otherwise */
extern short strip_row_saved; /* @0006c502: copy of globe_radius taken before the strip loop */
extern short game_text_index[]; /* @00067a58: index into game_text for each text id */
extern short box_count; /* @00061e06: number of boxes in button_boxes */
extern short text_centre_y; /* @0006a940: set to 90 for the text of the screen */
extern short text_wrap_width; /* @0006a944: set to 240 for the text of the screen */
extern short screen_text_index[]; /* @00068120: index into game_text for each screen */
extern short kind_text_id[]; /* @000661bc: text index for each entry kind */
extern short kind_wrap_width[]; /* @000688b2: wrap width for each entry kind */
extern short text_end_y; /* @0006a96a: y after the last text line */

/* Panel layout and state used by draw_craft_list_panel (lane additions). */
extern short box_width; /* @0006a8fa */
extern short box_height; /* @0006a8fc */
extern short box_left; /* @0006a8fe */
extern short box_top; /* @0006a900 */
extern short anim_steps; /* @0006a902 */
extern short list_frame_flag; /* @0006a904 */
extern short list_row_y; /* @0006a906: y of the text rows */
extern short list_first_row_y; /* @0006a91e */
extern short list_button_y; /* @0006a920 */
extern short list_shade; /* @0006a922: text colour */
extern short window_width; /* @0006a924 */
extern short window_height; /* @0006a926 */
extern short window_left; /* @0006a928 */
extern short window_top; /* @0006a92a */
extern short list_count; /* @0006a92c: number of entries in list_items */
extern short list_row_height; /* @0006a92e */
extern short line1_y; /* @0006c4ec: y of the point walked by the first line stepper */
extern short line1_x; /* @0006c4ee: x of the point walked by the first line stepper */
extern short line2_y; /* @0006c4f0: y of the point walked by the second line stepper */
extern short line2_x; /* @0006c4f2: x of the point walked by the second line stepper */
extern short workshop_space; /* @0006a8da */
extern short engineers_busy; /* @0006a8e0 */
extern short workshop_used; /* @0006a8e2 */
extern short picked_button; /* @0006a8f6: set to nonzero to leave the wait loop */
extern short list_first_row; /* @0006a930 */
extern short picked_item; /* @0006a8f8: pick of the screen, -1 when none */
extern char clock_colon[]; /* @000606f4: label text of the status panel */
extern char zero_digit[]; /* @000606f8: label text of the status panel */
extern short scientists_busy; /* @0006a912: sum of the 96 bytes of the project record */
extern short lab_space; /* @0006a90e: total of base_margin */
extern unsigned char store_weights[]; /* @000652dc: weights for the words of a base */
extern short month_text_index[]; /* @00066314: index into game_text */
extern short loaded_picture; /* @000673cc: number of the picture loaded last */
extern struct save_info save_slots[10]; /* @00069638: save slot records */
extern short list_items[]; /* @0006a588: soldier numbers collected by the list builder */
extern short time_steps_left; /* @0006a8ae: set to 1 by a choice of 2 */
extern short selected_base; /* @0006a8ea: base whose soldiers are listed */
extern short list_item; /* @0006a91c: soldier being shown */
extern short shown_base; /* @0006a932: index of the base being shown */
extern short slot_index; /* @0006a936: slot recorded by run_base_screen */
extern char dir_arg[]; /* @0006a96c: string copied to data_dir */
extern unsigned char *text_cursor; /* @0006c4e4: text position while laying out lines */
extern short slot_soldiers; /* @0006c4f8 */
extern short hwp_total; /* @0006c4fc */
extern char slot_label[]; /* @00069610: text of the list header, shown in colour 0x8b or 0xf0 */
extern struct box_rec button_boxes[]; /* @0006c354: boxes of the screen, 10 bytes each */
extern short time_scale; /* @0006a8a2: set to 1 by a choice of 2 */
extern short redraw_needed; /* @0006a8bc */
extern short promotions_on; /* @0006c320: not 0 when the promotions run */
extern struct kind_line kind_lines[]; /* @000688c6: 8-byte line of each kind */
extern unsigned long *picture_buffer; /* @0006a7a8: picture of the sheet */
extern char lang_name_english[]; /* @00060300: text "ENGLISH" */
extern char lang_name_deutsche[]; /* @00060308: text "DEUTSCHE" */
extern char lang_name_francais[]; /* @00060314: text "FRANCAIS" */
extern struct font font_table[]; /* @00060e38: the fonts of load_font_files */
extern unsigned char glyph_of_char[]; /* @00060ef8: the glyph number of each character, 0xff = none */
extern unsigned short quote_is_open; /* @00060ff8: the last quotation mark was an opening one */
extern unsigned char plain_colours[]; /* @00060ffa: colour table 0, 1, 2, ..., 15, used when a text gets none */
extern short kind_layout[]; /* @0006886e: seven stats of each kind */
extern short screen_pick; /* @0006a8b6: pick of the screen loop at 00017fa0 */
extern short globe_radius_squared; /* @0006c2e8: square of globe_radius */
extern short detail_layers; /* @000673d6: flag, the detail layers are drawn only when set */
extern short DAT_000661dc[]; /* @000661dc: text table, index by text_b when no first part */
extern char label_buffer[]; /* @0006a86a: buffer for the text built here */
extern unsigned char arrow_up_shades[182]; /* @00061e08: offsets of the first 14 x 13 block table */
extern unsigned char arrow_down_shades[182]; /* @00061ebe: offsets of the second 14 x 13 block table */
extern short pick_x; /* @0006a94c */
extern short pick_y; /* @0006a94e */
extern short main_loop_done; /* @0006a8ac */
extern char slot_separator[]; /* @000609e4 */
extern short DAT_00062104[]; /* @00062104 */
extern short region_text_id[]; /* @0006623c */
extern char volume_file_mode[]; /* @00060138: "rb" */
extern char volume_file_name[]; /* @0006013c: "mvol.dat" */
extern short quit_flag; /* @0006b9b8: 1 when the game is left (set by the start screens) */
extern void FUN_0004970a(void); /* @0004970a: library-side call after the sound is shut down; no arguments */
extern short soldier_count; /* @0006c4fa: count of soldiers on the slot */
extern short store_value_sum; /* @0006a914: sum, low 16 bits */
extern short cell_score; /* @0006a908: free cell score */
extern char saveinfo_file_name[]; /* @00060148: "missdat/saveinfo.dat" */
extern char direct_file_name[]; /* @00060160: "missdat/direct.dat" */
extern short fuel_limit_table[]; /* @00062100: 14-word records (28 bytes): the first word is the limit of the work */
extern char mission_data_file[]; /* @000602e8: "missdat/mission2.dat" */
extern char missdat_dir[]; /* @00060190: "missdat" */
extern char *language_text; /* @0006b9b4: text of the language file, NUL-ended strings */
extern unsigned short image_width; /* @000695f8: fields of the last BMHD chunk */
extern unsigned short image_height; /* @000695fa */
extern unsigned short image_x; /* @000695fc */
extern unsigned short image_y; /* @000695fe */
extern unsigned char image_planes; /* @00069600 */
extern unsigned char image_masking; /* @00069601 */
extern unsigned char image_compression; /* @00069602 */
extern short psi_lab_count; /* @0006ba1c */
extern struct rec18 store_items[]; /* @00062262 */
extern short kind_pair_text[]; /* @00066198: index into game_text for each pair of ids */
extern char time_colon[]; /* @00060184: text, a literal in the program */
extern short picked_slot; /* @0006a938: slot picked on the map, -1 when none */
extern short armour_sides[][5]; /* @000662ea: armour on the five sides, by soldier_rec.armour */
extern short place_index; /* @0006c352: places of crew_places used so far */
extern struct map_place crew_places[3][26]; /* @00067aa0: places of the crew, by kind of craft */
extern struct cell_point cell_offsets[16]; /* @00067b8a: places inside a cell of 10 by 10 */
extern char man_1m0_file[]; /* @000609f8: "ufograph/man_1m0.spk" */
extern char man_2_file[]; /* @00060a10: "ufograph/man_2.spk" */
extern char man_3_file[]; /* @00060a24: "ufograph/man_3.spk" */
extern struct table18 DAT_00062b16[]; /* @00062b16: the word at +6 of each of those records */
extern unsigned char DAT_00062b1e[]; /* @00062b1e: 18-byte records, the graphic id first */
extern unsigned char DAT_000627d6; /* @000627d6: bit 0 enables the slot line */
extern char currency_sign[]; /* @00060364: text of the screen */
extern struct screen_point poly_corners[4]; /* @0006bab0: screen corners of the polygon being drawn */
extern char transfer_dash[]; /* @0006036c */
extern char marker_gt[]; /* @00060370: ">" */
extern unsigned char mark_images[]; /* @00061f74: images of the marks, 11 x 8 */
extern unsigned char item_list_kinds[]; /* @00065286 */
extern short armour_text[]; /* @000661ce: text numbers of the armour */
extern short entry_kind_text[]; /* @00066232 */
extern short mark_was_clicked; /* @0006a8f0 */
extern short mark_clicked; /* @0006a8f4: number of the clicked mark, from 1 */
extern short shot_speed[]; /* @00067a2c */
extern short shot_reload[][3]; /* @00067a34: field_64 after a shot: weapon kind, field_1a - 1 */
extern short links_waiting; /* @0006a8aa: number of links that wait for a command */
extern short blink_tick; /* @0006c310 */
extern short blink_phase; /* @0006c312 */
extern short link_screen_on; /* @0006c314: the link screen runs while it is not 0 */
extern short link_frame; /* @0006c316 */
extern short link_index; /* @0006c318 */
extern unsigned char DAT_000653be[]; /* @000653be: codes, from the tenth byte on */
extern short kind_text_index[]; /* @000620d4: text index of each kind */
extern short mission_part_text[]; /* @0006625a */
extern char overview_dash[]; /* @0006072c: separator text */
extern char soldier_name_list[][11]; /* @00066d38: first names, 11 bytes each */
extern char last_names[][12]; /* @00066798: last names, 12 bytes each */
extern short DAT_00017f10; /* @00017f10: the two bytes " " used as the separator (in code) */
extern short hangars_built; /* @0006a90c: hangars of the base count_free_hangars looked at last */
extern short hangars_taken; /* @0006a918: how many of them are taken */
extern short battle_unit_kind; /* @0006a93c: kind of the unit of the slot */
extern char msg_no_mem_single_slot[]; /* @00060808: text "couln't allocate memory " */
extern char sell_currency_sign[]; /* @0006076c */
extern char DAT_00060770[]; /* @00060770 */
extern char sell_dash[]; /* @00060774 */
extern struct zone_rec link_hit_zones[7]; /* @0006745c: zones of a link window */
extern short marker_colour[]; /* @00068820: colour of each marker kind, 8 words */
extern short marker_shape[]; /* @00068830: glyph of each marker kind, 8 words */
extern unsigned char marker_glyphs[]; /* @00068842: 9 bytes per glyph, a 3x3 mask */
extern short colour_offset; /* @0006c506: colour offset, toggled after each call */
extern short bulk_lots; /* @0006c322 */
extern short picked_base; /* @0006ba10 */
extern int sales_value; /* @0006c31c: value of what is marked for sale */
extern char weapon_1_label[]; /* @000609a0 */
extern char weapon_2_label[]; /* @000609a4 */
extern int base_cost[]; /* @0006674c: cost of building a base, for each region */
extern short picked_x; /* @0006a952: x of the point picked on the map, -1: none */
extern short picked_y; /* @0006a93a: y of the point picked on the map */
extern short access_lift_cells[6][6]; /* @0006b9bc: squares joined to the access lift */
extern short points_per_item[10]; /* @00067a74: points for each item of mission_data */
extern short result_text_index[][3]; /* @00067a88: text index, 3 for each mode */
extern struct window_pos link_window_pos[][4]; /* @000673bc: window positions */
extern struct anim_row unit_routes[]; /* @000637b4 */
extern struct diplom_rec diplom_table[16]; /* @0006503c */
extern unsigned char DAT_0006a514[]; /* @0006a514: one byte for each of the 36 entries */
extern unsigned char DAT_0006a538; /* @0006a538 */
extern char msg_no_mem_slot_battle[]; /* @000608a4: text "couln't allocate memory " */
extern char msg_no_mem_base[]; /* @000607a8: text "couln't allocate memory " */
extern unsigned short DAT_00062ea8[]; /* @00062ea8: value of each entry of purchase_table, 10 shorts apart */
extern char info_currency_sign[]; /* @000609f4: "$" */
extern short link_sound_on; /* @0006a89a: set while the music is switched */
extern short outline_points[20][2]; /* @0006ba60: points of the outline, x then y */
extern short centre_x; /* @0006c2ec */
extern short centre_y; /* @0006c2ee */
extern short centre_z; /* @0006c2f0 */
extern short globe_lat; /* @0006c2f2 */
extern char *DAT_0006ac3c; /* @0006ac3c */
extern char *DAT_0006ac40; /* @0006ac40 */
extern char *DAT_0006ac44; /* @0006ac44 */
extern char *DAT_0006aaa8; /* @0006aaa8 */
extern short debt_warned; /* @0006a8a4 */
extern short was_below_limit; /* @0006a8a6 */
extern int alien_region_total; /* @0006a4b0 */
extern int total_own_score; /* @0006a4b4 */
extern unsigned char part5_claimers[5][70]; /* @0006661e */
extern short material_ids[3]; /* @0006ba04: material ids of the project */
extern short material_amounts[3]; /* @0006ba0a: amounts of the materials */
extern short soldiers_no_craft; /* @0006a910 */
extern short soldiers_total; /* @0006a91a */
extern short engineers_total; /* @0006a8ec */
extern short scientists_total; /* @0006a8ee */
extern short people_total; /* @0006a916 */
extern short quarters_room; /* @0006a90a */
extern short chord_mode; /* @0006c2f6: outline, 0 columns, 1 rows, 2 pole */
extern short edge_stage; /* @0006c306: which point of the outline walk */
extern short DAT_0006c308; /* @0006c308: is the inside dark or bright */
extern short row_first[200]; /* @0006bac0 */
extern short row_second[200]; /* @0006bed0 */
extern short col_first[320]; /* @0006bc50 */
extern short col_second[320]; /* @0006c060 */
extern short tilt_angle; /* @0006c2f4: 2880 minus the tilt, or the tilt's absolute value */
extern short lon_angle; /* @0006c2fc: 2880 minus lon + rotation, 0 when that is 0 */
extern unsigned char block_pixels[16]; /* @00066788: 4x4 pattern bytes */

extern short DAT_0006a958; /* @0006a958 */
extern struct base_rec first_base; /* @00067268: the first base of a new game */
extern unsigned char first_craft_items[55]; /* @0006738c: contents of the first craft */
extern unsigned char initial_zonal_data[12]; /* @0006632c: start values of zonal_data */
extern unsigned char initial_acts_data[12][7]; /* @00066338: start values of acts_data */
extern unsigned char vga_mem[]; /* @000a0000 */
extern double DAT_000606fa; /* @000606fa: 1 / 180 */
extern double DAT_00060702; /* @00060702: pi, as written in the source */
extern double DAT_0006070a; /* @0006070a: 1024 */
extern double DAT_00060712; /* @00060712: 0.5 */
extern double DAT_0006071a; /* @0006071a: -0.5 */
extern double DAT_00060722; /* @00060722: 0.125, the step of the angle in degrees */
extern struct spot_rec place_spots[][6][10]; /* @000639bc: per region, 6 kinds of place with up to 10 boxes each */
extern struct wave_rec mission_waves[7][8]; /* @000635b4: the waves of each kind of mission */
extern unsigned char mission_claimer[5][7][10]; /* @000665ec: who takes a mission: period, kind, roll */
extern unsigned char manual_codes[]; /* @00066392: codes of the manual, 12 bytes each: 8 digits and zeros */
extern char DAT_0006035c[]; /* @0006035c: text " ein." */
extern int DAT_00069838[][31]; /* @00069838: totals, one row of 31 per game_month */
extern short DAT_000637b6[][26]; /* @000637b6: step table, 26 words a row */
extern long DAT_00069e08[][31]; /* @00069e08: cell totals, a row of 31 cells each */
extern short DAT_0006a4ee; /* @0006a4ee: pass given to the function at 00036e10 last */
extern short graph_page; /* @000673c4: page of the screen, 1 to 6 */
extern unsigned char toggles_pages_1_3[16]; /* @0006ba30: toggles of pages 1 and 3 */
extern unsigned char toggles_page_6[5]; /* @0006ba40: toggles of page 6 */
extern unsigned char toggles_pages_2_4_5[17]; /* @0006ba44: toggles of pages 2, 4 and 5 */
extern struct object_shape object_shapes[]; /* @00065440: 59-byte records */
extern char cursor_text[]; /* @0006099c: the blinking cursor text */
extern unsigned char link_sprite_pictures[]; /* @0006749c: sprites of 169 bytes, 13 x 13 */
extern struct crew_row crew_table[55]; /* @000657a5: the crews, by kind of craft or place */
extern struct placed_item_row craft_objects[17]; /* @0006573f: objects that lie in a craft */
extern struct unit_template unit_templates[33]; /* @00068950: values of the units; 24 and 32: tanks, 25 and 26: civilians */
extern short rank_template[6][8]; /* @000688f0: record of unit_templates, by group and rank - 1 */
extern short item_set_by_roll[10][10]; /* @00067bc4: set of items, by month and roll */
extern char space_text[]; /* @00060960: " " */
extern char ledger_currency_sign[]; /* @0006096c */
extern char plus_sign[]; /* @00060970 */
extern char msg_no_mem_random_grid[]; /* @000607d8: text "couln't allocate memory " */
extern float pi; /* @00068558: 3.1415927 */
extern char msg_no_mem_mission_grid[]; /* @00060838: text "couln't allocate memory " */
extern char unitpos_file_name[]; /* @00060868: text "missdat/unitpos.dat" */
extern char uniref2_file_name[]; /* @0006087c: text "missdat/uniref2.dat" */
extern char obpos2_file_name[]; /* @00060890: text "missdat/obpos2.dat" */
extern unsigned short PanVals[8]; /* @00068fe8: sample volume for each 16 steps of level */
extern unsigned short LeftVals[10]; /* @00068ff8: left volume for each pan position */
extern unsigned short RightVals[10]; /* @0006900c: right volume for each pan position */
extern unsigned short PanTab[10]; /* @000690a3: pan position for each 32 screen columns */
extern struct text_line text_lines[25]; /* @0006c41c: the lines draw_text cuts its text into */
extern short text_line_index; /* @0006c4ea: index of the line being laid out */
extern struct mission_state mission_state; /* @0006a7c0: missdat/mission.dat, 170 bytes; goes to the battle and comes back */
extern short shade_ground[]; /* @00067baa: ground of the battle for each shade */
extern char msg_no_mem_interception[]; /* @00060778: text "couln't allocate memory " */
