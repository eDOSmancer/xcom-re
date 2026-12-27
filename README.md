# X-COM: UFO Defense (DOS) in C

C sources of the three game programs, reconstructed from the originals with [re-fw](https://github.com/eDOSmancer/re-fw):

| Program | Functions | Byte-identical | Same code, other registers or stack slots | Assembly routines rewritten in C |
|---|---|---|---|---|
| `GEOSCAPE.EXE` (world map) | 354 | 339 | 15 | 56 |
| `TACTICAL.EXE` (battles) | 452 | 438 | 14 | 76 |
| `INTRO.EXE` | 35 | 35 | 0 | 8 |

The small loader `RUN.EXE` and the sound drivers are not part of this.

## Versions

- `1.0`: the decompilation alone, C sources that rebuild the three DOS programs.
- `2.0`: with the native Linux programs, music and high-resolution pictures.

## Build the DOS programs

You need your own copies of:

- the game (the version is checked by SHA-256): its data and the compiler's library code are taken from the original programs, nothing of them is in this repository;
- Watcom C/C++32 9.5 and 10.0, set up as [re-fw](https://github.com/eDOSmancer/re-fw) describes (`paths.toml`);
- Python 3.11+ with `capstone` and `unicorn`.

```
git clone https://github.com/eDOSmancer/re-fw
git clone https://github.com/eDOSmancer/xcom-re
cd xcom-re
python3 build.py --game "/path/to/XCom UFO Defense"
```

The programs are written to `build/`. They are not byte-identical to the originals, because functions of another size and the former assembly routines stand behind the old code. Put them into a **copy** of the game folder in place of `XCOM/UFOEXE/GEOSCAPE.EXE`, `XCOM/UFO2EXE/TACTICAL.EXE` and `XCOM/INTRO.EXE`.

## Native Linux programs

`native/` compiles the same sources with gcc and SDL3: no DOS, any window size, music and effects, and high-resolution pictures (`hd/`, F11 switches). Both packages are under [Releases](https://github.com/eDOSmancer/xcom-re/releases); GitHub builds them from each version tag.

**This is not the game.** The programs stop without the original program files, and maps, texts, sounds, music and rules are read from them and from the game folder. You need your own copy of X-COM: UFO Defense.

```
tar xzf xcom-native-linux.tar.gz
cd xcom-native
unzip ../xcom-hd-masters.zip        # optional: the high-resolution pictures
./play --game "/path/to/XCom UFO Defense"
```

A 64-bit system also needs the 32-bit C library and graphics drivers (Debian, Ubuntu: `libc6:i386 libgl1:i386 libegl1:i386 libgl1-mesa-dri:i386`). To build them yourself see `native/README.md`.

## Files

For each program: `src/` (the functions), `port/` (C in place of the assembly routines), `include/` (types, variables, prototypes), `functions.tsv` (address, name, compiler options and source of every function), `project.toml` (compiler settings).

`native/`: the layer that stands for the PC. `hd/masters/`: redrawn pictures, format in `HD_FORMAT.md`; `hd/pack.py` checks and packs them.

Not affiliated with or endorsed by the owners of X-COM.
