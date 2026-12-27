#include <i86.h>
#include <stdio.h>
/* Shared structs, enums and typedefs. */

#ifndef NULL
#define NULL ((void *)0)
#endif

/* unit_kind of a battle_unit, named after unit_kind_names in the program;
   XCOM_0 to XCOM_2 are soldiers in three sets of pictures */
enum {
    KIND_XCOM_0 = 0,
    KIND_XCOM_1,
    KIND_XCOM_2,
    KIND_TANK,
    KIND_SECTOID,
    KIND_SNAKEMAN,
    KIND_ETHEREAL,
    KIND_MUTON,
    KIND_FLOATER,
    KIND_CELATID,
    KIND_SILACOID,
    KIND_CHRYSSALID,
    KIND_REAPER,
    KIND_SECTOPOD,
    KIND_CYBERDISC,
    KIND_CIVILIAN_MAN,
    KIND_CIVILIAN_WOMAN,
    KIND_ZOMBIE
};


/* 124-byte unit record (uniref block); offsets, widths and signs from every use in the program */
#pragma pack(1)
struct battle_unit {
    signed char unit_kind;
    char armour_worn;
    int sprite_base;
    unsigned short *sprite_table; /* table handed to draw_indexed_sprite */
    unsigned char facing;
    unsigned char move_mode;
    unsigned char time_units;
    unsigned char health;
    unsigned char stun;
    unsigned char energy;
    unsigned char reactions;
    unsigned char load_limit;
    unsigned char front_armour;
    unsigned char left_armour;
    unsigned char right_armour;
    unsigned char rear_armour;
    unsigned char under_armour;
    unsigned char base_accuracy;
    unsigned char turn_offset;
    unsigned char max_time_units;
    unsigned char max_health;
    unsigned char max_energy;
    unsigned char max_reactions;
    unsigned char max_front_armour;
    unsigned char max_left_armour;
    unsigned char max_right_armour;
    unsigned char max_rear_armour;
    unsigned char max_under_armour;
    char unk_22;
    unsigned char energy_regen;
    char unk_24;
    unsigned char psi_skill;
    char unk_26[3];
    unsigned char anim_frame;
    unsigned char rank;
    unsigned char field_2b;
    unsigned char aggression;
    char energy_shift;
    unsigned char torso_part;
    signed char height;
    unsigned char loft_index;
    unsigned char stand_height;
    unsigned char kneel_height;
    unsigned char base_height;
    char radius;
    unsigned char left_hand;
    unsigned char right_hand;
    unsigned char armour_kind;
    unsigned char strike_accuracy;
    unsigned char psi_strength;
    unsigned char morale;
    unsigned char morale_loss_rate;
    unsigned char morale_state;
    unsigned char walk_step;
    unsigned char walk_phase;
    unsigned char wounds[6];
    unsigned char route_pos;
    unsigned char route_index;
    char unk_47[1];
    unsigned char pain_relief;
    unsigned char memory_turns;
    unsigned char plan;
    char unk_4b[3];
    short kills;
    char reactions_xp;
    unsigned char firing_xp;
    unsigned char melee_xp;
    unsigned char throwing_xp;
    unsigned char psi_xp;
    char name[26];
    unsigned char is_raised;
    unsigned char move_done;
    unsigned char has_turret;
    char damage_turns;
    unsigned char is_female;
    unsigned char sprite_no;
    unsigned char attack_index;
    unsigned char shots_left;
    char unk_77;
    unsigned int bit_0 : 1;      /* +78: the flags are one 32-bit word */
    unsigned int bit_1 : 1;
    unsigned int bit_2 : 1;
    unsigned int bit_3 : 1;
    unsigned int is_marked : 1;
    unsigned int bit_5 : 1;
    unsigned int is_kneeling : 1;
    unsigned int bit_7 : 1;
    unsigned int unk_8 : 24;
};
#pragma pack()

