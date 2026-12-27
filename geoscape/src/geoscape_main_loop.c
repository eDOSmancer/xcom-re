#include <conio.h>
#include "game.h"

#define ESCAPE 0x1b
#define VOLUME_MAX 0x80
#define VOLUME_STEP 0x10
#define PANEL_X 0x101            /* the side panel starts here */
/* the same steps as redraw_when_flagged, which stands below in the file */
#define REDRAW() do { \
        draw_stats_panel(); \
        refresh_globe_layers(); \
        draw_slot_markers(); \
        draw_slot_panel(); \
        copy_to_screen(1); \
        redraw_needed = 0; \
    } while (0)

/*
 * @000299f0: the geoscape main loop. Reads the saved volume (mvol.dat),
 * then repeats: keys ('+' and '-' change the volume and save it), draw the
 * panels, read the mouse, the zoom and scroll buttons of the side panel and
 * the time speed buttons, then run the game time in steps of 5 seconds,
 * time_steps_left steps for each picture. The work of the half hour, of every
 * ten minutes, of the hour and of the day is done by the update routines
 * that the counters and flags switch on.
 */
void geoscape_main_loop(void)
{
    short x;
    short y;
    short button;
    char volume_key;
    FILE *file;
    short band;

    main_loop_done = 0;
    file = fopen("mvol.dat", "rb");
    if (file != NULL) {
        fread(&master_volume, 4, 1, file);
        fclose(file);
    } else {
        master_volume = VOLUME_MAX;
    }
    SetMasterVolume(master_volume);
    time_scale = 1;
    time_steps_left = 1;
    play_sound(geoscape_music, 0x3f, 0xa0);
    while (main_loop_done == 0) {
        if (kbhit()) {
            volume_key = getch();
            if (volume_key == '+') {
                if (master_volume < VOLUME_MAX) {
                    master_volume = master_volume + VOLUME_STEP;
                }
            } else if (volume_key == '-') {
                if (master_volume > 0) {
                    master_volume = master_volume - VOLUME_STEP;
                }
            }
            SetMasterVolume(master_volume);
            file = fopen("mvol.dat", "wb");
            if (file != NULL) {
                fwrite(&master_volume, 4, 1, file);
                fclose(file);
            }
        }
        draw_stats_panel();
        refresh_globe_layers();
        draw_slot_markers();
        if (link_count != 0) {
            run_link_screen();
        } else if (link_sound_on != 0) {
            link_sound_on = 0;
            play_sound(0x80, 0x3f, 0xa0);
        }
        draw_slot_panel();
        copy_to_screen(1);
        pick_y = click_y;
        pick_x = click_x;
        left_clicks_taken = take_counter(1);
        right_clicks_taken = take_counter(2);
        button = mouse_button;
        x = mouse_x;
        y = mouse_y;
        if (right_clicks_taken != 0 && pick_x < PANEL_X) {
            store_pick_offsets(pick_x, pick_y);
        }
        if (left_clicks_taken != 0) {
            geoscape_step();
        }
        if (kbhit()) {
            if ((short)getch() != ESCAPE) {
                if (detail_layers != 0) {
                    detail_layers = 0;
                } else {
                    detail_layers = 1;
                }
            }
        }
        if (pending_action == 3) {
            main_loop_done = 1;
            start_mode = 1;
        }

        /* the scroll arrows of the side panel */
        if (button == 1 && x >= PANEL_X) {
            if (x >= 271 && x < 284 && y >= 162 && y < 173) {
                if (globe_radius == 90) {
                    globe_tilt += 120;
                } else if (globe_radius == 120) {
                    globe_tilt += 90;
                } else if (globe_radius == 180) {
                    globe_tilt += 60;
                } else if (globe_radius == 270) {
                    globe_tilt += 45;
                } else if (globe_radius == 450) {
                    globe_tilt += 30;
                } else if (globe_radius == 720) {
                    globe_tilt += 15;
                }
                if (globe_tilt >= 2820) {
                    globe_tilt -= 2820;
                }
            }
            if (x >= 271 && x < 284 && y >= 188 && y < 200) {
                if (globe_radius == 90) {
                    globe_tilt -= 120;
                } else if (globe_radius == 120) {
                    globe_tilt -= 90;
                } else if (globe_radius == 180) {
                    globe_tilt -= 60;
                } else if (globe_radius == 270) {
                    globe_tilt -= 45;
                } else if (globe_radius == 450) {
                    globe_tilt -= 30;
                } else if (globe_radius == 720) {
                    globe_tilt -= 15;
                }
                if (globe_tilt < 0) {
                    globe_tilt += 2820;
                }
            }
            if (x >= 259 && x < 269 && y >= 176 && y < 187) {
                if (globe_radius == 90) {
                    globe_rotation += 120;
                } else if (globe_radius == 120) {
                    globe_rotation += 90;
                } else if (globe_radius == 180) {
                    globe_rotation += 60;
                } else if (globe_radius == 270) {
                    globe_rotation += 45;
                } else if (globe_radius == 450) {
                    globe_rotation += 30;
                } else if (globe_radius == 720) {
                    globe_rotation += 15;
                }
                if (globe_rotation >= 2820) {
                    globe_rotation -= 2820;
                }
            }
            if (x >= 286 && x < 296 && y >= 176 && y < 187) {
                if (globe_radius == 90) {
                    globe_rotation -= 120;
                } else if (globe_radius == 120) {
                    globe_rotation -= 90;
                } else if (globe_radius == 180) {
                    globe_rotation -= 60;
                } else if (globe_radius == 270) {
                    globe_rotation -= 45;
                } else if (globe_radius == 450) {
                    globe_rotation -= 30;
                } else if (globe_radius == 720) {
                    globe_rotation -= 15;
                }
                if (globe_rotation < 0) {
                    globe_rotation += 2820;
                }
            }
        }

        /* zoom buttons and the time speed buttons */
        if (left_clicks_taken == 1 || right_clicks_taken == 1) {
            if (pick_x >= PANEL_X) {
                if (pick_x >= 0x128 && pick_x < 0x13d
                    && pick_y >= 0x9c && pick_y < 0xb1) {
                    if (globe_radius != 0x2d0) {
                        if (globe_radius == 0x5a) {
                            globe_radius = 0x78;
                        } else if (globe_radius == 0x78) {
                            globe_radius = 0xb4;
                        } else if (globe_radius == 0xb4) {
                            globe_radius = 0x10e;
                        } else if (globe_radius == 0x10e) {
                            globe_radius = 0x1c2;
                        } else if (globe_radius == 0x1c2) {
                            globe_radius = 0x2d0;
                        }
                    }
                    if (right_clicks_taken != 0) {
                        globe_radius = 0x2d0;
                    }
                }
                if (pick_x >= 0x12c && pick_x < 0x139
                    && pick_y >= 0xb6 && pick_y < 0xc7) {
                    if (globe_radius != 0x5a) {
                        if (globe_radius == 0x78) {
                            globe_radius = 0x5a;
                        } else if (globe_radius == 0xb4) {
                            globe_radius = 0x78;
                        } else if (globe_radius == 0x10e) {
                            globe_radius = 0xb4;
                        } else if (globe_radius == 0x1c2) {
                            globe_radius = 0x10e;
                        } else if (globe_radius == 0x2d0) {
                            globe_radius = 0x1c2;
                        }
                        if (right_clicks_taken != 0) {
                            globe_radius = 0x5a;
                        }
                    }
                }
            }
            if (pick_x >= PANEL_X && pick_y >= 0x70
                && pick_y < 0x98) {
                band = (pick_y - 0x70) / 14 * 2;
                if (pick_x >= 0x121) {
                    band++;
                }
                switch (band) {
                case 0:
                    time_scale = 1;
                    break;
                case 1:
                    time_scale = 12;
                    break;
                case 2:
                    time_scale = 60;
                    break;
                case 3:
                    time_scale = 360;
                    break;
                case 4:
                    time_scale = 720;
                    break;
                case 5:
                    time_scale = 17280;
                    break;
                }
                time_steps_left = 1;
            }
        }

        /* the game time: steps of 5 seconds */
        if (pending_action == 0) {
            while (time_steps_left != 0) {
                seconds += 5;
                if (seconds >= 60) {
                    seconds = 0;
                    minutes++;
                    if (minutes == 30) {
                        advance_mission_parts();
                        if (slots_flying - slots_at_work != 0) {
                            update_slot_detection();
                        }
                        if (redraw_needed != 0) {
                            REDRAW();
                        }
                        if (units_timed_out != 0) {
                            advance_slot_work();
                        }
                    }
                    if (minutes % 10 == 0) {
                        if (slots_at_work != 0) {
                            check_craft_fuel();
                        }
                        if (slots_on_mission != 0) {
                            mark_units_near_bases();
                        }
                        if (hidden_site_count != 0 && slots_at_work != 0) {
                            roll_sightings();
                        }
                        if (redraw_needed != 0) {
                            REDRAW();
                        }
                    }
                    if (minutes >= 60) {
                        game_hour++;
                        minutes = 0;
                        advance_mission_parts();
                        if (slots_flying - slots_at_work != 0) {
                            update_slot_detection();
                        }
                        if (redraw_needed != 0) {
                            REDRAW();
                        }
                        if (units_timed_out != 0) {
                            advance_slot_work();
                        }
                        if (units_timing != 0) {
                            count_down_slot_units();
                        }
                        if (units_to_restock != 0) {
                            restock_slot_units();
                        }
                        update_hourly();
                        if (redraw_needed != 0) {
                            REDRAW();
                        }
                        if (game_hour >= 24) {
                            game_hour = 0;
                            advance_calendar();
                            daily_base_update();
                            if (redraw_needed != 0) {
                                REDRAW();
                            }
                        }
                    }
                }
                if (slots_flying != 0) {
                    move_detached_slots();
                }
                time_steps_left--;
            }
        }
        time_steps_left = time_scale;
    }
}
