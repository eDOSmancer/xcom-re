# Files between the redrawn art and the program

- Masters: `hd/masters/FOLDER/FILE/NNN.png`: picture NNN of that file of the game (example `TERRAIN/CULTIVAT.PCK/003.png`).
- Size: exactly 10 x 12 pixels for each original pixel (a 32x40 sprite is 320x480), RGBA, straight alpha, soft edges allowed, full daylight (shade 0). The place of the picture in its cell is that of the original: pixel (x, y) of the original covers (10x..10x+9, 12y..12y+11).
- A master may reach a little over the edge of the original outline, never outside its cell. Floors overlap their diamond by about 2 pixels, so that no gap shows.
- No master: the program shows the original picture enlarged. So any subset works at any time.
- The program knows a sprite by its pixels: equal pictures in several files share the master of the first one.
- The program scales masters to the window (1080p: 1440x1080 = 4.5 x 5.4 for each original pixel; 4K: 9 x 10.8) and darkens them by the shade of the draw call.
- Looks of a soldier: `FILE/lookN/NNN.png` (N = 1 to 3; `UNITS/XCOM_0.PCK`, `XCOM_1.PCK`, and `FLOOROB.PCK` 39 for the dead). Missing: the plain one, which is look 0. Men and women have different torsos in the original already. The program takes the look of the unit it is drawing.
- `NNN.mask` beside a master (a PNG, same size): red where hair is, green where skin is. The program makes both a little lighter or darker, 5 x 5 tones; which one follows from the name of the soldier, so it never changes.
- Whole screens (`UFOGRAPH/*.SCR`, `*BORD.PCK`, `MAN_*.SPK`): 3200x2400, transparent where the original is. Files of cells of one size (`.DAT`): NNN is the number of the cell.
- `GEOGRAPH/BACK*.SCR` of the world map (01 to 05, 12 to 17) are grey: white is colour 224, black 239. The program colours them with these 16 colours of the screen's palette. `UP*.SPK` and `GEOBORD.SCR` are in colour.
- `GEODATA/INTERWIN.DAT` has parts of different sizes: 003 to 010 are the UFOs (only the craft, the squared paper stays transparent), 011 the interception window without the colours that run (112 to 127), 012 the same as it looks where a button is pressed (`hd_window_cell` in `hd_masters.c`).
- An empty picture is a master too: something the original hides or that a redrawn figure covers.