/* 54-byte record of an item kind; offsets, widths and signs from every use in the program */
struct battle_item_kind {
    char unk_00[20];
    unsigned char bigob_index;
    unsigned char floorob_index;
    unsigned char damage;
    unsigned char field_17;
    unsigned char span_x;
    unsigned char span_y;
    unsigned char ammo_1;
    unsigned char ammo_2;
    unsigned char ammo_3;
    unsigned char sprite_group;
    char unk_1e;
    signed char table_index;
    unsigned char auto_accuracy;
    unsigned char snap_accuracy;
    unsigned char aimed_accuracy;
    unsigned char auto_cost;
    unsigned char snap_cost;
    unsigned char aimed_cost;
    unsigned char rounds;
    unsigned char attack_kind;
    unsigned char strike_accuracy;
    unsigned char field_29;
    unsigned char break_damage;
    unsigned char weight;
    unsigned char trigger_mode;
    unsigned char pickup_value;
    unsigned char is_weapon;
    unsigned char field_2f;
    unsigned char is_gun;
    unsigned char is_ammo;
    unsigned char is_two_handed;
    unsigned char field_33;
    char unk_34;
    unsigned char score_value;
};

/* from newsound.c */
typedef struct {
    unsigned int edi;
    unsigned int esi;
    unsigned int ebp;
    unsigned int Res;
    unsigned int ebx;
    unsigned int edx;
    unsigned int ecx;
    unsigned int eax;
    unsigned short Flags;
    unsigned short es;
    unsigned short ds;
    unsigned short fs;
    unsigned short gs;
    unsigned short ip;
    unsigned short cs;
    unsigned short sp;
    unsigned short ss;
} RMC_BLK; /* 50 bytes */

/* from newsound.c */
typedef struct {
    char *sound;
    unsigned short sndlen;
    short *IsPlaying;
    short frequency;
} SNDSTRUC; /* 12 bytes */

/* from newsound.c */
struct CONFIG {
    unsigned short Card;
    unsigned short BasePort;
    unsigned short Irq;
    unsigned short Dma;
    unsigned short MusicCard;
    unsigned short Reserved1;
    unsigned short Reserved2;
}; /* 14 bytes */

/* 26-byte record: copied whole to DAT_00060e18 by start_mouse. */
#pragma pack(1)
struct mouse_setup {
    int field_00[6];
    short field_18;
};

/* 14-byte record of the table at overlay_ring. */
struct overlay_entry {
    short key_00;
    short col_02;
    short row_04;
    short row_06;
    short key_08;
    short key_0a;
    short key_0c;
};

/* 6-byte step of a path at path_steps. */
struct path_step {
    unsigned char y;
    unsigned char x;
    unsigned char level;
    unsigned char direction;
    unsigned char cost;
    unsigned char action;
};

/* 14-byte entries at entries, 80 of them (unipos.dat). */
#pragma pack(1)
struct entry14 {
    signed char y;        /* a place on the map: row, column, level */
    signed char x;
    signed char level;
    unsigned char field_03;
    struct battle_unit *source;  /* the unit it stands for */
    unsigned char turns_counted;
    unsigned char side;
    unsigned int taken_over : 1;      /* +0a: the flags are one 32-bit word */
    unsigned int is_active : 1;      /* 1 marks a level that counts */
    unsigned int in_group : 1;   /* one of four neighbouring entries */
    unsigned int part : 2;       /* which of the four, 0 to 3 */
    unsigned int bit_5 : 1;
    unsigned int bit_6 : 1;
    unsigned int bit_7 : 1;
    unsigned int unk_8 : 24;
};
#pragma pack()
#pragma pack()

/* 16-byte slots at key_slots (170 of them). field_00 is -1 when the
 * slot is free; key is matched by its caller; flag_08 non-zero means the
 * slot is kept and marked instead of freed. */
struct key_slot {
    signed char kind;
    signed char cell[3];
    signed char entry_index;  /* -1: no key */
    signed char hand;
    short key;
    signed char rounds_or_fuse;
    signed char field_09[3];
    unsigned int is_marked : 1;      /* +0c */
    unsigned int is_flagged : 1;
    unsigned int is_shown : 1;
    unsigned int bit_3 : 1;
    unsigned int unk_4 : 28;
};

/* One entry of the table that find_or_free_mark searches. */

