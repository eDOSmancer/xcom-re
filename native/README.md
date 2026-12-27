# X-COM as a native Linux program

The three programs of X-COM (world map, battle, intro) compiled by gcc from the
decompiled C in `../geoscape`, `../tactical` and `../intro`, over a small layer
(`host/`) that stands for DOS, the VGA card, the mouse, the timer and the sound card.
Those folders are read, never changed.

## Build and start

Needs gcc with 32-bit support, SDL3 for 32-bit programs, Python 3, and the game
folder with its EXE files.

    python3 build.py                 # [geoscape] [tactical] [intro], --asan
    ./play --game FOLDER             # first time: copies the game folder to run/XCOM, then plays
    ./play                           # later: intro, world map, battles in turn
    ./play --skip-intro

Without `--game`, `play` looks for the copy of Steam. No SDL3 (3.4 or later) for 32-bit programs in the system:
`./build_sdl.sh sdl`, then `build.py --sdl sdl`. `check.sh` tests the programs as far as possible without the game,
`package.sh` packs them. The programs load
the data of the original EXE at start (size and checksum are compared), so the EXE
must be there; nothing of it is in this folder. Saved games are in `run/XCOM/GAME_*`.
Alt+Enter: full screen. F11: high resolution or as it was. Closing the window ends everything.

| Setting | Meaning |
|---|---|
| `XCOM_GAME` | another copy of the game folder (for `play`) |
| `XCOM_WINDOW=1280x960` | first size of the window; the picture stays 4:3 |
| `XCOM_FULLSCREEN=1` | |
| `XCOM_HD=0` or `1` | high resolution at the start; without it: on when there are masters |
| `XCOM_MASTERS=FOLDER` | the large pictures (`../HD_FORMAT.md`); `play` takes `masters/` beside it or `../hd/masters`. F11 off and on looks for new ones |
| `XCOM_MUSIC=50` | loudness of the music in percent; 0: none |
| `XCOM_FRAME_MS=53` | shortest time of one step of the main loops (the original has no limit; 53 was measured in DOSBox-X at 30000 cycles) |
| `XCOM_TIME`, `XCOM_SCRIPT`, `XCOM_SHOW`, `XCOM_SCRIPTS` | tests: fixed clock and random seed, script, show the window all the same, folder of scripts for `play` |

## How it works

- **Globals** are symbols at their original addresses, made by `build.py` from the
  `/* @address */` comments. `host/image.c` maps the original program there, so
  every table and every pointer in the data is right without a list of them.
- **Structs** are packed as Watcom did it (all 1165 sizes and offsets compared).
- **No threads.** Watcom's interrupts run when the game looks: each read of a
  `volatile` global, `kbhit` and each port read go through `machine_run`
  (`host/clock.c`), which runs the timer interrupts that are due.
- **Sources that gcc refuses** are adapted by options, by generated headers in
  `build/PROGRAM/` or by a renamed symbol, never by an edit.
- **Unset locals** are zero (`-ftrivial-auto-var-init=zero`), and so is new memory.
  The original leaves old bytes there; some of them end in its saved games.
- **NULL reads**: the battle reads through `current_unit` when it is NULL, which in
  DOS are the interrupt vectors. It gets a block with the bytes DOSBox-X has there.

## Sound

- Effects: the game's own mixer fills a ring, `host/sound.c` gives it to SDL.
- Music: `host/music.c` is the game's AdLib driver in C; the notes and drums come from the player's `SOUND/DRIVERS.CAT`. It
  writes to an emulated chip (`third_party/emu8950`, MIT licence) in SDL's sound thread, at the rate the game asks for (70 ticks
  a second, 140 in the intro). Every register it writes was compared with the original driver in an emulator.
  Whatever card the game was set up for, it gets the AdLib tunes, unless music was off.
- Loudness against the effects: measured in recordings of the intro from DOSBox-X and from here.

## Battle in high resolution

The game draws its 320x200 pictures as always. The routines named in `HOOKED_IN` of
`build.py` are caught by `host/tactical/hd_hooks.c`, which calls the original and notes
which sprite went where, how it was cut and how dark (`host/hd_records.c`). Each buffer
has its own list; copies, scrolls and clears change the lists too. `host/hd_compose.c`
makes the picture of the window from the list of the video memory, in blocks of 16x8
original pixels, only where something changed, on the processor with up to 6 threads
(`XCOM_HD_THREADS`).

- A sprite is recognised by its pixels, not its address, so equal pictures in several
  files share one master. No master: the original enlarged.
- **Fallback.** The caught routines draw a second time, into `explained`. Where that
  differs from the real buffer something else has drawn (bullets, menus, numbers, the
  pointer): these pixels are shown enlarged on top. So nothing can be missing.
- Masters are scaled for their exact place between two pixels of the window (places
  finer than a tenth: to an eighth), and cut at the edge of their cell.
- Darkening (`measure_darkening` in `host/hd_masters.c`): for each file, brightness and
  shade, the mean change of the file's own colours in the palette, for red, green and
  blue on their own.
- Panel, menus, text, bars, badges and the other screens of the battle are noted in
  `host/tactical/hd_panel.c`: masters where there are some, else shapes made for the size
  of the window (`hd_shapes.c`, `hd_text.c`). When the palette is not that of the battle
  everything is the original, enlarged.
- A soldier is drawn with the look of his unit (`person` in `hd_hooks.c`, `lookN` in
  `../HD_FORMAT.md`), also while he falls and as a dead body.
- The pointer is taken out of the picture and drawn by the window at the real place of
  the mouse (`hd_take_pointer`, `show_pointer`).
- Screens named in `hd_screens` are unpacked with the first picture, so that they open
  without a wait.

## World map in high resolution

`host/geoscape/hd_hooks.c` does the same for the world map program. These screens put many
pixels into the buffer without a routine, so a note is also made of whatever differs from
`explained` before something is noted above it (`settle`).

- The globe (`hd_globe.c`) is worked out for each pixel of the window from the game's own
  polygons, view and sun. The grain of the land is noise fixed to the ground, in the colours of
  `TEXTURE.DAT`; it does not repeat. Coasts bend a little between the game's points, less than
  one original pixel. In windows of 7 or more pixels for one, 2 x 2 are one away from coasts.
- Letters, buttons, frames, graphs and borders are drawn for the size of the window. Pictures without
  a master are enlarged with smooth edges.
- Masters follow the palette of the moment, so they fade with the screen (`master_draw` in `hd_shapes.c`).
- The interception window: masters for the still parts, the waves by formula (`note_window`).

A new routine that draws: add it to `HOOKED_IN`, and a wrapper to `hd_hooks.c`. Other
programs have the same places: `port/draw_sprite.c`, `glyphs.c`, `surfaces.c`,
`unpack_picture.c`; `copy_screen` is in `host/crt.c`; the palette goes through the DAC
ports in `host/clock.c`.

## Missing

- The window closes and opens again between the programs.