/* 14-byte entries at overlay_ring: a ring of overlay_count of them, the
 * head is overlay_head. The four keys must equal the arguments of the
 * function that paints the marks; the offsets are from the unit's position. */

/* 11-byte record passed to draw_reaper: byte 0 selects a case of
 * the caller's switch (0 to 0x11). Packed: the int and the pointer sit
 * at offsets 2 and 6 with no padding. */
#pragma pack(1)
struct draw_record {
    unsigned char kind_00;
    char unk_01;
    int base_02;
    unsigned short *table_06;
    unsigned char facing;
};
#pragma pack()

/* 9-byte entries at cell_marks, 400 of them: the cell (y, x, z) and two
 * flags. flag_06 must be set and flag_07 clear for the entry to be tested. */
#pragma pack(1)
struct cell_mark {
    signed char y_00;
    signed char x_01;
    signed char z_02;
    signed char count_03;  /* counts down by step_05 for kind 2 marks */
    signed char fuel_left;
    signed char step_05; /* 0 when the mark is not stepped this turn */
    unsigned char blast_kind;
    unsigned char flag_07;
    char frame_offset;
};
#pragma pack()

/*
 * 62-byte terrain record of the .MCD files, table at mcd_records. The names
 * are those of the documented file format; the program's own accesses agree
 * in place and width.
 */
#pragma pack(1)
struct mcd_rec {
    unsigned char frame[8];      /* +00: the pictures of the animation */
    unsigned char loft[12];      /* +08: shape, one layer each */
    unsigned short scan_g;       /* +14: picture on the scanner map */
    unsigned short *picture_offsets;     /* +16: set when the file is loaded */
    unsigned char *pictures;     /* +1a: set when the file is loaded */
    unsigned char ufo_door;      /* +1e */
    unsigned char stop_los;      /* +1f: stops the line of sight */
    unsigned char no_floor;      /* +20 */
    unsigned char big_wall;      /* +21 */
    unsigned char grav_lift;     /* +22 */
    unsigned char door;          /* +23 */
    unsigned char block_fire;    /* +24 */
    unsigned char block_smoke;   /* +25 */
    unsigned char field_26;
    unsigned char tu_cost[3];    /* +27: time units to walk, slide, fly; 0xff = blocked */
    unsigned char armour;        /* +2a */
    unsigned char he_block;      /* +2b: takes this much off an explosion */
    unsigned char die_mcd;       /* +2c: record it becomes when destroyed */
    unsigned char flammable;     /* +2d */
    unsigned char alt_mcd;       /* +2e: record it becomes when opened */
    unsigned char is_open;
    signed char t_level;         /* +30: height of the ground, 0 or less */
    unsigned char p_level;       /* +31: how much higher it is drawn */
    unsigned char material;
    unsigned char light_block;   /* +33 */
    unsigned char footstep;      /* +34: sound */
    unsigned char tile_type;     /* +35: floor, west wall, north wall, object */
    unsigned char he_type;       /* +36 */
    unsigned char he_strength;   /* +37 */
    unsigned char smoke_block;   /* +38 */
    unsigned char fuel;          /* +39 */
    unsigned char light_source;  /* +3a */
    unsigned char target_type;   /* +3b */
    unsigned char xcom_base;     /* +3c */
    unsigned char field_3d;
};
#pragma pack()

/* 9 bytes at least: the entries find_or_free_mark searches, at least one per cell marked */
struct table_entry {
    signed char key_0;        /* +0: y of the cell */
    signed char key_1;        /* +1: x of the cell */
    signed char key_2;        /* +2: z of the cell */
    unsigned char field_03;   /* +3: 7 to 14, random */
    unsigned char field_04;   /* +4: zero */
    unsigned char field_05;   /* +5: zero */
    unsigned char in_use;     /* +6: 2 once set; zero: the entry is free */
    unsigned char field_07;   /* +7: zero */
    unsigned char field_08;   /* +8: random 0 to 2 */
};

/* A screen position in pixels; returned in eax, x in the low word. */
struct screen_point {
    short x;
    short y;
};

/* 10-byte screen rectangle entry at click_boxes; from notes/suggested.h */
struct screen_rect {
    short top;
    short left;
    short bottom;
    short right;
    short shade;
};

/* 7-byte record of the sound effect patch table at Patches. */
#pragma pack(1)
struct PATCH {
    short FxNum;   /* sound effect number the patch applies to, -1 ends the table */
    char *Name;
    unsigned char Num;   /* the effect to play in its place */
};
#pragma pack()

/* 12-byte record of font_table. */
struct font {
    int *offsets;          /* where each of the 83 glyphs starts in data */
    unsigned char *data;   /* the .mcc file */
    char unk_08[2];
    unsigned short height; /* of the tallest glyph */
};

/*
 * A rectangle of a picture buffer that drawing is done in: the buffer
 * (index into the table of screens), and where the rectangle lies in it.
 */
struct surface {
    unsigned short slot;
    unsigned short left;
    unsigned short top;
    unsigned short width;
    unsigned short height;
};

/* 8-byte screen regions at mouse_regions (21 of them): left, top, right, bottom. */
struct click_rect {
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
};

/* a cell of the map: column and row */
struct cell_point {
    short x;
    short y;
};

/* 14-byte entries of the overlay ring at overlay_ring */

/* 18-byte slots at overlay_slots, six of them */
struct overlay_slot {
    short key_00;
    short key_02;
    short key_04;
    short lo_06;
    short hi_08;
    short lo_0a;
    short hi_0c;
    short sx_0e;
    short sy_10;
};

/* Slot of the table of pending targets at 00072640: 6 bytes. */
#pragma pack(1)
struct pending_slot {
    unsigned char in_use;
    char unk_01;
    struct key_slot *target;
};
#pragma pack()

/* 40-byte summary written to missdat/saveinfo.dat. Only these fields are set; the rest is not written. */
struct save_info {
    short in_use;             /* always 0 */
    char name[26];              /* slot name, starts at +2 */
    short year;
    short month;
    short day;
    short hours;
    short minutes;
    short in_battle;             /* always 0 */
};

struct column_ref {
    int *offsets;      /* 83 offsets, each one relative to base */
    int base;          /* added to every offset: the address of the .mcc data */
    char unk_08[2];
    unsigned short max_value; /* +0x0a: largest 16-bit value, from font_max_height */
};

/* 4-byte steps of the route search in route_steps: the record number and
 * the cost reached there. */
struct route_step {
    unsigned char node;
    char unk_01;
    short cost;
};

struct map_object {
    signed char field_00;
    signed char field_01;
    signed char field_02;
    char unk_03;
    int field_04;
    unsigned char field_08;
    unsigned char field_09;
    unsigned char field_0a;
    char unk_0b[3];
};

/*
 * The attack a unit has without a weapon, e.g. of an alien animal or a tank.
 * Accuracies and costs are percentages, the costs of max_time_units.
 */
struct unit_attack {
    short table_index;       /* as in battle_item_kind */
    short item;              /* row of shot_params */
    short damage;
    short snap_accuracy;
    short snap_cost;
    short auto_accuracy;
    short auto_cost;
    short aimed_accuracy;
    short aimed_cost;
    short launch_only;          /* not 0: launching is the only way to attack */
};

/* Record behind loaded_ammo: the byte at +0 is set to 0xff when the
 * counter at +8 runs out. */
struct counted_slot {
    unsigned char id;
    char unk_01[7];
    unsigned char count;
};

/* 14-byte step of an effect, from effect_steps up to 50 of them; x is -1 in
 * an unused step and -2 in the end marker after the last. */
struct effect_step {
    short x;
    short y;
    short z;
    short arg_4;
    short arg_5;
    short arg_6;
    unsigned char flag;
    char unk_0d;
};

/* Record behind ammo_slot: the byte at +0 is set to 0xff when the
 * counter at +8 runs out. */

/* 24-byte records at route_records, route_count of them: a place on the map
 * that a unit can be put on, with the kind of unit it takes (field_14). */
struct spawn_point {
    unsigned char y;      /* a place on the map: row, column, level */
    unsigned char x;
    unsigned char level;
    unsigned char block;
    unsigned char links[5][3];   /* the records it leads to; 0xff: none */
    unsigned char flags_13;      /* SPAWN_ flags */
    unsigned char fit_kind;      /* the kind of unit that fits */
    unsigned char field_15;
    unsigned char field_16;
    unsigned char in_use;      /* non-zero: the record is in use */
};

/* 56-byte record of a terrain: the name, then the files that its map uses */
struct terrain_files {
    char name[10];
    unsigned char count;
    char files[5][9];
};

/* 59-byte record: a count and the names of the files that it loads */
struct file_list {
    unsigned char rows;
    unsigned char columns;
    unsigned char levels;
    unsigned char is_ufo;
    unsigned char count;
    char names[6][9];
};

/* The two buffers of a sprite set: the pixel data and the table of offsets */

/* the two sprite files of one kind of unit */
struct sprite_set {
    void *pck;            /* the pictures */
    unsigned short *tab;  /* where each picture begins */
};

/* 6-byte entry of a list of pending hits at pending_hit_slots: a flag and the
 * address of the record it stands for (the pointer is not aligned). */
#pragma pack(1)
struct pending_hit {
    unsigned char active;
    unsigned char unk_01;
    signed char *rec;
};
#pragma pack()

struct door_anim {
    short y;
    short x;
    short level;
    short layer;                /* 0 when the slot is free */
    short frame;                /* 0 to 4 */
};


/* One entry of terrain_sets, 20 bytes: a terrain loaded from its files. */
struct terrain_set {
    char name[10];
    short picture_count;     /* +0a: half the length of the table file */
    unsigned char *pictures; /* +0c: the .pck file */
    unsigned short *offsets; /* +10: the .tab file */
};

struct entry_20 {
    short field_00;
    short field_02;
    short field_04;
    short field_06;
    short field_08;
    short field_0a;
    char unk_0c[8];
};

/* One line of the text draw_text lays out. */
struct text_line {
    unsigned short small;  /* nonzero: small font, else the large one */
    short x;               /* left edge */
    short count;           /* characters to draw */
    short skip;            /* characters skipped after them (space, newline) */
};

/* one cell of a list to draw: draw_cell_list (0003e240) */
struct cell_ref {
    short row;
    short col;
    unsigned char flag_04;
    unsigned char draw_unit; /* draw only the unit that stands there */
};
/* one line of the score of a battle, in mission.dat */
struct score_line {
    short count;
    short points;
};

/* one placed object of struct geodata */
struct placed_entry {
    unsigned char id;
    unsigned char x10; /* x times 10 */
    unsigned char y10; /* y times 10 */
};

/* geodata.dat (92 bytes), as in the geoscape: the grid the map is built from */
struct geodata {
    short width;      /* first factor of the cell count */
    short height;      /* second factor of the cell count */
    short levels;
    short craft_id;         /* +0x06: id of the object placed last, group 0 */
    short ufo_id;         /* +0x08: id of the object placed last, other groups */
    short pass;             /* +0x0a: pass that run_geodata_pass made last */
    unsigned char cell[36]; /* +0x0c: value of each cell, 0xff while not yet set */
    unsigned char flags[36]; /* +0x30: one byte for each cell */
    unsigned char placed_count;    /* +0x54: objects placed */
    struct placed_entry placed[2]; /* +0x55: by group */
    char unk_5b;
};

/* missdat/mission.dat (170 bytes), as in the geoscape */
struct mission_state {
    unsigned short mission_data[10]; /* objects left on the map, by target type less 2 */
    short mission_mode; /* kind of battle, 0 to 5 */
    struct score_line mission_score[13];
    short daylight; /* +0x4a */
    unsigned char second_slot; /* slot in location */
    unsigned char first_slot; /* slot in location */
    unsigned char mission_outcome; /* result of the battle, 0 to 3 */
    unsigned char field_4f; /* +0x4f */
    short module_counts[6][6]; /* for each 10 by 10 cells of a base */
    unsigned char item_known[16]; /* items 0x22 to 0x31, 1 = researched */
    short saved_language;
};

